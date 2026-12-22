#include "core/AuthService.hpp"
#include "core/AvatarGate.hpp"
#include "core/Password.hpp"
#include "core/RemoteApi.hpp"

#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>
#include "core/PrefsStore.hpp"
#include "core/Session.hpp"
#include "db/Database.hpp"

#include <QByteArray>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QUrl>
#include <QHash>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>
#include <QVariant>
#include <algorithm>

namespace {

QString avatarFileUrl(const QString &path)
{
    const QString local = path.trimmed();
    if (local.isEmpty() || !QFileInfo::exists(local))
        return {};
    return QUrl::fromLocalFile(local).toString();
}

struct SchoolBook {
    QStringList popular;
    QHash<QString, QString> titleByKey;
    QHash<QString, QStringList> schools;
    bool loaded = false;
};

SchoolBook &schoolBook()
{
    static SchoolBook data;
    if (data.loaded)
        return data;
    data.loaded = true;
    QFile file(QStringLiteral(":/assets/data/schools.tsv"));
    if (!file.open(QIODevice::ReadOnly))
        return data;
    QHash<QString, int> counts;
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
            continue;
        const int tab = line.indexOf(QLatin1Char('\t'));
        if (tab <= 0)
            continue;
        const QString city = line.left(tab).trimmed();
        const QString school = line.mid(tab + 1).trimmed();
        if (city.size() < 2 || school.size() < 2)
            continue;
        const QString key = city.toLower();
        data.titleByKey.insert(key, city);
        QStringList &list = data.schools[key];
        if (!list.contains(school))
            list.push_back(school);
        counts[key] += 1;
    }
    QList<QPair<int, QString>> order;
    for (auto it = counts.cbegin(); it != counts.cend(); ++it)
        order.push_back({it.value(), data.titleByKey.value(it.key())});
    std::sort(order.begin(), order.end(), [](const QPair<int, QString> &a, const QPair<int, QString> &b) {
        if (a.first != b.first)
            return a.first > b.first;
        return a.second < b.second;
    });
    for (const QPair<int, QString> &item : order)
        data.popular.push_back(item.second);
    return data;
}


} // namespace

AuthService::AuthService(Database *db, Session *session, PrefsStore *prefs, QObject *parent)
    : QObject(parent)
    , db_(db)
    , session_(session)
    , prefs_(prefs)
{
}

void AuthService::setError(const QString &error)
{
    if (lastError_ == error)
        return;
    lastError_ = error;
    emit lastErrorChanged();
}

void AuthService::setInfo(const QString &info)
{
    if (infoMessage_ == info)
        return;
    infoMessage_ = info;
    emit infoMessageChanged();
}

void AuthService::setDraftRole(const QString &v)
{
    if (draftRole_ == v)
        return;
    draftRole_ = v;
    emit draftChanged();
}

void AuthService::setDraftFirstName(const QString &v)
{
    if (draftFirst_ == v)
        return;
    draftFirst_ = v;
    emit draftChanged();
}

void AuthService::setDraftLastName(const QString &v)
{
    if (draftLast_ == v)
        return;
    draftLast_ = v;
    emit draftChanged();
}

void AuthService::setDraftCity(const QString &v)
{
    if (draftCity_ == v)
        return;
    draftCity_ = v;
    emit draftChanged();
}

void AuthService::setDraftInvite(const QString &v)
{
    const QString formatted = formatInvite(v);
    if (draftInvite_ == formatted)
        return;
    draftInvite_ = formatted;
    emit draftChanged();
}

void AuthService::setDraftSchoolName(const QString &v)
{
    if (draftSchoolName_ == v)
        return;
    draftSchoolName_ = v;
    emit draftChanged();
}

void AuthService::clearDraftIdentity()
{
    draftFirst_.clear();
    draftLast_.clear();
    draftPassword_.clear();
    draftCity_.clear();
    draftInvite_.clear();
    draftClassName_.clear();
    draftSchoolName_.clear();
    draftContactType_.clear();
    draftContactValue_.clear();
    proofPath_.clear();
    proofFileName_.clear();
    proofAppId_.clear();
    teacherApproved_ = false;
    codeSent_ = false;
    lastDevCode_.clear();
    emit draftChanged();
    emit infoMessageChanged();
}

QString AuthService::makePublicId(const QString &role)
{
    for (int i = 0; i < 40; ++i) {
        const int n = 100000 + QRandomGenerator::global()->bounded(900000);
        QString id = QString::number(n);
        if (role == QLatin1String("teacher"))
            id.prepend(QLatin1Char('U'));
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral("SELECT 1 FROM users WHERE public_id = ?"));
        q.addBindValue(id);
        if (q.exec() && !q.next())
            return id;
    }
    return QStringLiteral("100999");
}

QString AuthService::makeNickname(const QString &first, const QString &last, const QString &publicId)
{
    QString base = (first + last).toLower();
    base.remove(QRegularExpression(QStringLiteral("[^a-zа-яё0-9]"), QRegularExpression::CaseInsensitiveOption));
    if (base.isEmpty())
        base = QStringLiteral("user");
    if (base.size() > 12)
        base = base.left(12);
    QString cand = base;
    for (int i = 0; i < 30; ++i) {
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral("SELECT 1 FROM users WHERE lower(nickname) = lower(?)"));
        q.addBindValue(cand);
        if (q.exec() && !q.next())
            return cand;
        cand = base + publicId.right(3);
        if (i > 0)
            cand = base + QString::number(i);
    }
    return base + publicId;
}

QString AuthService::normalizeInvite(const QString &raw) const
{
    QString out;
    for (const QChar ch : raw.toUpper()) {
        if ((ch >= QLatin1Char('A') && ch <= QLatin1Char('Z')) || ch.isDigit())
            out.append(ch);
    }
    return out;
}

QString AuthService::formatInvite(const QString &raw) const
{
    const QString chars = normalizeInvite(raw).left(6);
    if (chars.size() > 3)
        return chars.left(3) + QLatin1Char('-') + chars.mid(3);
    return chars;
}

QString AuthService::detectContact(const QString &value) const
{
    const QString v = value.trimmed();
    static const QRegularExpression emailRe(QStringLiteral(R"(^[^@\s]+@[^@\s]+\.[^@\s]+$)"));
    static const QRegularExpression phoneRe(QStringLiteral(R"(^\+?[\d\s()\-.]{6,}$)"));
    if (emailRe.match(v).hasMatch())
        return QStringLiteral("email");
    if (phoneRe.match(v).hasMatch())
        return QStringLiteral("phone");
    return {};
}

QString AuthService::normalizeVerifyCode(const QString &raw) const
{
    QString joined;
    for (const QChar ch : raw.toUpper()) {
        if (!ch.isSpace() && ch != QLatin1Char('-'))
            joined.append(ch);
    }
    return joined;
}

QStringList AuthService::schoolSuggestions(const QString &city, const QString &query, int limit) const
{
    QStringList out;
    const QString c = city.trimmed();
    const QString q = query.trimmed();
    if (c.size() < 2 || limit <= 0)
        return out;

    const SchoolBook &book = schoolBook();
    QStringList pool = book.schools.value(c.toLower());
    if (pool.isEmpty()) {
        for (auto it = book.titleByKey.cbegin(); it != book.titleByKey.cend(); ++it) {
            if (it.value().startsWith(c, Qt::CaseInsensitive) || c.startsWith(it.value(), Qt::CaseInsensitive)) {
                pool = book.schools.value(it.key());
                break;
            }
        }
    }

    for (const QString &name : pool) {
        if (q.isEmpty() || name.contains(q, Qt::CaseInsensitive)) {
            out.push_back(name);
            if (out.size() >= limit)
                break;
        }
    }
    return out;
}

bool AuthService::applyWork(const QString &city, const QString &school)
{
    const QString c = city.trimmed();
    const QString s = school.trimmed();
    if (c.size() < 2 || s.size() < 2) {
        setError(QStringLiteral("Укажите город и школу"));
        return false;
    }
    draftCity_ = c;
    draftSchoolName_ = s;
    draftClassName_.clear();
    setError(QString());
    emit draftChanged();
    return true;
}

