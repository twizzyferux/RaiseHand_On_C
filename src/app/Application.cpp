#include "app/Application.hpp"
#include "app/NoticeBoard.hpp"
#include "core/RemoteApi.hpp"
#include "core/SoundFx.hpp"
#include "db/Database.hpp"

#include <QClipboard>
#include <QCoreApplication>
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QDir>
#include <QGuiApplication>
#include <QIcon>
#include <QQuickWindow>
#include <QSurfaceFormat>
#include <QUrl>
#include <QTimer>
#include <QNetworkInformation>

namespace {
const QStringList kIconKeys = {
    QStringLiteral("violet"), QStringLiteral("pink"), QStringLiteral("blue"),
    QStringLiteral("coral"), QStringLiteral("green"), QStringLiteral("orange"),
    QStringLiteral("mono-black"), QStringLiteral("mono-white"),
    QStringLiteral("start-soft"), QStringLiteral("color")
};
const QStringList kIconLabels = {
    QStringLiteral("Фиолетовая"), QStringLiteral("Розовая"), QStringLiteral("Голубая"),
    QStringLiteral("Коралловая"), QStringLiteral("Зелёная"), QStringLiteral("Оранжевая")
};

QString iconLabel(const QString &key)
{
    QString color = key;
    QString tone;
    if (color.endsWith(QLatin1String("-dark"))) {
        tone = QStringLiteral("тёмная");
        color.chop(5);
    } else if (color.endsWith(QLatin1String("-light"))) {
        tone = QStringLiteral("светлая");
        color.chop(6);
    }
    QString name;
    if (color == QLatin1String("mono-black"))
        name = QStringLiteral("Монохром, чёрный");
    else if (color == QLatin1String("mono-white"))
        name = QStringLiteral("Монохром, белый");
    else if (color == QLatin1String("start-soft"))
        name = QStringLiteral("Знак с экрана");
    else if (color == QLatin1String("color"))
        name = QStringLiteral("Цветной знак");
    else if (color == QLatin1String("mono"))
        name = QStringLiteral("Монохром");
    else if (color == QLatin1String("mark"))
        name = QStringLiteral("Знак с экрана");
    else if (color == QLatin1String("glass"))
        name = QStringLiteral("Стекло");
    else if (color.startsWith(QLatin1String("glass-"))) {
        const QString hue = color.mid(6);
        const int index = kIconKeys.indexOf(hue);
        name = QStringLiteral("Стекло, ") + (index >= 0 ? kIconLabels.at(index).toLower() : hue);
    } else {
        const int index = kIconKeys.indexOf(color);
        name = index >= 0 ? kIconLabels.at(index) : color;
    }
    const bool ownName = color == QLatin1String("mono-black")
        || color == QLatin1String("mono-white")
        || color == QLatin1String("start-soft")
        || color == QLatin1String("color");
    if (!tone.isEmpty() && !ownName)
        name += QStringLiteral(", ") + tone;
    return name;
}
} // namespace

Application::Application(QObject *parent)
    : QObject(parent)
{
    db_ = new Database(this);
    session_ = new Session(this);
    prefs_ = new PrefsStore(this);
    chats_ = new ChatListModel(this);
    messages_ = new MessageListModel(this);
    groups_ = new GroupListModel(this);
    auth_ = new AuthService(db_, session_, prefs_, this);
    chat_ = new ChatService(db_, session_, prefs_, chats_, messages_, groups_, this);
    remote_ = new RemoteApi(this);
    auth_->setRemote(remote_);
    chat_->setRemote(remote_);
    sounds_ = new SoundFx(this);
    call_ = new CallService(db_, session_, chat_, sounds_, this);
    call_->setRemote(remote_);
    notices_ = new NoticeBoard(this);
    connect(chat_, &ChatService::incomingMessage, notices_, &NoticeBoard::push);
    gallery_ = new GalleryService(this);

    connect(auth_, &AuthService::loginSucceeded, this, [this]() {
        logEvent(QStringLiteral("LOGIN user=%1").arg(session_->publicId()));
        chat_->refreshChats();
        chat_->refreshGroups();
    });
    connect(prefs_, &PrefsStore::changed, this, &Application::applyPresentation);
    connect(prefs_, &PrefsStore::changed, chat_, &ChatService::refreshChats);
    connect(chat_, &ChatService::messageSent, this, &Application::playOutgoingSound);

    live_ = new QTimer(this);
    live_->setInterval(1000);
    connect(live_, &QTimer::timeout, this, [this]() {
        call_->poll();
        if (!session_->loggedIn())
            return;
        auth_->pullRemote();
        if (!RemoteApi::active(session_))
            return;
        chat_->refreshChats();
        chat_->refreshGroups();
        if (chat_->activePeerId() > 0 || chat_->activeIsGroup())
            chat_->refreshMessages();
        chat_->notePeersChanged();
    });
}

