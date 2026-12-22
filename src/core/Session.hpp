#pragma once

#include <QObject>
#include <QString>

class Session : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool loggedIn READ loggedIn NOTIFY changed)
    Q_PROPERTY(int userId READ userId NOTIFY changed)
    Q_PROPERTY(QString publicId READ publicId NOTIFY changed)
    Q_PROPERTY(QString displayName READ displayName NOTIFY changed)
    Q_PROPERTY(QString nickname READ nickname NOTIFY changed)
    Q_PROPERTY(QString role READ role NOTIFY changed)
    Q_PROPERTY(QString className READ className NOTIFY changed)
    Q_PROPERTY(QString schoolName READ schoolName NOTIFY changed)

public:
    explicit Session(QObject *parent = nullptr);

    bool loggedIn() const { return userId_ > 0; }
    int userId() const { return userId_; }
    QString publicId() const { return publicId_; }
    QString displayName() const { return displayName_; }
    QString nickname() const { return nickname_; }
    QString role() const { return role_; }
    QString className() const { return className_; }
    QString schoolName() const { return schoolName_; }

    void setUser(int id, const QString &publicId, const QString &displayName,
                 const QString &nickname, const QString &role = QStringLiteral("student"),
                 const QString &className = QString(), const QString &schoolName = QString());
    QString token() const { return token_; }
    void setToken(const QString &token) { token_ = token; }
    Q_INVOKABLE void clear();
    Q_INVOKABLE void save() const;
    Q_INVOKABLE bool load();
    Q_INVOKABLE void clearSaved() const;

signals:
    void changed();

private:
    QString sessionPath() const;

    int userId_ = 0;
    QString token_;
    QString publicId_;
    QString displayName_;
    QString nickname_;
    QString role_;
    QString className_;
    QString schoolName_;
};