void AuthService::setProofPath(const QString &path)
{
    QString local = path;
    if (local.startsWith(QLatin1String("file:///")))
        local = local.mid(8);
    else if (local.startsWith(QLatin1String("file://")))
        local = local.mid(7);
#ifdef Q_OS_WIN
    local.replace(QLatin1Char('/'), QLatin1Char('\\'));
#endif
    proofPath_ = local;
    proofFileName_ = QFileInfo(local).fileName();
    setError(QString());
    setInfo(proofFileName_.isEmpty() ? QString() : QStringLiteral("Файл: %1").arg(proofFileName_));
    emit draftChanged();
}

bool AuthService::submitTeacherProof()
{
    if (proofPath_.isEmpty() || !QFileInfo::exists(proofPath_)) {
        setError(QStringLiteral("Прикрепите фото или скриншот"));
        return false;
    }
    const QString ext = QFileInfo(proofPath_).suffix().toLower();
    if (ext != QLatin1String("png") && ext != QLatin1String("jpg")
        && ext != QLatin1String("jpeg") && ext != QLatin1String("webp")) {
        setError(QStringLiteral("Нужна картинка: png, jpg или webp"));
        return false;
    }

    proofAppId_ = QUuid::createUuid().toString(QUuid::WithoutBraces).left(10);
    teacherApproved_ = false;
    proofRemote_ = false;

    if (remote_) {
        QFile photo(proofPath_);
        if (!photo.open(QIODevice::ReadOnly)) {
            setError(QStringLiteral("Файл не читается"));
            return false;
        }
        if (photo.size() > 6 * 1024 * 1024) {
            setError(QStringLiteral("Файл больше 6 МБ"));
            return false;
        }
        const QString name = (draftFirst_.trimmed() + QLatin1Char(' ') + draftLast_.trimmed()).trimmed();
        QJsonObject body;
        body.insert(QStringLiteral("name"), name);
        body.insert(QStringLiteral("city"), draftCity_);
        body.insert(QStringLiteral("school"), draftSchoolName_);
        body.insert(QStringLiteral("attachment_name"), proofFileName_);
        body.insert(QStringLiteral("attachment_base64"), QString::fromLatin1(photo.readAll().toBase64()));
        QJsonObject reply;
        QString netError;
        if (remote_->post(QStringLiteral("/api/teacher/proof"), body, QString(), reply, netError)) {
            proofAppId_ = reply.value(QStringLiteral("id")).toString();
            proofRemote_ = true;
            setError(QString());
            setInfo(QStringLiteral("Анкета #%1 отправлена. Когда её одобрят, нажмите «Проверить статус».")
                        .arg(proofAppId_));
            emit draftChanged();
            return true;
        }
        const bool offline = netError == QLatin1String("Нет связи с сервером")
                             || netError == QLatin1String("Сервер не отвечает")
                             || netError == QLatin1String("Нет такого адреса");
        if (!offline) {
            setError(netError);
            return false;
        }
    }

    QSqlQuery ins(db_->connection());
    ins.prepare(QStringLiteral(
        "INSERT INTO teacher_proofs (app_id, user_id, platform, proof_type, proof_value, "
        "city, school_name, display_name, status) VALUES (?,?,?,?,?,?,?,?,?)"));
    const QString name = (draftFirst_.trimmed() + QLatin1Char(' ') + draftLast_.trimmed()).trimmed();
    ins.addBindValue(proofAppId_);
    ins.addBindValue(QVariant()); // user ещё не создан
    ins.addBindValue(QStringLiteral("school_app"));
    ins.addBindValue(QStringLiteral("screenshot"));
    ins.addBindValue(proofPath_);
    ins.addBindValue(draftCity_);
    ins.addBindValue(draftSchoolName_);
    ins.addBindValue(name);
    ins.addBindValue(QStringLiteral("pending"));
    if (!ins.exec()) {
        setError(ins.lastError().text());
        return false;
    }

    setError(QString());
    setInfo(QStringLiteral("Анкета #%1 сохранена на этом устройстве.").arg(proofAppId_));
    emit draftChanged();
    return true;
}

bool AuthService::checkTeacherProofStatus()
{
    if (proofAppId_.isEmpty()) {
        setError(QStringLiteral("Сначала отправьте анкету"));
        return false;
    }
    if (proofRemote_) {
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/teacher/proof/") + proofAppId_;
        if (!remote_->get(path, QString(), reply, netError)) {
            setError(netError);
            return false;
        }
        const QString st = reply.value(QStringLiteral("status")).toString();
        if (st == QLatin1String("approved")) {
            teacherApproved_ = true;
            setError(QString());
            setInfo(QStringLiteral("Одобрено. Можно продолжить."));
            emit draftChanged();
            return true;
        }
        if (st == QLatin1String("rejected")) {
            teacherApproved_ = false;
            setError(QStringLiteral("Анкета отклонена. Пройдите регистрацию заново."));
            emit draftChanged();
            return false;
        }
        teacherApproved_ = false;
        setInfo(QStringLiteral("Пока на проверке."));
        emit draftChanged();
        return false;
    }

    if (remote_) {
        teacherApproved_ = false;
        setInfo(QStringLiteral("Анкета на проверке. Её подтверждает сервер, не этот телефон."));
        emit draftChanged();
        return false;
    }
    QSqlQuery upd(db_->connection());
    upd.prepare(QStringLiteral(
        "UPDATE teacher_proofs SET status = 'approved' WHERE app_id = ? AND status = 'pending'"));
    upd.addBindValue(proofAppId_);
    upd.exec();

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("SELECT status FROM teacher_proofs WHERE app_id = ? ORDER BY id DESC LIMIT 1"));
    q.addBindValue(proofAppId_);
    if (!q.exec() || !q.next()) {
        setError(QStringLiteral("Заявка не найдена"));
        return false;
    }
    const QString st = q.value(0).toString();
    if (st == QLatin1String("approved")) {
        teacherApproved_ = true;
        setError(QString());
        setInfo(QStringLiteral("Одобрено. Можно продолжить."));
        emit draftChanged();
        return true;
    }
    if (st == QLatin1String("rejected")) {
        teacherApproved_ = false;
        setError(QStringLiteral("Анкета отклонена. Пройдите регистрацию заново."));
        emit draftChanged();
        return false;
    }
    setInfo(QStringLiteral("Пока на проверке."));
    return false;
}

QStringList AuthService::citySuggestions(const QString &query, int limit) const
{
    QStringList out;
    const QString q = query.trimmed();
    if (limit <= 0)
        return out;
    const SchoolBook &book = schoolBook();
    const QStringList &cities = book.popular;
    if (q.isEmpty()) {
        for (const QString &city : cities) {
            out.push_back(city);
            if (out.size() >= limit)
                break;
        }
        return out;
    }
    for (const QString &city : cities) {
        if (city.startsWith(q, Qt::CaseInsensitive)) {
            out.push_back(city);
            if (out.size() >= limit)
                break;
        }
    }
    if (out.isEmpty()) {
        for (const QString &city : cities) {
            if (city.contains(q, Qt::CaseInsensitive)) {
                out.push_back(city);
                if (out.size() >= limit)
                    break;
            }
        }
    }
    return out;
}