Application::~Application()
{
    if (db_)
        db_->close();
}

bool Application::initialize()
{
    iconsDir_ = resolveIconsDir();
    ready_ = db_->open();
    if (ready_)
        prefs_->load();
    logEvent(QStringLiteral("START"));
    emit readyChanged();
    applyPresentation();
    if (ready_)
        chat_->loadPending();
    return ready_;
}

void Application::watchNetwork()
{
    if (!QNetworkInformation::loadDefaultBackend())
        return;
    QNetworkInformation *net = QNetworkInformation::instance();
    if (!net)
        return;
    const auto apply = [this]() {
        const bool on = reachOnline();
        if (on == online_)
            return;
        online_ = on;
        chat_->setReachable(on);
        emit onlineChanged();
    };
    connect(net, &QNetworkInformation::reachabilityChanged, this, apply);
    apply();
}

bool Application::reachOnline() const
{
    const QNetworkInformation *net = QNetworkInformation::instance();
    if (!net)
        return true;
    const auto reach = net->reachability();
    if (reach == QNetworkInformation::Reachability::Unknown)
        return true;
    return reach == QNetworkInformation::Reachability::Online;
}

void Application::setMainWindow(QQuickWindow *window)
{
    window_ = window;
    if (notices_)
        notices_->setWindow(window);
    if (window) {
        connect(window, &QQuickWindow::activeChanged, this, [this]() {
            if (window_ && window_->isActive() && notices_)
                notices_->clearBadge();
        });
    }
    applyPresentation();
    QTimer::singleShot(0, this, [this]() { watchNetwork(); });
}

QString Application::resolveIconsDir() const
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QStringList candidates = {
        appDir + QStringLiteral("/app-icons"),
        QDir(appDir).absoluteFilePath(QStringLiteral("../app-icons")),
        QDir(appDir).absoluteFilePath(QStringLiteral("../../../assets/images/branding/app-icons")),
        QDir(appDir).absoluteFilePath(QStringLiteral("../../../../assets/images/branding/app-icons")),
    };
    for (const QString &c : candidates) {
        const QFileInfo fi(c);
        if (fi.isDir())
            return fi.absoluteFilePath();
    }
    return candidates.first();
}

QString Application::appIconPath(const QString &key) const
{
    QString color = key.trimmed().toLower();
    QString tone;
    if (color.endsWith(QLatin1String("-dark"))) {
        tone = QStringLiteral("dark");
        color.chop(5);
    } else if (color.endsWith(QLatin1String("-light"))) {
        tone = QStringLiteral("light");
        color.chop(6);
    }
    if (!kIconKeys.contains(color))
        color = QStringLiteral("violet");
    if (tone.isEmpty()) {
        const bool dark = prefs_ && prefs_->getBool(QStringLiteral("dark"));
        tone = dark ? QStringLiteral("dark") : QStringLiteral("light");
    }
    return iconsDir_ + QStringLiteral("/appicon-%1-%2-1024.png").arg(color, tone);
}

QVariantList Application::listAppIcons() const
{
    QVariantList out;
    const QDir dir(iconsDir_);
    const QStringList files = dir.entryList({QStringLiteral("appicon-*-1024.png")}, QDir::Files, QDir::Name);
    for (const QString &file : files) {
        QString key = file.mid(QStringLiteral("appicon-").size());
        key.chop(QStringLiteral("-1024.png").size());
        QVariantMap row;
        row.insert(QStringLiteral("key"), key);
        row.insert(QStringLiteral("label"), iconLabel(key));
        row.insert(QStringLiteral("path"), QUrl::fromLocalFile(dir.filePath(file)).toString());
        out.push_back(row);
    }
    return out;
}

QString Application::localFileUrl(const QString &path) const
{
    QString local = path.trimmed();
    if (local.startsWith(QLatin1String("file:")))
        local = QUrl(local).toLocalFile();
    if (local.isEmpty())
        return {};
    return QUrl::fromLocalFile(QFileInfo(local).absoluteFilePath()).toString(QUrl::FullyEncoded);
}

