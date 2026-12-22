#include "core/Session.hpp"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

Session::Session(QObject *parent)
    : QObject(parent)
{
}

QString Session::sessionPath() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/session.json");
}

void Session::setUser(int id, const QString &publicId, const QString &displayName,
                      const QString &nickname, const QString &role,
                      const QString &className, const QString &schoolName)
{
    userId_ = id;
    publicId_ = publicId;
    displayName_ = displayName;
    nickname_ = nickname;
    role_ = role;
    className_ = className;
    schoolName_ = schoolName;
    emit changed();
}

void Session::clear()
{
    userId_ = 0;
    token_.clear();
    publicId_.clear();
    displayName_.clear();
    nickname_.clear();
    role_.clear();
    className_.clear();
    schoolName_.clear();
    emit changed();
}

void Session::save() const
{
    if (userId_ <= 0) {
        clearSaved();
        return;
    }
    if (token_.isEmpty()) {
        clearSaved();
        return;
    }
    QJsonObject o;
    o.insert(QStringLiteral("token"), token_);
    QFile f(sessionPath());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return;
    f.write(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

bool Session::load()
{
    QFile f(sessionPath());
    if (!f.open(QIODevice::ReadOnly))
        return false;
    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject())
        return false;
    const QString token = doc.object().value(QStringLiteral("token")).toString();
    if (token.size() < 32)
        return false;
    token_ = token;
    return true;
}

void Session::clearSaved() const
{
    QFile::remove(sessionPath());
}