bool AuthService::login(const QString &login, const QString &password, bool remember)
{
    const QString key = login.trimmed();
    if (key.isEmpty() || password.isEmpty()) {
        const QString reason = QStringLiteral("Введите логин и пароль");
        setError(reason);
        emit loginFailed(reason);
        return false;
    }

    if (remote_) {
        QJsonObject body;
        body.insert(QStringLiteral("login"), key);
        body.insert(QStringLiteral("password"), password);
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/login"), body, QString(), reply, netError)) {
            if (netError == QLatin1String("Нет связи с сервером")
                || netError == QLatin1String("Сервер не отвечает")) {
                setInfo(QStringLiteral("Сервер недоступен, вход только на этом устройстве"));
            } else {
                setError(netError);
                emit loginFailed(netError);
                return false;
            }
        } else {
            const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
            session_->setUser(user.value(QStringLiteral("id")).toInt(),
                              user.value(QStringLiteral("public_id")).toString(),
                              user.value(QStringLiteral("display_name")).toString(),
                              user.value(QStringLiteral("nickname")).toString(),
                              user.value(QStringLiteral("role")).toString());
            session_->setToken(reply.value(QStringLiteral("token")).toString());
            session_->save();
            setError(QString());
            emit loginSucceeded();
            return true;
        }
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, public_id, first_name, last_name, nickname, role, "
        "password_hash, password_salt, class_name, school_name FROM users "
        "WHERE public_id = ? OR lower(nickname) = lower(?) OR contact_value = ? LIMIT 1"));
    q.addBindValue(key);
    q.addBindValue(key);
    q.addBindValue(key);
    if (!q.exec() || !q.next()) {
        const QString reason = QStringLiteral("Пользователь не найден");
        setError(reason);
        emit loginFailed(reason);
        return false;
    }

    if (!Password::verify(password, q.value(6).toString(), q.value(7).toString())) {
        const QString reason = QStringLiteral("Неверный пароль");
        setError(reason);
        emit loginFailed(reason);
        return false;
    }

    if (removeIfInactive(q.value(0).toInt())) {
        const QString reason = QStringLiteral("Аккаунт удалён: слишком давно не заходили");
        setError(reason);
        emit loginFailed(reason);
        return false;
    }

    const QString display = (q.value(2).toString() + QLatin1Char(' ') + q.value(3).toString()).trimmed();
    session_->setUser(q.value(0).toInt(), q.value(1).toString(), display, q.value(4).toString(),
                      q.value(5).toString(), q.value(8).toString(), q.value(9).toString());
    QSqlQuery touch(db_->connection());
    touch.prepare(QStringLiteral("UPDATE users SET last_active_at = datetime('now') WHERE id = ?"));
    touch.addBindValue(session_->userId());
    touch.exec();

    if (remember)
        rememberSession();
    else
        session_->clearSaved();

    setError(QString());
    syncSelfPrivacy();
    emit loginSucceeded();
    return true;
}

void AuthService::dropSessionToken()
{
    if (!db_ || !session_ || session_->token().isEmpty())
        return;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("DELETE FROM auth_sessions WHERE token = ?"));
    q.addBindValue(session_->token());
    q.exec();
}

void AuthService::rememberSession()
{
    if (!db_ || !session_ || session_->userId() <= 0)
        return;
    QByteArray raw(32, '\0');
    QRandomGenerator::system()->generate(raw.data(), raw.data() + raw.size());
    const QString token = QString::fromLatin1(raw.toHex());
    QSqlQuery drop(db_->connection());
    drop.prepare(QStringLiteral("DELETE FROM auth_sessions WHERE user_id = ?"));
    drop.addBindValue(session_->userId());
    drop.exec();
    QSqlQuery ins(db_->connection());
    ins.prepare(QStringLiteral("INSERT INTO auth_sessions (token, user_id) VALUES (?,?)"));
    ins.addBindValue(token);
    ins.addBindValue(session_->userId());
    if (!ins.exec())
        return;
    session_->setToken(token);
    session_->save();
}

void AuthService::logout()
{
    if (prefs_ && prefs_->getBool(QStringLiteral("clear_on_logout"))) {
        prefs_->clearMediaCache();
        clearSearchHistory();
    }
    dropSessionToken();
    session_->clear();
    session_->clearSaved();
    setError(QString());
    setInfo(QString());
}

bool AuthService::restoreSession()
{
    if (!session_->load())
        return false;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        if (!remote_->get(QStringLiteral("/api/me"), session_->token(), reply, netError)) {
            session_->clear();
            session_->clearSaved();
            return false;
        }
        const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
        session_->setUser(user.value(QStringLiteral("id")).toInt(),
                          user.value(QStringLiteral("public_id")).toString(),
                          user.value(QStringLiteral("display_name")).toString(),
                          user.value(QStringLiteral("nickname")).toString(),
                          user.value(QStringLiteral("role")).toString());
        setError(QString());
        emit loginSucceeded();
        return true;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT u.id, u.public_id, u.first_name, u.last_name, u.nickname, u.role, "
        "u.class_name, u.school_name "
        "FROM users u JOIN auth_sessions s ON s.user_id = u.id "
        "WHERE s.token = ? LIMIT 1"));
    q.addBindValue(session_->token());
    if (!q.exec() || !q.next()) {
        session_->clear();
        session_->clearSaved();
        return false;
    }

    if (removeIfInactive(q.value(0).toInt())) {
        session_->clear();
        session_->clearSaved();
        setError(QStringLiteral("Аккаунт удалён: слишком давно не заходили"));
        return false;
    }

    const QString display = (q.value(2).toString() + QLatin1Char(' ') + q.value(3).toString()).trimmed();
    session_->setUser(q.value(0).toInt(), q.value(1).toString(), display, q.value(4).toString(),
                      q.value(5).toString(), q.value(6).toString(), q.value(7).toString());
    setError(QString());
    syncSelfPrivacy();
    emit loginSucceeded();
    return true;
}

bool AuthService::pullRemote()
{
    if (pulling_ || !remote_ || !session_ || !RemoteApi::active(session_) || !session_->loggedIn())
        return false;
    pulling_ = true;
    QJsonObject reply;
    QString netError;
    const bool ok = remote_->get(QStringLiteral("/api/live"), session_->token(), reply, netError, 4000);
    pulling_ = false;
    if (!ok) {
        if (netError.contains(QStringLiteral("заблокирован")))
            logout();
        return false;
    }
    const int rev = reply.value(QStringLiteral("rev")).toInt();
    const bool changed = rev != liveRev_;
    liveRev_ = rev;
    if (!changed)
        return true;
    const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
    const QString publicId = user.value(QStringLiteral("public_id")).toString();
    const QString display = user.value(QStringLiteral("display_name")).toString();
    const QString nick = user.value(QStringLiteral("nickname")).toString();
    const QString role = user.value(QStringLiteral("role")).toString();
    const QString className = user.value(QStringLiteral("class_name")).toString();
    const QString schoolName = user.value(QStringLiteral("school_name")).toString();
    if (session_->publicId() != publicId || session_->displayName() != display
        || session_->nickname() != nick || session_->role() != role
        || session_->className() != className || session_->schoolName() != schoolName) {
        session_->setUser(user.value(QStringLiteral("id")).toInt(session_->userId()),
                          publicId, display, nick, role, className, schoolName);
    }
    return true;
}

bool AuthService::changePassword(const QString &currentPassword, const QString &newPassword,
                                 const QString &repeatPassword)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QString why;
    if (!Password::acceptable(newPassword, &why)) {
        setError(why);
        return false;
    }
    if (newPassword != repeatPassword) {
        setError(QStringLiteral("Пароли не совпадают"));
        return false;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT password_hash, password_salt FROM users WHERE id = ? LIMIT 1"));
    q.addBindValue(session_->userId());
    if (!q.exec() || !q.next()) {
        setError(QStringLiteral("Пользователь не найден"));
        return false;
    }
    if (!Password::verify(currentPassword, q.value(0).toString(), q.value(1).toString())) {
        setError(QStringLiteral("Неверный текущий пароль"));
        return false;
    }

    const QByteArray salt = Password::randomSalt();
    QSqlQuery upd(db_->connection());
    upd.prepare(QStringLiteral(
        "UPDATE users SET password_hash = ?, password_salt = ? WHERE id = ?"));
    upd.addBindValue(Password::hash(newPassword, salt));
    upd.addBindValue(Password::saltField(salt));
    upd.addBindValue(session_->userId());
    if (!upd.exec()) {
        setError(QStringLiteral("Не удалось сохранить пароль"));
        return false;
    }
    setError(QString());
    setInfo(QStringLiteral("Пароль обновлён"));
    return true;
}