void Application::copyText(const QString &text)
{
    if (QClipboard *cb = QGuiApplication::clipboard())
        cb->setText(text);
}

QString Application::logFilePath() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
           + QStringLiteral("/app.log");
}

void Application::logEvent(const QString &action)
{
    const QString path = logFilePath();
    QDir().mkpath(QFileInfo(path).absolutePath());
    if (QFileInfo::exists(path) && QFileInfo(path).size() > 1024 * 1024) {
        const QString prev = path + QStringLiteral(".1");
        QFile::remove(prev);
        QFile::rename(path, prev);
    }
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Append))
        return;
    const QString line = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"))
                         + QStringLiteral("  INFO    ") + action + QLatin1Char('\n');
    f.write(line.toUtf8());
}

static QString tailFile(const QString &path, int lines)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    const QStringList all = QString::fromUtf8(f.readAll()).split(QLatin1Char('\n'));
    const int start = qMax(0, all.size() - lines);
    return all.mid(start).join(QLatin1Char('\n')).trimmed();
}

QString Application::logTail(int lines) const
{
    const int n = qBound(1, lines, 400);
    QString out = tailFile(logFilePath(), n);
    const QStringList extra = {
        QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(QStringLiteral("../../../../data/app.log")),
        QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(QStringLiteral("../../../data/app.log")),
    };
    for (const QString &path : extra) {
        if (!QFileInfo::exists(path))
            continue;
        const QString legacy = tailFile(path, n);
        if (legacy.isEmpty())
            break;
        if (!out.isEmpty())
            out += QStringLiteral("\n\n");
        out += QStringLiteral("—— data/app.log ——\n") + legacy;
        break;
    }
    return out.isEmpty() ? QStringLiteral("Лог пока пуст.") : out;
}

void Application::setAppIcon(const QString &key)
{
    if (!prefs_)
        return;
    prefs_->setAppIconKey(key);
    applyWindowIcon();
}

void Application::applyFrameRate()
{
    if (!prefs_)
        return;
    activeFps_ = prefs_->fps() >= 120 ? 120 : 60;

    // Qt 6.5.3: setFrameRateLimit ещё нет. Копим цель в property окна + swapInterval
    // при следующем холодном старте (см. main.cpp). Анимации сразу берут Theme.fps.
    if (window_)
        window_->setProperty("raisehandTargetFps", activeFps_);

    emit presentationChanged();
}

void Application::applyWindowIcon()
{
    if (!prefs_)
        return;
    const QString path = appIconPath(prefs_->appIconKey());
    if (QFileInfo::exists(path)) {
        const QIcon icon(path);
        QGuiApplication::setWindowIcon(icon);
        if (window_)
            window_->setIcon(icon);
    }
}

void Application::startSync()
{
    if (live_ && !live_->isActive())
        live_->start();
}

void Application::applyPresentation()
{
    applyFrameRate();
    applyWindowIcon();
}

QString Application::previewIncomingSound()
{
    if (!prefs_ || !sounds_)
        return QStringLiteral("Звук недоступен");
    if (prefs_->notifSound() == QLatin1String("none"))
        return QStringLiteral("Звук уведомления выключен");
    if (!prefs_->getBool(QStringLiteral("sound")) || !prefs_->getBool(QStringLiteral("sound_in")))
        return QStringLiteral("Входящий звук выключен");
    sounds_->playIncoming(prefs_->notifSound(), prefs_->soundGain());
    if (prefs_->inQuietHours())
        return QStringLiteral("Прослушано. В тихие часы входящие сами не звучат.");
    return QStringLiteral("Входящий звук");
}

void Application::playOutgoingSound()
{
    if (!prefs_ || !sounds_ || !prefs_->outgoingSoundAllowed())
        return;
    sounds_->playOutgoing(prefs_->soundGain());
}

void Application::configureSurfaceFormatForFps(int fps)
{
    QSurfaceFormat fmt = QSurfaceFormat::defaultFormat();
    // 60 → vsync 1 (≈60 на типичном мониторе); 120 → 0 (без искусственного лимита)
    fmt.setSwapInterval(fps >= 120 ? 0 : 1);
    QSurfaceFormat::setDefaultFormat(fmt);
}
