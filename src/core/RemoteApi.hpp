#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QObject>
#include <QString>

class QNetworkAccessManager;
class Session;

class RemoteApi : public QObject
{
public:
    explicit RemoteApi(QObject *parent = nullptr);

    static bool active(const Session *session);
    QString baseUrl() const { return base_; }

    bool get(const QString &path, const QString &token, QJsonObject &out, QString &error,
             int timeoutMs = 20000) const;
    bool post(const QString &path, const QJsonObject &body, const QString &token,
              QJsonObject &out, QString &error) const;
    bool getBytes(const QString &path, const QString &token, QByteArray &out, QString &error) const;

private:
    bool call(const QString &method, const QString &path, const QByteArray &body,
              const QString &token, QByteArray &raw, int &status, QString &error,
              int timeoutMs = 20000) const;

    mutable QNetworkAccessManager *nam_ = nullptr;
    mutable bool busy_ = false;
    QString base_ = QStringLiteral("http://79.182.59.238");
};