bool AuthService::setNewPassword(const QString &newPassword, const QString &repeatPassword)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QString why;
    if (!Password::acceptable(newPassword, &why)) {
        setError(why);
        return false;
    }
    if (newPassword != repeatPassword) {
        setError(QStringLiteral("Пароли не совпадают"));
        return false;
    }

    const QByteArray salt = Password::randomSalt();
    QSqlQuery upd(db_->connection());
    upd.prepare(QStringLiteral(
        "UPDATE users SET password_hash = ?, password_salt = ? WHERE id = ?"));
    upd.addBindValue(Password::hash(newPassword, salt));
    upd.addBindValue(Password::saltField(salt));
    upd.addBindValue(session_->userId());
    if (!upd.exec()) {
        setError(QStringLiteral("Не удалось сохранить пароль"));
        return false;
    }
    setError(QString());
    setInfo(QStringLiteral("Пароль обновлён"));
    return true;
}

bool AuthService::savePasswordDraft(const QString &password, const QString &repeat)
{
    const QString first = draftFirst_.trimmed();
    const QString last = draftLast_.trimmed();
    if (first.size() < 2 || last.size() < 2) {
        setError(QStringLiteral("Укажите имя и фамилию"));
        return false;
    }
    const QString clean = Password::withoutSpaces(password);
    const QString cleanRepeat = Password::withoutSpaces(repeat);
    QString why;
    if (!Password::acceptable(clean, &why)) {
        setError(why);
        return false;
    }
    if (clean != cleanRepeat) {
        setError(QStringLiteral("Пароли не совпадают"));
        return false;
    }
    draftPassword_ = clean;
    setError(QString());
    setInfo(QString());
    emit draftChanged();
    return true;
}

bool AuthService::applySchool(const QString &city, const QString &inviteCode)
{
    const QString cityVal = city.trimmed();
    if (cityVal.size() < 2) {
        setError(QStringLiteral("Город: минимум 2 символа"));
        return false;
    }
    const QString code = normalizeInvite(inviteCode);
    if (code.isEmpty()) {
        setError(QStringLiteral("Введите код приглашения от учителя"));
        return false;
    }
    if (code.size() != 6) {
        setError(QStringLiteral("Код класса — 6 символов (латиница и цифры)"));
        return false;
    }
    if (remote_) {
        QJsonObject reply;
        QString netError;
        if (!remote_->get(QStringLiteral("/api/invites/") + code, QString(), reply, netError)) {
            setError(netError.isEmpty() ? QStringLiteral("Код не найден — узнайте его у учителя") : netError);
            return false;
        }
        draftCity_ = cityVal;
        draftInvite_ = formatInvite(code);
        draftClassName_ = reply.value(QStringLiteral("class_name")).toString();
        if (draftClassName_.isEmpty())
            draftClassName_ = reply.value(QStringLiteral("title")).toString();
        draftSchoolName_ = reply.value(QStringLiteral("school_name")).toString();
        setError(QString());
        emit draftChanged();
        return true;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT class_name, school_name FROM classes "
        "WHERE upper(replace(replace(invite_code, '-', ''), ' ', '')) = ?"));
    q.addBindValue(code);
    if (!q.exec() || !q.next()) {
        setError(QStringLiteral("Код не найден — узнайте его у учителя или в чате класса"));
        return false;
    }

    draftCity_ = cityVal;
    draftInvite_ = formatInvite(code);
    draftClassName_ = q.value(0).toString();
    draftSchoolName_ = q.value(1).toString();
    setError(QString());
    emit draftChanged();
    return true;
}

bool AuthService::sendReport(const QString &targetPublicId, const QString &reason, const QString &details)
{
    if (!remote_ || !RemoteApi::active(session_)) {
        setError(QStringLiteral("Жалоба сохранится, когда есть связь с сервером"));
        return false;
    }
    QJsonObject body;
    body.insert(QStringLiteral("target_public_id"), targetPublicId.trimmed());
    body.insert(QStringLiteral("reason"), reason.trimmed().isEmpty() ? QStringLiteral("Другое") : reason.trimmed());
    body.insert(QStringLiteral("details"), details.trimmed().isEmpty() ? QStringLiteral("Жалоба из приложения") : details.trimmed());
    QJsonObject reply;
    QString netError;
    if (!remote_->post(QStringLiteral("/api/reports"), body, session_->token(), reply, netError)) {
        setError(netError);
        return false;
    }
    setError(QString());
    setInfo(QStringLiteral("Жалоба отправлена"));
    return true;
}

bool AuthService::sendSupport(const QString &message)
{
    const QString text = message.trimmed();
    if (text.size() < 4) {
        setError(QStringLiteral("Напишите, с чем нужна помощь"));
        return false;
    }
    if (!remote_ || !RemoteApi::active(session_)) {
        setError(QStringLiteral("Нет связи с сервером"));
        return false;
    }
    QJsonObject body;
    body.insert(QStringLiteral("name"), session_->displayName());
    body.insert(QStringLiteral("contact"), session_->publicId());
    body.insert(QStringLiteral("message"), text);
    QJsonObject reply;
    QString netError;
    if (!remote_->post(QStringLiteral("/api/support"), body, session_->token(), reply, netError)) {
        setError(netError);
        return false;
    }
    setError(QString());
    setInfo(QStringLiteral("Сообщение ушло в поддержку"));
    return true;
}

bool AuthService::sendRegistrationCode(const QString &contact)
{
    const QString value = contact.trimmed();
    const QString kind = detectContact(value);
    if (kind.isEmpty()) {
        setError(QStringLiteral("Введите почту (ivan@example.com) или номер (+79001234567)"));
        return false;
    }

    if (remote_) {
        QJsonObject body;
        body.insert(QStringLiteral("contact"), value);
        QJsonObject reply;
        QString netError;
        if (remote_->post(QStringLiteral("/api/register/code"), body, QString(), reply, netError)) {
            draftContactType_ = kind;
            draftContactValue_ = value;
            codeSent_ = true;
            serverCode_ = true;
            lastDevCode_.clear();
            callPhone_ = reply.value(QStringLiteral("call_phone")).toString();
            callPhoneAlt_ = reply.value(QStringLiteral("call_phone_alt")).toString();
            callConfirmed_ = reply.value(QStringLiteral("confirmed")).toBool();
            setError(QString());
            if (!callPhone_.isEmpty()) {
                setInfo(callConfirmed_
                            ? QStringLiteral("Номер подтверждён. Нажмите Далее.")
                            : QStringLiteral("Позвоните на номер. Звонок сразу сбросится, это бесплатно."));
            } else {
                setInfo(kind == QLatin1String("email")
                            ? QStringLiteral("Код отправлен на почту. Введите его здесь.")
                            : QStringLiteral("Код отправлен на номер. Введите его здесь."));
            }
            emit draftChanged();
            return true;
        }
        setError(netError.isEmpty() ? QStringLiteral("Не удалось отправить код") : netError);
        return false;
    }

    QString digits;
    for (int i = 0; i < 6; ++i)
        digits.append(QChar(QLatin1Char('0' + QRandomGenerator::global()->bounded(10))));

    // Локальное время — как в Python; без UTC, иначе в +3 код «истекает» сразу
    const QString expires = QDateTime::currentDateTime().addSecs(15 * 60)
                                .toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"));

    QSqlQuery wipe(db_->connection());
    wipe.prepare(QStringLiteral(
        "UPDATE registration_codes SET used = 1 "
        "WHERE channel = ? AND lower(target) = lower(?) AND used = 0"));
    wipe.addBindValue(kind);
    wipe.addBindValue(value);
    wipe.exec();

    QSqlQuery ins(db_->connection());
    ins.prepare(QStringLiteral(
        "INSERT INTO registration_codes (channel, target, code, expires_at) VALUES (?,?,?,?)"));
    ins.addBindValue(kind);
    ins.addBindValue(value);
    ins.addBindValue(digits);
    ins.addBindValue(expires);
    if (!ins.exec()) {
        setError(ins.lastError().text());
        return false;
    }

    draftContactType_ = kind;
    draftContactValue_ = value;
    codeSent_ = true;
    serverCode_ = false;
    callPhone_.clear();
    callPhoneAlt_.clear();
    callConfirmed_ = false;
    lastDevCode_ = digits;
    setError(QString());
    setInfo(QStringLiteral("Код хранится только здесь и действует 15 минут."));
    emit draftChanged();
    return true;
}

