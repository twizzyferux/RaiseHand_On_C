#include "core/RemoteApi.hpp"

#include "core/Session.hpp"

#include <QEventLoop>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>

RemoteApi::RemoteApi(QObject *parent)
    : QObject(parent)
    , nam_(new QNetworkAccessManager(this))
{
}

bool RemoteApi::active(const Session *session)
{
    return session && session->token().contains(QLatin1Char('.'));
}

bool RemoteApi::get(const QString &path, const QString &token, QJsonObject &out, QString &error,
                     int timeoutMs) const
{
    QByteArray raw;
    int status = 0;
    if (!call(QStringLiteral("GET"), path, QByteArray(), token, raw, status, error, timeoutMs))
        return false;
    out = QJsonDocument::fromJson(raw).object();
    if (status >= 400) {
        error = out.value(QStringLiteral("error")).toString();
        if (error.isEmpty())
            error = QStringLiteral("Сервер отклонил запрос");
        return false;
    }
    return true;
}

bool RemoteApi::post(const QString &path, const QJsonObject &body, const QString &token,
                     QJsonObject &out, QString &error) const
{
    QByteArray raw;
    int status = 0;
    if (!call(QStringLiteral("POST"), path, QJsonDocument(body).toJson(QJsonDocument::Compact),
              token, raw, status, error))
        return false;
    out = QJsonDocument::fromJson(raw).object();
    if (status >= 400) {
        error = out.value(QStringLiteral("error")).toString();
        if (error.isEmpty())
            error = QStringLiteral("Сервер отклонил запрос");
        return false;
    }
    return true;
}

bool RemoteApi::getBytes(const QString &path, const QString &token, QByteArray &out, QString &error) const
{
    int status = 0;
    if (!call(QStringLiteral("GET"), path, QByteArray(), token, out, status, error))
        return false;
    if (status >= 400) {
        error = QStringLiteral("Файл не скачался");
        return false;
    }
    return true;
}

bool RemoteApi::call(const QString &method, const QString &path, const QByteArray &body,
                     const QString &token, QByteArray &raw, int &status, QString &error,
                     int timeoutMs) const
{
    if (busy_) {
        error = QStringLiteral("Сервер занят");
        return false;
    }
    busy_ = true;
    struct Guard {
        bool &flag;
        ~Guard() { flag = false; }
    } guard{busy_};
    QNetworkRequest req{QUrl(base_ + path)};
    req.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    if (!token.isEmpty())
        req.setRawHeader("Authorization", QByteArray("Bearer ") + token.toUtf8());

    QNetworkReply *reply = method == QLatin1String("GET") ? nam_->get(req) : nam_->post(req, body);
    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    timer.start(timeoutMs > 0 ? timeoutMs : 20000);
    loop.exec();
    if (!timer.isActive()) {
        reply->abort();
        reply->deleteLater();
        error = QStringLiteral("Сервер не отвечает");
        return false;
    }
    timer.stop();
    status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    raw = reply->readAll();
    const bool netFail = reply->error() != QNetworkReply::NoError && status == 0;
    reply->deleteLater();
    if (netFail) {
        error = QStringLiteral("Нет связи с сервером");
        return false;
    }
    return true;
}
