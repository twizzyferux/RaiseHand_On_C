#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>

class PrefsStore : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool rememberLogin READ rememberLogin WRITE setRememberLogin NOTIFY changed)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY changed)
    Q_PROPERTY(QString accentColor READ accentColor WRITE setAccentColor NOTIFY changed)
    Q_PROPERTY(QString bubbleColor READ bubbleColor WRITE setBubbleColor NOTIFY changed)
    Q_PROPERTY(QString whoCanWrite READ whoCanWrite WRITE setWhoCanWrite NOTIFY changed)
    Q_PROPERTY(QString inactivityPeriod READ inactivityPeriod WRITE setInactivityPeriod NOTIFY changed)
    Q_PROPERTY(QString volumeLevel READ volumeLevel WRITE setVolumeLevel NOTIFY changed)
    Q_PROPERTY(QString notifSound READ notifSound WRITE setNotifSound NOTIFY changed)
    Q_PROPERTY(QString bubbleCorners READ bubbleCorners WRITE setBubbleCorners NOTIFY changed)
    Q_PROPERTY(int fps READ fps WRITE setFps NOTIFY changed)
    Q_PROPERTY(QString appIconKey READ appIconKey WRITE setAppIconKey NOTIFY changed)
    Q_PROPERTY(double textScale READ textScale WRITE setTextScale NOTIFY changed)
    Q_PROPERTY(int chatDim READ chatDim WRITE setChatDim NOTIFY changed)

public:
    explicit PrefsStore(QObject *parent = nullptr);

    bool rememberLogin() const;
    void setRememberLogin(bool v);
    QString language() const;
    void setLanguage(const QString &v);
    QString accentColor() const;
    void setAccentColor(const QString &v);
    QString bubbleColor() const;
    void setBubbleColor(const QString &v);
    QString whoCanWrite() const;
    void setWhoCanWrite(const QString &v);
    QString inactivityPeriod() const;
    void setInactivityPeriod(const QString &v);
    QString volumeLevel() const;
    void setVolumeLevel(const QString &v);
    QString notifSound() const;
    void setNotifSound(const QString &v);
    QString bubbleCorners() const;
    void setBubbleCorners(const QString &v);
    int fps() const;
    void setFps(int v);
    QString appIconKey() const;
    void setAppIconKey(const QString &v);
    double textScale() const;
    void setTextScale(double v);
    int chatDim() const;
    void setChatDim(int v);

    // legacy aliases used by older QML
    bool wifiAutodownload() const { return getBool(QStringLiteral("wifi")); }
    bool mobileAutodownload() const { return getBool(QStringLiteral("mobile")); }
    bool cacheImages() const { return getBool(QStringLiteral("cache")); }
    bool saveToGallery() const { return getBool(QStringLiteral("gallery")); }
    bool swipeReply() const { return getBool(QStringLiteral("swipe")); }
    bool notifEnabled() const { return getBool(QStringLiteral("notif")); }
    bool soundEnabled() const { return getBool(QStringLiteral("sound")); }

    Q_INVOKABLE bool getBool(const QString &key) const;
    Q_INVOKABLE void setBoolKey(const QString &key, bool v);
    Q_INVOKABLE void toggleKey(const QString &key);
    Q_INVOKABLE QString getString(const QString &key) const;
    Q_INVOKABLE void setString(const QString &key, const QString &v);
    Q_INVOKABLE double getNumber(const QString &key) const;
    Q_INVOKABLE void setNumber(const QString &key, double v);

    Q_INVOKABLE void load();
    Q_INVOKABLE void save();
    Q_INVOKABLE void clearSearchHistory();

    // blacklist (owner = current session public_id passed from QML)
    Q_INVOKABLE bool isBlocked(const QString &ownerPublicId, const QString &targetPublicId) const;
    Q_INVOKABLE bool blockUser(const QString &ownerPublicId, const QString &targetPublicId,
                               const QString &name = QString());
    Q_INVOKABLE bool unblockUser(const QString &ownerPublicId, const QString &targetPublicId);
    Q_INVOKABLE QVariantList listBlocked(const QString &ownerPublicId) const;

    Q_INVOKABLE bool isMuted(const QString &ownerPublicId, int peerId) const;
    Q_INVOKABLE void setMuted(const QString &ownerPublicId, int peerId, bool muted);
    Q_INVOKABLE void reportUser(const QString &ownerPublicId, const QString &targetPublicId,
                                const QString &name, const QString &reason);

    // privacy_by_user
    Q_INVOKABLE QVariantMap privacyFor(const QString &publicId) const;
    Q_INVOKABLE void setPrivacyFor(const QString &publicId, const QString &key, const QVariant &value);
    Q_INVOKABLE bool visibleInSearch(const QString &publicId) const;

    Q_INVOKABLE qint64 mediaCacheBytes() const;
    Q_INVOKABLE int clearMediaCache();
    Q_INVOKABLE bool mediaAutodownloadAllowed() const;
    Q_INVOKABLE bool inQuietHours() const;
    Q_INVOKABLE float soundGain() const;
    Q_INVOKABLE bool outgoingSoundAllowed() const;
    Q_INVOKABLE bool incomingSoundAllowed() const;

signals:
    void changed();

private:
    QString path() const;
    QVariant defValue(const QString &key) const;
    void put(const QString &key, const QVariant &v);
    QVariantMap blacklistStore() const;
    void saveBlacklistStore(const QVariantMap &data);
    QVariantMap privacyStore() const;
    void savePrivacyStore(const QVariantMap &data);

    QVariantMap map_;
};
