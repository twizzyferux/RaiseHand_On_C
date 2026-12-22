#include "db/Database.hpp"
#include "core/Password.hpp"

#include <QByteArray>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QDir>
#include <QDirIterator>

#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <aclapi.h>

namespace {

void lockPathToCurrentUser(const QString &path, bool directory)
{
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return;
    DWORD len = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &len);
    QByteArray userBuf(int(len), '\0');
    if (!GetTokenInformation(token, TokenUser, userBuf.data(), len, &len)) {
        CloseHandle(token);
        return;
    }
    const PSID sid = reinterpret_cast<TOKEN_USER *>(userBuf.data())->User.Sid;
    EXPLICIT_ACCESSW access;
    ZeroMemory(&access, sizeof(access));
    access.grfAccessPermissions = GENERIC_ALL;
    access.grfAccessMode = SET_ACCESS;
    access.grfInheritance = directory ? SUB_CONTAINERS_AND_OBJECTS_INHERIT : NO_INHERITANCE;
    access.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    access.Trustee.TrusteeType = TRUSTEE_IS_USER;
    access.Trustee.ptstrName = reinterpret_cast<LPWSTR>(sid);
    PACL acl = nullptr;
    if (SetEntriesInAclW(1, &access, nullptr, &acl) == ERROR_SUCCESS) {
        SetNamedSecurityInfoW(const_cast<wchar_t *>(reinterpret_cast<const wchar_t *>(path.utf16())),
                              SE_FILE_OBJECT,
                              DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
                              nullptr, nullptr, acl, nullptr);
        LocalFree(acl);
    }
    CloseHandle(token);
}

void lockAppData(const QString &dirPath)
{
    QDir().mkpath(dirPath);
    lockPathToCurrentUser(dirPath, true);
    QDirIterator it(dirPath, QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        lockPathToCurrentUser(it.filePath(), it.fileInfo().isDir());
    }
}

} // namespace
#endif

Database::Database(QObject *parent)
    : QObject(parent)
    , connectionName_(QStringLiteral("raisehand_main"))
{
}

QString Database::databasePath()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
#ifdef Q_OS_WIN
    lockAppData(dir);
#endif
    return dir + QStringLiteral("/messenger.db");
}

bool Database::open()
{
    if (QSqlDatabase::contains(connectionName_)) {
        {
            QSqlDatabase old = QSqlDatabase::database(connectionName_);
            if (old.isOpen())
                old.close();
        }
        QSqlDatabase::removeDatabase(connectionName_);
    }
    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), connectionName_);
    db.setDatabaseName(databasePath());
    if (!db.open()) {
        qWarning("DB open: %s", qPrintable(db.lastError().text()));
        return false;
    }
    QSqlQuery pragma(db);
    pragma.exec(QStringLiteral("PRAGMA foreign_keys = ON"));
    return migrate() && seedDemoData();
}

