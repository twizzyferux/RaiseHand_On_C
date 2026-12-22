#include "app/NoticeBoard.hpp"

#include <QFont>
#include <QBuffer>
#include <QGuiApplication>
#include <QRasterWindow>
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QQuickWindow>
#include <QScreen>
#include <QTimer>

#if defined(Q_OS_WIN)
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  include <shobjidl.h>
#endif

#if defined(Q_OS_ANDROID)
#  include <QJniObject>
#  include <QJniEnvironment>
#  include <QtCore/qnativeinterface.h>
#endif

namespace {

QPixmap circleMark(const QPixmap &avatar)
{
    const int size = 64;
    QPixmap canvas(size, size);
    canvas.fill(Qt::transparent);
    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing, true);
    QPainterPath clip;
    clip.addEllipse(0, 0, size, size);
    painter.setClipPath(clip);
    painter.drawPixmap(0, 0, avatar.scaled(size, size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
    painter.setClipping(false);
    QImage mark(QStringLiteral(":/assets/branding/notify-mark.png"));
    if (!mark.isNull()) {
        const int badge = 22;
        const QRect box(size - badge - 1, size - badge - 1, badge, badge);
        painter.setBrush(Qt::white);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(box.adjusted(-1, -1, 1, 1));
        painter.drawImage(box, mark);
    }
    return canvas;
}

class ToastCard : public QRasterWindow
{
public:
    ToastCard()
    {
        setFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::WindowDoesNotAcceptFocus);
        resize(360, 78);
    }

    void present(const QString &name, const QString &body, const QPixmap &avatar)
    {
        name_ = name;
        body_ = body;
        avatar_ = avatar;
        const QScreen *screen = QGuiApplication::primaryScreen();
        if (screen) {
            const QRect area = screen->availableGeometry();
            setPosition(area.right() - width() - 16, area.bottom() - height() - 16);
        }
        show();
        raise();
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(QStringLiteral("#1E1F22")));
        const QRect box(0, 0, width(), height());
        painter.drawRoundedRect(box.adjusted(0, 0, -1, -1), 14, 14);
        if (!avatar_.isNull())
            painter.drawPixmap(14, 14, avatar_.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        painter.setPen(Qt::white);
        QFont title;
        title.setPixelSize(15);
        title.setBold(true);
        painter.setFont(title);
        const QRect text(74, 14, width() - 88, 22);
        painter.drawText(text, Qt::AlignLeft | Qt::AlignVCenter, painter.fontMetrics().elidedText(name_, Qt::ElideRight, text.width()));
        painter.setPen(QColor(QStringLiteral("#B5BAC1")));
        QFont body;
        body.setPixelSize(13);
        body.setBold(false);
        painter.setFont(body);
        const QRect line(74, 38, width() - 88, 24);
        painter.drawText(line, Qt::AlignLeft | Qt::AlignVCenter, painter.fontMetrics().elidedText(body_, Qt::ElideRight, line.width()));
    }

private:
    QString name_;
    QString body_;
    QPixmap avatar_;
};

} // namespace

NoticeBoard::NoticeBoard(QObject *parent)
    : QObject(parent)
{
}

void NoticeBoard::setWindow(QQuickWindow *window)
{
    window_ = window;
}

QPixmap NoticeBoard::avatarFor(const QString &name) const
{
    QImage face(64, 64, QImage::Format_ARGB32_Premultiplied);
    face.fill(Qt::transparent);
    QPainter painter(&face);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(QColor(QStringLiteral("#5B4BDB")));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, 64, 64);
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPixelSize(24);
    font.setBold(true);
    painter.setFont(font);
    const QStringList parts = name.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    QString letters;
    for (const QString &part : parts) {
        letters += part.left(1).toUpper();
        if (letters.size() == 2)
            break;
    }
    if (letters.isEmpty())
        letters = QStringLiteral("?");
    painter.drawText(QRect(0, 0, 64, 64), Qt::AlignCenter, letters);
    return circleMark(QPixmap::fromImage(face));
}

void NoticeBoard::push(const QString &name, const QString &body)
{
    unread_ = qMin(99, unread_ + 1);
    const QPixmap avatar = avatarFor(name);
#if defined(Q_OS_ANDROID)
    showAndroid(name, body, avatar);
#else
    showDesktop(name, body, avatar);
    paintBadge(unread_);
#endif
}

void NoticeBoard::clearBadge()
{
    unread_ = 0;
#if !defined(Q_OS_ANDROID)
    paintBadge(0);
#endif
}