bool AuthService::createUserFromDraft()
{
    const QString first = draftFirst_.trimmed();
    const QString last = draftLast_.trimmed();
    if (first.size() < 2 || last.size() < 2 || !Password::acceptable(draftPassword_)) {
        setError(QStringLiteral("Данные регистрации неполные — начните сначала"));
        return false;
    }

    const QString role = draftRole_.isEmpty() ? QStringLiteral("student") : draftRole_;
    const QString publicId = makePublicId(role);
    const QString nick = role == QLatin1String("teacher")
        ? QString()
        : makeNickname(first, last, publicId);
    const QByteArray salt = Password::randomSalt();

    QSqlQuery ins(db_->connection());
    const QString sql = QStringLiteral(
        "INSERT INTO users (public_id, role, first_name, last_name, nickname, "
        "password_hash, password_salt, contact_type, contact_value, contact_verified, "
        "city, class_name, school_name, terms_accepted, last_active_at) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)");
    if (!ins.prepare(sql)) {
        setError(QStringLiteral("Не удалось создать аккаунт: %1").arg(ins.lastError().text()));
        return false;
    }
    ins.addBindValue(publicId);
    ins.addBindValue(role);
    ins.addBindValue(first);
    ins.addBindValue(last);
    ins.addBindValue(nick);
    ins.addBindValue(Password::hash(draftPassword_, salt));
    ins.addBindValue(Password::saltField(salt));
    ins.addBindValue(draftContactType_);
    ins.addBindValue(draftContactValue_);
    ins.addBindValue(1);
    ins.addBindValue(draftCity_);
    ins.addBindValue(draftClassName_);
    ins.addBindValue(draftSchoolName_);
    ins.addBindValue(1);
    ins.addBindValue(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")));
    if (!ins.exec()) {
        setError(QStringLiteral("Не удалось создать аккаунт: %1").arg(ins.lastError().text()));
        return false;
    }

    const int id = ins.lastInsertId().toInt();
    if (role == QLatin1String("teacher") && !proofAppId_.isEmpty()) {
        QSqlQuery link(db_->connection());
        link.prepare(QStringLiteral(
            "UPDATE teacher_proofs SET user_id = ?, status = 'approved' WHERE app_id = ?"));
        link.addBindValue(id);
        link.addBindValue(proofAppId_);
        link.exec();
        QSqlQuery ver(db_->connection());
        ver.prepare(QStringLiteral("UPDATE users SET teacher_verified = 1 WHERE id = ?"));
        ver.addBindValue(id);
        ver.exec();
    }

    const QString display = (first + QLatin1Char(' ') + last).trimmed();
    session_->setUser(id, publicId, display, nick, role, draftClassName_, draftSchoolName_);
    if (remote_) {
        QJsonObject body;
        body.insert(QStringLiteral("first_name"), first);
        body.insert(QStringLiteral("last_name"), last);
        body.insert(QStringLiteral("password"), draftPassword_);
        body.insert(QStringLiteral("role"), role);
        if (serverCode_) {
            body.insert(QStringLiteral("contact"), draftContactValue_);
            if (!pendingCode_.isEmpty())
                body.insert(QStringLiteral("code"), pendingCode_);
        }
        if (proofRemote_ && !proofAppId_.isEmpty())
            body.insert(QStringLiteral("proof_id"), proofAppId_);
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/register"), body, QString(), reply, netError)) {
            if (serverCode_ || proofRemote_) {
                setError(netError);
                return false;
            }
        } else {
            const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
            session_->setUser(user.value(QStringLiteral("id")).toInt(),
                              user.value(QStringLiteral("public_id")).toString(),
                              user.value(QStringLiteral("display_name")).toString(),
                              user.value(QStringLiteral("nickname")).toString(),
                              user.value(QStringLiteral("role")).toString(),
                              draftClassName_, draftSchoolName_);
            session_->setToken(reply.value(QStringLiteral("token")).toString());
            session_->save();
            clearDraftIdentity();
            setError(QString());
            setInfo(QString());
            emit registered();
            emit loginSucceeded();
            return true;
        }
    }
    rememberSession();
    clearDraftIdentity();
    setError(QString());
    setInfo(QString());
    emit registered();
    emit loginSucceeded();
    return true;
}

bool AuthService::pollPhoneCall()
{
    if (!remote_ || callPhone_.isEmpty() || draftContactValue_.isEmpty() || callConfirmed_)
        return callConfirmed_;
    QJsonObject reply;
    QString netError;
    const QString path = QStringLiteral("/api/register/call?contact=")
                         + QString::fromUtf8(QUrl::toPercentEncoding(draftContactValue_));
    if (!remote_->get(path, QString(), reply, netError, 8000)) {
        if (!netError.isEmpty())
            setError(netError);
        return false;
    }
    setError(QString());
    callPhone_ = reply.value(QStringLiteral("call_phone")).toString();
    callPhoneAlt_ = reply.value(QStringLiteral("call_phone_alt")).toString();
    callConfirmed_ = reply.value(QStringLiteral("confirmed")).toBool();
    if (callConfirmed_)
        setInfo(QStringLiteral("Номер подтверждён. Нажмите Далее."));
    emit draftChanged();
    return callConfirmed_;
}

bool AuthService::completeRegistration(const QString &code)
{
    if (session_->loggedIn())
        return true;
    if (draftContactValue_.isEmpty() || draftContactType_.isEmpty()) {
        setError(QStringLiteral("Сначала укажите почту/телефон и запросите код"));
        return false;
    }
    if (!codeSent_) {
        setError(QStringLiteral("Сначала запросите код"));
        return false;
    }
    if (!callPhone_.isEmpty()) {
        if (!callConfirmed_ && !pollPhoneCall()) {
            setError(QStringLiteral("Звонок ещё не поступил. Позвоните на номер и подождите"));
            return false;
        }
        pendingCode_.clear();
        return createUserFromDraft();
    }
    const QString entered = normalizeVerifyCode(code);
    if (entered.isEmpty()) {
        setError(QStringLiteral("Введите код подтверждения"));
        return false;
    }
    if (serverCode_) {
        pendingCode_ = entered;
        return createUserFromDraft();
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, code, expires_at FROM registration_codes "
        "WHERE channel = ? AND lower(target) = lower(?) AND used = 0 "
        "ORDER BY id DESC LIMIT 1"));
    q.addBindValue(draftContactType_);
    q.addBindValue(draftContactValue_);
    if (!q.exec() || !q.next()) {
        setError(QStringLiteral("Код не запрашивался. Нажмите «Получить код»"));
        return false;
    }

    QDateTime exp = QDateTime::fromString(q.value(2).toString(), QStringLiteral("yyyy-MM-dd HH:mm:ss"));
    exp.setTimeSpec(Qt::LocalTime);
    if (exp.isValid() && exp < QDateTime::currentDateTime()) {
        setError(QStringLiteral("Срок действия кода истёк, запросите новый"));
        return false;
    }
    if (entered != q.value(1).toString().trimmed().toUpper()) {
        setError(QStringLiteral("Неверный код"));
        return false;
    }

    const int codeId = q.value(0).toInt();
    if (!createUserFromDraft())
        return false;

    QSqlQuery mark(db_->connection());
    mark.prepare(QStringLiteral("UPDATE registration_codes SET used = 1 WHERE id = ?"));
    mark.addBindValue(codeId);
    mark.exec();
    return true;
}

bool AuthService::registerWithPassword(const QString &password, const QString &repeat)
{
    // Совместимость: сразу создать аккаунт без школы/контакта (учитель / старый путь)
    if (!savePasswordDraft(password, repeat))
        return false;
    return createUserFromDraft();
}