void Database::close()
{
    {
        QSqlDatabase db = QSqlDatabase::database(connectionName_);
        if (db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(connectionName_);
}

QSqlDatabase Database::connection() const
{
    return QSqlDatabase::database(connectionName_);
}

bool Database::migrate()
{
    QSqlQuery q(connection());
    const QStringList parts = {
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "public_id TEXT NOT NULL UNIQUE,"
            "role TEXT NOT NULL,"
            "first_name TEXT NOT NULL,"
            "last_name TEXT NOT NULL,"
            "nickname TEXT,"
            "password_hash TEXT NOT NULL,"
            "password_salt TEXT NOT NULL,"
            "contact_type TEXT,"
            "contact_value TEXT,"
            "contact_verified INTEGER NOT NULL DEFAULT 0,"
            "city TEXT DEFAULT '',"
            "class_name TEXT DEFAULT '',"
            "school_name TEXT DEFAULT '',"
            "status_text TEXT DEFAULT '',"
            "avatar_path TEXT,"
            "terms_accepted INTEGER NOT NULL DEFAULT 0,"
            "inactive_delete_months INTEGER NOT NULL DEFAULT 12,"
            "last_active_at TEXT,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS contacts ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "owner_id INTEGER NOT NULL,"
            "contact_id INTEGER NOT NULL,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "UNIQUE (owner_id, contact_id))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS chats ("
            "owner_id INTEGER NOT NULL,"
            "peer_id INTEGER NOT NULL,"
            "pinned INTEGER NOT NULL DEFAULT 0,"
            "PRIMARY KEY (owner_id, peer_id))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS messages ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "sender_id INTEGER NOT NULL,"
            "receiver_id INTEGER NOT NULL,"
            "body TEXT NOT NULL DEFAULT '',"
            "attachment_path TEXT,"
            "attachment_type TEXT,"
            "reply_to_id INTEGER,"
            "is_deleted INTEGER NOT NULL DEFAULT 0,"
            "is_read INTEGER NOT NULL DEFAULT 0,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS groups_ ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "title TEXT NOT NULL,"
            "seed INTEGER NOT NULL DEFAULT 0,"
            "owner_id INTEGER,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS group_members ("
            "group_id INTEGER NOT NULL,"
            "user_id INTEGER NOT NULL,"
            "PRIMARY KEY (group_id, user_id))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS group_messages ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "group_id INTEGER NOT NULL,"
            "sender_id INTEGER NOT NULL,"
            "body TEXT NOT NULL DEFAULT '',"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')),"
            "is_read INTEGER NOT NULL DEFAULT 0,"
            "attachment_path TEXT,"
            "attachment_type TEXT)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS typing ("
            "user_id INTEGER NOT NULL,"
            "peer_key TEXT NOT NULL,"
            "updated_at TEXT NOT NULL,"
            "PRIMARY KEY (user_id, peer_key))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS search_history ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "owner_id INTEGER NOT NULL,"
            "target_user_id INTEGER NOT NULL,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS classes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "invite_code TEXT NOT NULL UNIQUE,"
            "class_name TEXT NOT NULL,"
            "school_name TEXT NOT NULL DEFAULT '',"
            "teacher_id INTEGER)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS registration_codes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "channel TEXT NOT NULL,"
            "target TEXT NOT NULL,"
            "code TEXT NOT NULL,"
            "expires_at TEXT NOT NULL,"
            "used INTEGER NOT NULL DEFAULT 0,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE INDEX IF NOT EXISTS ix_reg_codes_target ON registration_codes (channel, target)"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS teacher_proofs ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "app_id TEXT,"
            "user_id INTEGER,"
            "platform TEXT DEFAULT '',"
            "proof_type TEXT NOT NULL,"
            "proof_value TEXT,"
            "city TEXT DEFAULT '',"
            "school_name TEXT DEFAULT '',"
            "display_name TEXT DEFAULT '',"
            "status TEXT NOT NULL DEFAULT 'pending',"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS group_questions ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "group_id INTEGER NOT NULL,"
            "author_id INTEGER,"
            "body TEXT NOT NULL,"
            "likes INTEGER NOT NULL DEFAULT 1,"
            "answer_text TEXT DEFAULT '',"
            "answer_by TEXT DEFAULT '',"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS question_likes ("
            "question_id INTEGER NOT NULL,"
            "user_id INTEGER NOT NULL,"
            "PRIMARY KEY (question_id, user_id))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS message_likes ("
            "scope TEXT NOT NULL,"
            "message_id INTEGER NOT NULL,"
            "user_id INTEGER NOT NULL,"
            "PRIMARY KEY (scope, message_id, user_id))"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS auth_sessions ("
            "token TEXT PRIMARY KEY,"
            "user_id INTEGER NOT NULL,"
            "created_at TEXT NOT NULL DEFAULT (datetime('now')))"),
    };
    for (const QString &sql : parts) {
        if (!q.exec(sql)) {
            qWarning("migrate: %s", qPrintable(q.lastError().text()));
            return false;
        }
    }

    // Старые БД: CREATE IF NOT EXISTS не добавляет колонки — догоняем ALTER
    const QStringList userAlters = {
        QStringLiteral("ALTER TABLE users ADD COLUMN contact_type TEXT"),
        QStringLiteral("ALTER TABLE users ADD COLUMN contact_value TEXT"),
        QStringLiteral("ALTER TABLE users ADD COLUMN contact_verified INTEGER NOT NULL DEFAULT 0"),
        QStringLiteral("ALTER TABLE users ADD COLUMN city TEXT DEFAULT ''"),
        QStringLiteral("ALTER TABLE users ADD COLUMN class_name TEXT DEFAULT ''"),
        QStringLiteral("ALTER TABLE users ADD COLUMN school_name TEXT DEFAULT ''"),
        QStringLiteral("ALTER TABLE users ADD COLUMN status_text TEXT DEFAULT ''"),
        QStringLiteral("ALTER TABLE users ADD COLUMN avatar_path TEXT"),
        QStringLiteral("ALTER TABLE users ADD COLUMN terms_accepted INTEGER NOT NULL DEFAULT 0"),
        QStringLiteral("ALTER TABLE users ADD COLUMN inactive_delete_months INTEGER NOT NULL DEFAULT 12"),
        QStringLiteral("ALTER TABLE users ADD COLUMN last_active_at TEXT"),
        QStringLiteral("ALTER TABLE users ADD COLUMN teacher_verified INTEGER NOT NULL DEFAULT 0"),
        QStringLiteral("ALTER TABLE messages ADD COLUMN edited_at TEXT"),
        QStringLiteral("ALTER TABLE messages ADD COLUMN reply_to_id INTEGER"),
        QStringLiteral("ALTER TABLE messages ADD COLUMN is_read INTEGER NOT NULL DEFAULT 0"),
        QStringLiteral("ALTER TABLE group_messages ADD COLUMN is_read INTEGER NOT NULL DEFAULT 0"),
        QStringLiteral("ALTER TABLE group_messages ADD COLUMN attachment_path TEXT"),
        QStringLiteral("ALTER TABLE group_messages ADD COLUMN attachment_type TEXT"),
        QStringLiteral("ALTER TABLE messages ADD COLUMN attachment_path TEXT"),
        QStringLiteral("ALTER TABLE messages ADD COLUMN attachment_type TEXT"),
        QStringLiteral("ALTER TABLE messages ADD COLUMN is_deleted INTEGER NOT NULL DEFAULT 0"),
        QStringLiteral("ALTER TABLE message_likes ADD COLUMN reaction TEXT"),
        QStringLiteral("ALTER TABLE groups_ ADD COLUMN about TEXT DEFAULT ''"),
        QStringLiteral("ALTER TABLE groups_ ADD COLUMN avatar_path TEXT"),
        QStringLiteral("ALTER TABLE contacts ADD COLUMN alias TEXT DEFAULT ''"),
    };
    for (const QString &sql : userAlters) {
        QSqlQuery alter(connection());
        if (!alter.exec(sql)) {
            // duplicate column name — уже есть, ок
            const QString err = alter.lastError().text();
            if (!err.contains(QStringLiteral("duplicate"), Qt::CaseInsensitive)
                && !err.contains(QStringLiteral("exists"), Qt::CaseInsensitive)) {
                qWarning("migrate alter: %s", qPrintable(err));
            }
        }
    }

    QSqlQuery seen(connection());
    seen.exec(QStringLiteral(
        "UPDATE users SET last_active_at = created_at "
        "WHERE last_active_at IS NULL OR trim(last_active_at) = ''"));

    QSqlQuery purge(connection());
    const QString demo =
        QStringLiteral("SELECT id FROM users WHERE public_id IN ('100001','100002','100003','100004')");
    purge.exec(QStringLiteral("DELETE FROM message_likes WHERE message_id IN ("
                              "SELECT id FROM messages WHERE sender_id IN (") + demo + QStringLiteral(") OR receiver_id IN (") + demo + QStringLiteral("))"));
    purge.exec(QStringLiteral("DELETE FROM messages WHERE sender_id IN (") + demo + QStringLiteral(") OR receiver_id IN (") + demo + QStringLiteral(")"));
    purge.exec(QStringLiteral("DELETE FROM chats WHERE owner_id IN (") + demo + QStringLiteral(") OR peer_id IN (") + demo + QStringLiteral(")"));
    purge.exec(QStringLiteral("DELETE FROM contacts WHERE owner_id IN (") + demo + QStringLiteral(") OR contact_id IN (") + demo + QStringLiteral(")"));
    purge.exec(QStringLiteral("DELETE FROM group_messages WHERE sender_id IN (") + demo + QStringLiteral(") OR group_id IN (SELECT id FROM groups_ WHERE owner_id IN (") + demo + QStringLiteral("))"));
    purge.exec(QStringLiteral("DELETE FROM question_likes WHERE user_id IN (") + demo + QStringLiteral(")"));
    purge.exec(QStringLiteral("DELETE FROM group_questions WHERE author_id IN (") + demo + QStringLiteral(") OR group_id IN (SELECT id FROM groups_ WHERE owner_id IN (") + demo + QStringLiteral("))"));
    purge.exec(QStringLiteral("DELETE FROM group_members WHERE user_id IN (") + demo + QStringLiteral(") OR group_id IN (SELECT id FROM groups_ WHERE owner_id IN (") + demo + QStringLiteral("))"));
    purge.exec(QStringLiteral("DELETE FROM groups_ WHERE owner_id IN (") + demo + QStringLiteral(")"));
    purge.exec(QStringLiteral("DELETE FROM users WHERE public_id IN ('100001','100002','100003','100004')"));
    return true;
}

bool Database::seedDemoData()
{
    return true;
}