void NoticeBoard::showDesktop(const QString &name, const QString &body, const QPixmap &avatar)
{
    if (!toast_)
        toast_ = new ToastCard();
    auto *card = static_cast<ToastCard *>(toast_);
    card->present(name, body, avatar);
    QTimer::singleShot(4500, card, [card]() { card->hide(); });
}

void NoticeBoard::paintBadge(int count)
{
#if defined(Q_OS_WIN)
    if (!window_)
        return;
    HWND hwnd = reinterpret_cast<HWND>(window_->winId());
    ITaskbarList3 *taskbar = nullptr;
    if (FAILED(CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&taskbar))))
        return;
    taskbar->HrInit();
    if (count <= 0) {
        taskbar->SetOverlayIcon(hwnd, nullptr, L"");
        taskbar->Release();
        return;
    }
    QImage badge(32, 32, QImage::Format_ARGB32_Premultiplied);
    badge.fill(Qt::transparent);
    QPainter painter(&badge);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setBrush(QColor(QStringLiteral("#ED4245")));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(1, 1, 30, 30);
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPixelSize(count > 9 ? 11 : 14);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(badge.rect(), Qt::AlignCenter, count > 9 ? QStringLiteral("9+") : QString::number(count));
    painter.end();
    HICON icon = badge.toHICON();
    taskbar->SetOverlayIcon(hwnd, icon, L"Новые сообщения");
    DestroyIcon(icon);
    taskbar->Release();
#else
    Q_UNUSED(count);
#endif
}

void NoticeBoard::showAndroid(const QString &name, const QString &body, const QPixmap &avatar)
{
#if defined(Q_OS_ANDROID)
    QJniObject context = QNativeInterface::QAndroidApplication::context();
    if (!context.isValid())
        return;
    QByteArray png;
    QBuffer buffer(&png);
    buffer.open(QIODevice::WriteOnly);
    avatar.toImage().save(&buffer, "PNG");
    QJniEnvironment env;
    jbyteArray bytes = env->NewByteArray(png.size());
    env->SetByteArrayRegion(bytes, 0, png.size(), reinterpret_cast<const jbyte *>(png.constData()));
    QJniObject bitmap = QJniObject::callStaticObjectMethod(
        "android/graphics/BitmapFactory", "decodeByteArray",
        "([BII)Landroid/graphics/Bitmap;", bytes, jint(0), jint(png.size()));
    env->DeleteLocalRef(bytes);
    QJniObject channel("android/app/NotificationChannel",
                       "(Ljava/lang/String;Ljava/lang/CharSequence;I)V",
                       QJniObject::fromString(QStringLiteral("messages")).object<jstring>(),
                       QJniObject::fromString(QStringLiteral("Сообщения")).object<jstring>(),
                       jint(4));
    QJniObject manager = context.callObjectMethod(
        "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;",
        QJniObject::fromString(QStringLiteral("notification")).object<jstring>());
    if (manager.isValid() && channel.isValid())
        manager.callMethod<void>("createNotificationChannel", "(Landroid/app/NotificationChannel;)V", channel.object());
    QJniObject info = context.callObjectMethod("getApplicationInfo", "()Landroid/content/pm/ApplicationInfo;");
    const jint icon = info.isValid() ? info.getField<jint>("icon") : 0;
    QJniObject builder("android/app/Notification$Builder",
                       "(Landroid/content/Context;Ljava/lang/String;)V",
                       context.object(),
                       QJniObject::fromString(QStringLiteral("messages")).object<jstring>());
    builder.callObjectMethod("setSmallIcon", "(I)Landroid/app/Notification$Builder;", icon);
    builder.callObjectMethod("setLargeIcon", "(Landroid/graphics/Bitmap;)Landroid/app/Notification$Builder;", bitmap.object());
    builder.callObjectMethod("setContentTitle", "(Ljava/lang/CharSequence;)Landroid/app/Notification$Builder;",
                             QJniObject::fromString(name).object<jstring>());
    builder.callObjectMethod("setContentText", "(Ljava/lang/CharSequence;)Landroid/app/Notification$Builder;",
                             QJniObject::fromString(body).object<jstring>());
    builder.callObjectMethod("setAutoCancel", "(Z)Landroid/app/Notification$Builder;", jboolean(true));
    QJniObject note = builder.callObjectMethod("build", "()Landroid/app/Notification;");
    if (manager.isValid() && note.isValid())
        manager.callMethod<void>("notify", "(ILandroid/app/Notification;)V", jint(70), note.object());
#else
    Q_UNUSED(name);
    Q_UNUSED(body);
    Q_UNUSED(avatar);
#endif
}