QVariantList AuthService::searchUsers(const QString &query, int limit, bool byNickname)
{
    QVariantList out;
    const QString qstr = query.trimmed();
    if (qstr.isEmpty() || !session_->loggedIn() || limit <= 0)
        return out;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/users?q=") + QString::fromUtf8(QUrl::toPercentEncoding(qstr));
        if (!remote_->get(path, session_->token(), reply, netError))
            return out;
        const QJsonArray people = reply.value(QStringLiteral("users")).toArray();
        for (const QJsonValue &item : people) {
            const QJsonObject user = item.toObject();
            QVariantMap m;
            m.insert(QStringLiteral("userId"), user.value(QStringLiteral("id")).toInt());
            m.insert(QStringLiteral("publicId"), user.value(QStringLiteral("public_id")).toString());
            m.insert(QStringLiteral("displayName"), user.value(QStringLiteral("display_name")).toString());
            m.insert(QStringLiteral("nickname"), user.value(QStringLiteral("nickname")).toString());
            m.insert(QStringLiteral("role"), user.value(QStringLiteral("role")).toString());
            out.push_back(m);
            if (out.size() >= limit)
                break;
        }
        return out;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, public_id, first_name, last_name, nickname, role FROM users "
        "WHERE id != ? ORDER BY first_name"));
    q.addBindValue(session_->userId());
    if (!q.exec())
        return out;

    const QString mePid = session_->publicId();
    while (q.next() && out.size() < limit) {
        const QString pid = q.value(1).toString();
        const QString first = q.value(2).toString();
        const QString last = q.value(3).toString();
        const QString nick = q.value(4).toString();
        const QString full = (first + QLatin1Char(' ') + last).trimmed();
        const QString role = q.value(5).toString();
        if (role == QLatin1String("contact"))
            continue;
        const auto hit = [&](const QString &value) {
            return value.contains(qstr, Qt::CaseInsensitive);
        };
        const bool nickHit = byNickname && hit(nick);
        if (!hit(pid) && !nickHit && !hit(first) && !hit(last) && !hit(full))
            continue;
        if (prefs_) {
            if (!prefs_->visibleInSearch(pid))
                continue;
            if (prefs_->isBlocked(mePid, pid) || prefs_->isBlocked(pid, mePid))
                continue;
        }
        QVariantMap m;
        m.insert(QStringLiteral("userId"), q.value(0).toInt());
        m.insert(QStringLiteral("publicId"), pid);
        const bool hideAvatar = prefs_ && prefs_->privacyFor(pid).value(QStringLiteral("hide_avatar")).toBool();
        m.insert(QStringLiteral("firstName"), hideAvatar ? QStringLiteral("?") : first);
        m.insert(QStringLiteral("lastName"), hideAvatar ? QString() : last);
        m.insert(QStringLiteral("nickname"), nick);
        m.insert(QStringLiteral("role"), q.value(5).toString());
        m.insert(QStringLiteral("displayName"),
                 hideAvatar ? QStringLiteral("Пользователь") : full);
        out.push_back(m);
    }
    return out;
}

void AuthService::rememberSearchUser(int targetUserId)
{
    if (!session_->loggedIn() || targetUserId <= 0)
        return;
    QSqlQuery del(db_->connection());
    del.prepare(QStringLiteral(
        "DELETE FROM search_history WHERE owner_id = ? AND target_user_id = ?"));
    del.addBindValue(session_->userId());
    del.addBindValue(targetUserId);
    del.exec();
    QSqlQuery ins(db_->connection());
    ins.prepare(QStringLiteral(
        "INSERT INTO search_history (owner_id, target_user_id, created_at) "
        "VALUES (?,?,datetime('now'))"));
    ins.addBindValue(session_->userId());
    ins.addBindValue(targetUserId);
    ins.exec();
}

QVariantList AuthService::searchHistory(int limit)
{
    QVariantList out;
    if (!session_->loggedIn())
        return out;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT u.id, u.public_id, u.first_name, u.last_name, u.nickname, u.role "
        "FROM search_history h "
        "JOIN users u ON u.id = h.target_user_id "
        "WHERE h.owner_id = ? ORDER BY h.id DESC LIMIT ?"));
    q.addBindValue(session_->userId());
    q.addBindValue(limit);
    if (!q.exec())
        return out;
    while (q.next()) {
        QVariantMap m;
        m.insert(QStringLiteral("userId"), q.value(0).toInt());
        m.insert(QStringLiteral("publicId"), q.value(1).toString());
        m.insert(QStringLiteral("displayName"),
                 (q.value(2).toString() + QLatin1Char(' ') + q.value(3).toString()).trimmed());
        m.insert(QStringLiteral("nickname"), q.value(4).toString());
        m.insert(QStringLiteral("role"), q.value(5).toString());
        out.push_back(m);
    }
    return out;
}

void AuthService::clearSearchHistory()
{
    if (!session_->loggedIn())
        return;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("DELETE FROM search_history WHERE owner_id = ?"));
    q.addBindValue(session_->userId());
    q.exec();
    if (prefs_)
        prefs_->clearSearchHistory();
}

QVariantList AuthService::listAccounts(int limit)
{
    QVariantList out;
    if (!session_->loggedIn())
        return out;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, public_id, first_name, last_name, nickname, role FROM users "
        "WHERE id != ? ORDER BY first_name LIMIT ?"));
    q.addBindValue(session_->userId());
    q.addBindValue(limit);
    if (!q.exec())
        return out;
    const QString mePid = session_->publicId();
    while (q.next()) {
        const QString pid = q.value(1).toString();
        if (prefs_ && (prefs_->isBlocked(mePid, pid) || !prefs_->visibleInSearch(pid)))
            continue;
        if (q.value(5).toString() == QLatin1String("contact"))
            continue;
        QVariantMap m;
        m.insert(QStringLiteral("userId"), q.value(0).toInt());
        m.insert(QStringLiteral("publicId"), pid);
        m.insert(QStringLiteral("displayName"),
                 (q.value(2).toString() + QLatin1Char(' ') + q.value(3).toString()).trimmed());
        m.insert(QStringLiteral("nickname"), q.value(4).toString());
        m.insert(QStringLiteral("role"), q.value(5).toString());
        out.push_back(m);
    }
    return out;
}

bool AuthService::deleteAccount()
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    const int id = session_->userId();
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("DELETE FROM users WHERE id = ?"));
    q.addBindValue(id);
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }
    logout();
    setInfo(QStringLiteral("Аккаунт удалён"));
    return true;
}

void AuthService::setInactiveDeleteMonths(int months)
{
    if (!session_->loggedIn())
        return;
    QSqlQuery q(db_->connection());
    // column may exist from migrations; ignore failure
    q.prepare(QStringLiteral("UPDATE users SET inactive_delete_months = ? WHERE id = ?"));
    q.addBindValue(months);
    q.addBindValue(session_->userId());
    q.exec();
    if (prefs_) {
        QString key = QStringLiteral("1y");
        if (months <= 3) key = QStringLiteral("3m");
        else if (months <= 6) key = QStringLiteral("6m");
        else if (months <= 12) key = QStringLiteral("1y");
        else if (months <= 18) key = QStringLiteral("18m");
        else key = QStringLiteral("2y");
        prefs_->setInactivityPeriod(key);
    }
}

void AuthService::syncSelfPrivacy()
{
    if (!prefs_ || !session_->loggedIn())
        return;
    const QString pid = session_->publicId();
    const QStringList boolKeys = {
        QStringLiteral("hide_contact"), QStringLiteral("hide_last_seen"),
        QStringLiteral("hide_avatar"),  QStringLiteral("hide_groups"),
        QStringLiteral("hide_search"),  QStringLiteral("read_receipts"),
        QStringLiteral("typing")};
    for (const QString &k : boolKeys)
        prefs_->setPrivacyFor(pid, k, prefs_->getBool(k));
    prefs_->setPrivacyFor(pid, QStringLiteral("who_can_write"), prefs_->whoCanWrite());
}

bool AuthService::removeIfInactive(int userId)
{
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT last_active_at, inactive_delete_months FROM users WHERE id = ?"));
    q.addBindValue(userId);
    if (!q.exec() || !q.next())
        return false;
    const QString raw = q.value(0).toString().trimmed();
    if (raw.isEmpty())
        return false;
    QDateTime last = QDateTime::fromString(raw, Qt::ISODate);
    if (!last.isValid())
        last = QDateTime::fromString(raw, QStringLiteral("yyyy-MM-dd HH:mm:ss"));
    if (!last.isValid())
        return false;
    int months = q.value(1).toInt();
    if (months < 3)
        months = 12;
    if (last.daysTo(QDateTime::currentDateTime()) <= months * 30)
        return false;
    QSqlQuery del(db_->connection());
    del.prepare(QStringLiteral("DELETE FROM users WHERE id = ?"));
    del.addBindValue(userId);
    return del.exec();
}

QVariantMap AuthService::accountCard() const
{
    QVariantMap m;
    m.insert(QStringLiteral("termsAccepted"), false);
    m.insert(QStringLiteral("inactiveMonths"), 12);
    m.insert(QStringLiteral("contactValue"), QString());
    if (!session_->loggedIn())
        return m;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT terms_accepted, inactive_delete_months, contact_value FROM users WHERE id = ?"));
    q.addBindValue(session_->userId());
    if (!q.exec() || !q.next())
        return m;
    m.insert(QStringLiteral("termsAccepted"), q.value(0).toInt() != 0);
    m.insert(QStringLiteral("inactiveMonths"), q.value(1).toInt());
    m.insert(QStringLiteral("contactValue"), q.value(2).toString());
    return m;
}

bool AuthService::acceptTerms()
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("UPDATE users SET terms_accepted = 1 WHERE id = ?"));
    q.addBindValue(session_->userId());
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }
    setInfo(QStringLiteral("Согласие с правилами записано"));
    setError(QString());
    return true;
}

QVariantMap AuthService::myProfile() const
{
    QVariantMap m;
    if (!session_->loggedIn())
        return m;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        if (remote_->get(QStringLiteral("/api/me"), session_->token(), reply, netError)) {
            const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
            m.insert(QStringLiteral("firstName"), user.value(QStringLiteral("first_name")).toString());
            m.insert(QStringLiteral("lastName"), user.value(QStringLiteral("last_name")).toString());
            m.insert(QStringLiteral("nickname"), user.value(QStringLiteral("nickname")).toString());
            m.insert(QStringLiteral("contact"), user.value(QStringLiteral("contact_value")).toString());
            m.insert(QStringLiteral("status"), user.value(QStringLiteral("status_text")).toString());
            m.insert(QStringLiteral("publicId"), user.value(QStringLiteral("public_id")).toString());
            m.insert(QStringLiteral("role"), user.value(QStringLiteral("role")).toString());
            m.insert(QStringLiteral("className"), user.value(QStringLiteral("class_name")).toString());
            m.insert(QStringLiteral("schoolName"), user.value(QStringLiteral("school_name")).toString());
            return m;
        }
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT first_name, last_name, nickname, contact_value, status_text, "
        "public_id, role, class_name, school_name, avatar_path FROM users WHERE id = ?"));
    q.addBindValue(session_->userId());
    if (!q.exec() || !q.next())
        return m;
    m.insert(QStringLiteral("firstName"), q.value(0).toString());
    m.insert(QStringLiteral("lastName"), q.value(1).toString());
    m.insert(QStringLiteral("nickname"), q.value(2).toString());
    m.insert(QStringLiteral("contact"), q.value(3).toString());
    m.insert(QStringLiteral("status"), q.value(4).toString());
    m.insert(QStringLiteral("publicId"), q.value(5).toString());
    m.insert(QStringLiteral("role"), q.value(6).toString());
    m.insert(QStringLiteral("className"), q.value(7).toString());
    m.insert(QStringLiteral("schoolName"), q.value(8).toString());
    m.insert(QStringLiteral("avatarUrl"), avatarFileUrl(q.value(9).toString()));
    return m;
}

QString AuthService::myAvatarUrl() const
{
    if (!session_ || !session_->loggedIn())
        return {};
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("SELECT avatar_path FROM users WHERE id = ?"));
    q.addBindValue(session_->userId());
    if (!q.exec() || !q.next())
        return {};
    return avatarFileUrl(q.value(0).toString());
}

bool AuthService::setMyAvatar(const QString &sourceUrl)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QString local = sourceUrl.trimmed();
    if (local.startsWith(QLatin1String("file:"), Qt::CaseInsensitive))
        local = QUrl(local).toLocalFile();
    const QFileInfo src(local);
    if (!src.exists() || !src.isFile()) {
        setError(QStringLiteral("Файл не найден"));
        return false;
    }
    QString ext = src.suffix().toLower();
    if (ext == QLatin1String("jpeg"))
        ext = QStringLiteral("jpg");
    if (ext != QLatin1String("png") && ext != QLatin1String("jpg") && ext != QLatin1String("webp")) {
        setError(QStringLiteral("Нужна картинка PNG, JPG или WEBP"));
        return false;
    }
    QString currentAvatar;
    {
        QSqlQuery cur(db_->connection());
        cur.prepare(QStringLiteral("SELECT avatar_path FROM users WHERE id = ?"));
        cur.addBindValue(session_->userId());
        if (cur.exec() && cur.next())
            currentAvatar = cur.value(0).toString();
    }
    const AvatarGateResult gate = checkAvatarFile(local, currentAvatar);
    if (!gate.ok) {
        setError(gate.reason.isEmpty()
                     ? QStringLiteral("Фото не прошло автоматическую проверку")
                     : gate.reason);
        return false;
    }

    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
             + QStringLiteral("/avatars"));
    if (!dir.mkpath(QStringLiteral("."))) {
        setError(QStringLiteral("Не удалось создать папку аватаров"));
        return false;
    }
    const QString base = QString::number(session_->userId());
    const QStringList exts = {QStringLiteral("png"), QStringLiteral("jpg"), QStringLiteral("webp")};
    for (const QString &e : exts)
        QFile::remove(dir.filePath(base + QLatin1Char('.') + e));
    const QString dest = dir.filePath(base + QLatin1Char('.') + ext);
    if (!QFile::copy(local, dest)) {
        setError(QStringLiteral("Не удалось сохранить фото"));
        return false;
    }

    QSqlQuery upd(db_->connection());
    upd.prepare(QStringLiteral("UPDATE users SET avatar_path = ? WHERE id = ?"));
    upd.addBindValue(dest);
    upd.addBindValue(session_->userId());
    if (!upd.exec()) {
        setError(QStringLiteral("Не удалось записать фото в профиль"));
        return false;
    }
    setError(QString());
    setInfo(QStringLiteral("Фото обновлено"));
    emit avatarChanged();
    return true;
}

bool AuthService::clearMyAvatar()
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
             + QStringLiteral("/avatars"));
    const QString base = QString::number(session_->userId());
    const QStringList exts = {QStringLiteral("png"), QStringLiteral("jpg"), QStringLiteral("webp")};
    for (const QString &e : exts)
        QFile::remove(dir.filePath(base + QLatin1Char('.') + e));
    QSqlQuery upd(db_->connection());
    upd.prepare(QStringLiteral("UPDATE users SET avatar_path = NULL WHERE id = ?"));
    upd.addBindValue(session_->userId());
    if (!upd.exec()) {
        setError(QStringLiteral("Не удалось убрать фото"));
        return false;
    }
    setError(QString());
    setInfo(QStringLiteral("Фото убрано"));
    emit avatarChanged();
    return true;
}

bool AuthService::updateMyProfile(const QString &firstName, const QString &lastName,
                                  const QString &nickname, const QString &contact,
                                  const QString &status)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    const QString first = firstName.trimmed();
    const QString last = lastName.trimmed();
    QString nick = nickname.trimmed();
    if (nick.startsWith(QLatin1Char('@')))
        nick = nick.mid(1).trimmed();
    const QString cv = contact.trimmed();
    const QString about = status.trimmed();

    if (first.size() < 2 || last.size() < 2) {
        setError(QStringLiteral("Имя и фамилия — минимум 2 символа"));
        return false;
    }
    const QString nameAll = first + last;
    for (const QChar ch : nameAll) {
        if (ch.isDigit()) {
            setError(QStringLiteral("В имени и фамилии не может быть цифр"));
            return false;
        }
    }
    if (!nick.isEmpty()) {
        if (nick.size() < 3) {
            setError(QStringLiteral("Ник должен быть не короче 3 символов"));
            return false;
        }
        static const QRegularExpression nickRe(QStringLiteral("^[A-Za-z0-9_.]+$"));
        if (!nickRe.match(nick).hasMatch()) {
            setError(QStringLiteral("Ник только латиницей: буквы, цифры, _ и ."));
            return false;
        }
        QSqlQuery taken(db_->connection());
        taken.prepare(QStringLiteral(
            "SELECT id FROM users WHERE lower(nickname) = lower(?) AND id != ?"));
        taken.addBindValue(nick);
        taken.addBindValue(session_->userId());
        if (!taken.exec()) {
            setError(taken.lastError().text());
            return false;
        }
        if (taken.next()) {
            setError(QStringLiteral("Такой ник уже занят"));
            return false;
        }
    }

    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject body;
        body.insert(QStringLiteral("first_name"), first);
        body.insert(QStringLiteral("last_name"), last);
        body.insert(QStringLiteral("nickname"), nick);
        body.insert(QStringLiteral("contact_value"), cv);
        body.insert(QStringLiteral("status_text"), about);
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/me"), body, session_->token(), reply, netError)) {
            setError(netError);
            return false;
        }
        const QString display = (first + QLatin1Char(' ') + last).trimmed();
        session_->setUser(session_->userId(), session_->publicId(), display, nick,
                          session_->role(), session_->className(), session_->schoolName());
        setInfo(QStringLiteral("Профиль обновлён"));
        setError(QString());
        return true;
    }

    QString contactType;
    if (!cv.isEmpty()) {
        int digits = 0;
        for (const QChar ch : cv)
            if (ch.isDigit())
                ++digits;
        contactType = digits >= 7 ? QStringLiteral("phone") : QStringLiteral("email");
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "UPDATE users SET first_name = ?, last_name = ?, nickname = ?, "
        "contact_value = ?, contact_type = ?, status_text = ? WHERE id = ?"));
    q.addBindValue(first);
    q.addBindValue(last);
    q.addBindValue(nick.isEmpty() ? QVariant() : QVariant(nick));
    q.addBindValue(cv.isEmpty() ? QVariant() : QVariant(cv));
    q.addBindValue(contactType.isEmpty() ? QVariant() : QVariant(contactType));
    q.addBindValue(about);
    q.addBindValue(session_->userId());
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }

    const QString display = (first + QLatin1Char(' ') + last).trimmed();
    session_->setUser(session_->userId(), session_->publicId(), display, nick,
                      session_->role(), session_->className(), session_->schoolName());
    setInfo(QStringLiteral("Профиль обновлён"));
    setError(QString());
    return true;
}

bool AuthService::updateStatusText(const QString &status)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("UPDATE users SET status_text = ? WHERE id = ?"));
    q.addBindValue(status.trimmed());
    q.addBindValue(session_->userId());
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }
    setInfo(QStringLiteral("Статус обновлён"));
    setError(QString());
    return true;
}

int AuthService::addContactByAddress(const QString &address, const QString &alias)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return 0;
    }
    const QString raw = address.trimmed();
    const QString name = alias.trimmed();
    if (name.isEmpty()) {
        setError(QStringLiteral("Напишите, как записать контакт"));
        return 0;
    }
    const bool email = raw.contains(QLatin1Char('@'));
    QString digits;
    for (const QChar ch : raw) {
        if (ch.isDigit())
            digits += ch;
    }
    if (email) {
        if (raw.startsWith(QLatin1Char('@')) || !raw.contains(QLatin1Char('.'))) {
            setError(QStringLiteral("Введите почту"));
            return 0;
        }
    } else if (digits.size() < 7) {
        setError(QStringLiteral("Введите телефон или почту"));
        return 0;
    }

    int other = 0;
    QSqlQuery find(db_->connection());
    if (email) {
        find.prepare(QStringLiteral(
            "SELECT id FROM users WHERE id != ? AND lower(contact_value) = lower(?) LIMIT 1"));
        find.addBindValue(session_->userId());
        find.addBindValue(raw);
        if (find.exec() && find.next())
            other = find.value(0).toInt();
    } else {
        find.prepare(QStringLiteral(
            "SELECT id, contact_value FROM users WHERE id != ? AND contact_value IS NOT NULL"));
        find.addBindValue(session_->userId());
        if (find.exec()) {
            while (find.next()) {
                QString have;
                for (const QChar ch : find.value(1).toString()) {
                    if (ch.isDigit())
                        have += ch;
                }
                if (!have.isEmpty() && (have == digits || have.endsWith(digits) || digits.endsWith(have))) {
                    other = find.value(0).toInt();
                    break;
                }
            }
        }
    }

    if (other <= 0) {
        const QByteArray salt = Password::randomSalt();
        const QString pid = QStringLiteral("C") + QString::number(QDateTime::currentMSecsSinceEpoch() % 1000000000);
        QSqlQuery ins(db_->connection());
        ins.prepare(QStringLiteral(
            "INSERT INTO users (public_id, role, first_name, last_name, nickname, "
            "password_hash, password_salt, contact_type, contact_value, contact_verified) "
            "VALUES (?,?,?,?,?,?,?,?,?,0)"));
        ins.addBindValue(pid);
        ins.addBindValue(QStringLiteral("contact"));
        ins.addBindValue(name);
        ins.addBindValue(QString());
        ins.addBindValue(QString());
        ins.addBindValue(Password::hash(QUuid::createUuid().toString(), salt));
        ins.addBindValue(Password::saltField(salt));
        ins.addBindValue(email ? QStringLiteral("email") : QStringLiteral("phone"));
        ins.addBindValue(email ? raw : digits);
        if (!ins.exec()) {
            setError(QStringLiteral("Не удалось создать контакт"));
            return 0;
        }
        other = ins.lastInsertId().toInt();
    }

    QSqlQuery link(db_->connection());
    link.prepare(QStringLiteral(
        "INSERT INTO contacts (owner_id, contact_id, alias) VALUES (?,?,?) "
        "ON CONFLICT(owner_id, contact_id) DO UPDATE SET alias = excluded.alias"));
    link.addBindValue(session_->userId());
    link.addBindValue(other);
    link.addBindValue(name);
    if (!link.exec()) {
        setError(QStringLiteral("Не удалось сохранить контакт"));
        return 0;
    }
    setError(QString());
    setInfo(QStringLiteral("Контакт добавлен"));
    return other;
}

bool AuthService::addContactByPublicId(const QString &publicId)
{
    if (!session_->loggedIn())
        return false;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject body;
        body.insert(QStringLiteral("public_id"), publicId.trimmed());
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/chats"), body, session_->token(), reply, netError)) {
            setError(netError);
            return false;
        }
        setError(QString());
        return true;
    }
    QSqlQuery find(db_->connection());
    find.prepare(QStringLiteral("SELECT id FROM users WHERE public_id = ?"));
    find.addBindValue(publicId.trimmed());
    if (!find.exec() || !find.next()) {
        setError(QStringLiteral("Пользователь с таким ID не найден"));
        return false;
    }
    const int other = find.value(0).toInt();
    if (other == session_->userId()) {
        setError(QStringLiteral("Нельзя добавить самого себя"));
        return false;
    }
    QSqlQuery ins(db_->connection());
    ins.prepare(QStringLiteral("INSERT OR IGNORE INTO contacts (owner_id, contact_id) VALUES (?,?)"));
    ins.addBindValue(session_->userId());
    ins.addBindValue(other);
    ins.exec();
    ins.bindValue(0, other);
    ins.bindValue(1, session_->userId());
    ins.exec();
    setError(QString());
    return true;
}
