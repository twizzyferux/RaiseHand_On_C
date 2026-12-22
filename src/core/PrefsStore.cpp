#include "core/PrefsStore.hpp"

#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QNetworkInformation>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMetaType>
#include <QStandardPaths>
#include <QVariantList>

namespace {
QVariantMap defaults()
{
    return {
        {QStringLiteral("notif"), true},
        {QStringLiteral("notif_dm"), true},
        {QStringLiteral("notif_groups"), true},
        {QStringLiteral("notif_preview"), true},
        {QStringLiteral("notif_questions"), true},
        {QStringLiteral("notif_mentions_only"), false},
        {QStringLiteral("quiet_hours"), false},
        {QStringLiteral("quiet_start"), QStringLiteral("22:00")},
        {QStringLiteral("quiet_end"), QStringLiteral("08:00")},
        {QStringLiteral("sound"), true},
        {QStringLiteral("sound_in"), true},
        {QStringLiteral("sound_out"), true},
        {QStringLiteral("volume"), QStringLiteral("loud")},
        {QStringLiteral("notif_sound"), QStringLiteral("soft")},
        {QStringLiteral("wifi"), true},
        {QStringLiteral("mobile"), false},
        {QStringLiteral("cache"), true},
        {QStringLiteral("gallery"), true},
        {QStringLiteral("swipe"), true},
        {QStringLiteral("double_tap"), true},
        {QStringLiteral("clear_on_logout"), false},
        {QStringLiteral("link_preview"), true},
        {QStringLiteral("dark"), false},
        {QStringLiteral("reduce_motion"), false},
        {QStringLiteral("show_msg_time"), true},
        {QStringLiteral("accent"), QStringLiteral("#6A5AC8")},
        {QStringLiteral("bubble"), QStringLiteral("#6A5AC8")},
        {QStringLiteral("bubble_corners"), QStringLiteral("rounded")},
        {QStringLiteral("fps"), QStringLiteral("120")},
        {QStringLiteral("app_icon"), QStringLiteral("violet")},
        {QStringLiteral("icon_style"), QStringLiteral("")},
        {QStringLiteral("text_scale"), 1.0},
        {QStringLiteral("chat_dim"), 0},
        {QStringLiteral("hide_contact"), false},
        {QStringLiteral("hide_last_seen"), false},
        {QStringLiteral("hide_avatar"), false},
        {QStringLiteral("hide_groups"), false},
        {QStringLiteral("hide_search"), false},
        {QStringLiteral("who_can_write"), QStringLiteral("all")},
        {QStringLiteral("read_receipts"), true},
        {QStringLiteral("typing"), true},
        {QStringLiteral("inactivity"), QStringLiteral("1y")},
        {QStringLiteral("language"), QStringLiteral("ru")},
        {QStringLiteral("remember"), true},
    };
}
} // namespace

PrefsStore::PrefsStore(QObject *parent)
    : QObject(parent)
    , map_(defaults())
{
}

QString PrefsStore::path() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/prefs.json");
}

QVariant PrefsStore::defValue(const QString &key) const
{
    return defaults().value(key);
}

void PrefsStore::put(const QString &key, const QVariant &v)
{
    if (map_.value(key) == v)
        return;
    map_.insert(key, v);
    save();
    emit changed();
}

bool PrefsStore::getBool(const QString &key) const
{
    return map_.value(key, defValue(key)).toBool();
}

void PrefsStore::setBoolKey(const QString &key, bool v)
{
    put(key, v);
}

void PrefsStore::toggleKey(const QString &key)
{
    setBoolKey(key, !getBool(key));
}

QString PrefsStore::getString(const QString &key) const
{
    return map_.value(key, defValue(key)).toString();
}

void PrefsStore::setString(const QString &key, const QString &v)
{
    put(key, v);
}

double PrefsStore::getNumber(const QString &key) const
{
    return map_.value(key, defValue(key)).toDouble();
}

void PrefsStore::setNumber(const QString &key, double v)
{
    put(key, v);
}

bool PrefsStore::rememberLogin() const { return getBool(QStringLiteral("remember")); }
void PrefsStore::setRememberLogin(bool v) { setBoolKey(QStringLiteral("remember"), v); }
QString PrefsStore::language() const { return getString(QStringLiteral("language")); }
void PrefsStore::setLanguage(const QString &v) { setString(QStringLiteral("language"), v); }
QString PrefsStore::accentColor() const { return getString(QStringLiteral("accent")); }
void PrefsStore::setAccentColor(const QString &v) { setString(QStringLiteral("accent"), v); }
QString PrefsStore::bubbleColor() const { return getString(QStringLiteral("bubble")); }
void PrefsStore::setBubbleColor(const QString &v) { setString(QStringLiteral("bubble"), v); }
QString PrefsStore::whoCanWrite() const { return getString(QStringLiteral("who_can_write")); }
void PrefsStore::setWhoCanWrite(const QString &v) { setString(QStringLiteral("who_can_write"), v); }
QString PrefsStore::inactivityPeriod() const { return getString(QStringLiteral("inactivity")); }
void PrefsStore::setInactivityPeriod(const QString &v) { setString(QStringLiteral("inactivity"), v); }
QString PrefsStore::volumeLevel() const { return getString(QStringLiteral("volume")); }
void PrefsStore::setVolumeLevel(const QString &v) { setString(QStringLiteral("volume"), v); }
QString PrefsStore::notifSound() const { return getString(QStringLiteral("notif_sound")); }
void PrefsStore::setNotifSound(const QString &v) { setString(QStringLiteral("notif_sound"), v); }
QString PrefsStore::bubbleCorners() const { return getString(QStringLiteral("bubble_corners")); }
void PrefsStore::setBubbleCorners(const QString &v) { setString(QStringLiteral("bubble_corners"), v); }
int PrefsStore::fps() const { return getString(QStringLiteral("fps")).toInt(); }
void PrefsStore::setFps(int v)
{
    setString(QStringLiteral("fps"), QString::number(v >= 120 ? 120 : 60));
}
QString PrefsStore::appIconKey() const { return getString(QStringLiteral("app_icon")); }
void PrefsStore::setAppIconKey(const QString &v)
{
    static const QStringList keys = {
        QStringLiteral("violet"), QStringLiteral("pink"), QStringLiteral("blue"),
        QStringLiteral("coral"), QStringLiteral("green"), QStringLiteral("orange"),
        QStringLiteral("mono-black"), QStringLiteral("mono-white"),
        QStringLiteral("start-soft"), QStringLiteral("color")
    };
    QString key = v.trimmed().toLower();
    QString color = key;
    if (color.endsWith(QLatin1String("-dark")))
        color.chop(5);
    else if (color.endsWith(QLatin1String("-light")))
        color.chop(6);
    if (!keys.contains(color))
        color = QStringLiteral("violet");
    if (!key.endsWith(QLatin1String("-dark")) && !key.endsWith(QLatin1String("-light")))
        key = color + QStringLiteral("-light");
    else
        key = color + key.mid(color.size());
    setString(QStringLiteral("app_icon"), key);
}
double PrefsStore::textScale() const { return getNumber(QStringLiteral("text_scale")); }
void PrefsStore::setTextScale(double v) { setNumber(QStringLiteral("text_scale"), v); }
int PrefsStore::chatDim() const { return int(getNumber(QStringLiteral("chat_dim"))); }
void PrefsStore::setChatDim(int v) { setNumber(QStringLiteral("chat_dim"), v); }

void PrefsStore::load()
{
    map_ = defaults();
    QFile f(path());
    if (!f.open(QIODevice::ReadOnly)) {
        emit changed();
        return;
    }
    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject()) {
        emit changed();
        return;
    }
    const QJsonObject o = doc.object();
    // migrate old keys
    auto take = [&](const QString &oldKey, const QString &newKey) {
        if (o.contains(oldKey) && !o.contains(newKey))
            map_.insert(newKey, o.value(oldKey).toVariant());
    };
    take(QStringLiteral("wifi_dl"), QStringLiteral("wifi"));
    take(QStringLiteral("mobile_dl"), QStringLiteral("mobile"));
    take(QStringLiteral("cache_images"), QStringLiteral("cache"));
    take(QStringLiteral("save_gallery"), QStringLiteral("gallery"));
    take(QStringLiteral("swipe_reply"), QStringLiteral("swipe"));

    for (auto it = o.begin(); it != o.end(); ++it)
        map_.insert(it.key(), it.value().toVariant());
    emit changed();
}

void PrefsStore::save()
{
    QJsonObject o;
    for (auto it = map_.begin(); it != map_.end(); ++it)
        o.insert(it.key(), QJsonValue::fromVariant(it.value()));
    QFile f(path());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return;
    f.write(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

void PrefsStore::clearSearchHistory()
{
}

QVariantMap PrefsStore::blacklistStore() const
{
    return map_.value(QStringLiteral("blacklist_by_owner")).toMap();
}

void PrefsStore::saveBlacklistStore(const QVariantMap &data)
{
    put(QStringLiteral("blacklist_by_owner"), data);
}

QVariantMap PrefsStore::privacyStore() const
{
    return map_.value(QStringLiteral("privacy_by_user")).toMap();
}

void PrefsStore::savePrivacyStore(const QVariantMap &data)
{
    put(QStringLiteral("privacy_by_user"), data);
}

bool PrefsStore::isBlocked(const QString &ownerPublicId, const QString &targetPublicId) const
{
    const QString oid = ownerPublicId.trimmed();
    const QString tid = targetPublicId.trimmed();
    if (oid.isEmpty() || tid.isEmpty() || oid == tid)
        return false;
    const QVariantMap bucket = blacklistStore().value(oid).toMap();
    return bucket.contains(tid);
}

bool PrefsStore::blockUser(const QString &ownerPublicId, const QString &targetPublicId,
                           const QString &name)
{
    const QString oid = ownerPublicId.trimmed();
    const QString tid = targetPublicId.trimmed();
    if (oid.isEmpty() || tid.isEmpty() || oid == tid)
        return false;
    QVariantMap data = blacklistStore();
    QVariantMap bucket = data.value(oid).toMap();
    QVariantMap prev = bucket.value(tid).toMap();
    QVariantMap entry;
    entry.insert(QStringLiteral("name"),
                 name.trimmed().isEmpty()
                     ? prev.value(QStringLiteral("name"), tid).toString()
                     : name.trimmed());
    entry.insert(QStringLiteral("blocked_at"),
                 QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    bucket.insert(tid, entry);
    data.insert(oid, bucket);
    saveBlacklistStore(data);
    return true;
}

bool PrefsStore::unblockUser(const QString &ownerPublicId, const QString &targetPublicId)
{
    const QString oid = ownerPublicId.trimmed();
    const QString tid = targetPublicId.trimmed();
    if (oid.isEmpty() || tid.isEmpty())
        return false;
    QVariantMap data = blacklistStore();
    QVariantMap bucket = data.value(oid).toMap();
    if (!bucket.contains(tid))
        return false;
    bucket.remove(tid);
    if (bucket.isEmpty())
        data.remove(oid);
    else
        data.insert(oid, bucket);
    saveBlacklistStore(data);
    return true;
}

QVariantList PrefsStore::listBlocked(const QString &ownerPublicId) const
{
    QVariantList out;
    const QVariantMap bucket = blacklistStore().value(ownerPublicId.trimmed()).toMap();
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        const QVariantMap meta = it.value().toMap();
        QVariantMap row;
        row.insert(QStringLiteral("publicId"), it.key());
        row.insert(QStringLiteral("name"), meta.value(QStringLiteral("name"), it.key()).toString());
        row.insert(QStringLiteral("blockedAt"), meta.value(QStringLiteral("blocked_at")).toString());
        out.push_back(row);
    }
    return out;
}

bool PrefsStore::isMuted(const QString &ownerPublicId, int peerId) const
{
    if (peerId <= 0)
        return false;
    const QVariantMap store = map_.value(QStringLiteral("muted_by_owner")).toMap();
    const QVariantMap bucket = store.value(ownerPublicId.trimmed()).toMap();
    return bucket.value(QString::number(peerId)).toBool();
}

void PrefsStore::setMuted(const QString &ownerPublicId, int peerId, bool muted)
{
    const QString oid = ownerPublicId.trimmed();
    if (oid.isEmpty() || peerId <= 0)
        return;
    QVariantMap store = map_.value(QStringLiteral("muted_by_owner")).toMap();
    QVariantMap bucket = store.value(oid).toMap();
    const QString key = QString::number(peerId);
    if (muted)
        bucket.insert(key, true);
    else
        bucket.remove(key);
    if (bucket.isEmpty())
        store.remove(oid);
    else
        store.insert(oid, bucket);
    put(QStringLiteral("muted_by_owner"), store);
}

void PrefsStore::reportUser(const QString &ownerPublicId, const QString &targetPublicId,
                            const QString &name, const QString &reason)
{
    const QString oid = ownerPublicId.trimmed();
    const QString tid = targetPublicId.trimmed();
    if (oid.isEmpty() || tid.isEmpty())
        return;
    QVariantList reports = map_.value(QStringLiteral("reports")).toList();
    QVariantMap row;
    row.insert(QStringLiteral("owner"), oid);
    row.insert(QStringLiteral("target"), tid);
    row.insert(QStringLiteral("name"), name);
    row.insert(QStringLiteral("reason"), reason);
    row.insert(QStringLiteral("at"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    reports.prepend(row);
    while (reports.size() > 100)
        reports.removeLast();
    put(QStringLiteral("reports"), reports);
    blockUser(oid, tid, name);
}

QVariantMap PrefsStore::privacyFor(const QString &publicId) const
{
    QVariantMap out{
        {QStringLiteral("hide_contact"), false},
        {QStringLiteral("hide_groups"), false},
        {QStringLiteral("hide_last_seen"), false},
        {QStringLiteral("hide_avatar"), false},
        {QStringLiteral("hide_search"), false},
        {QStringLiteral("who_can_write"), QStringLiteral("all")},
        {QStringLiteral("read_receipts"), true},
        {QStringLiteral("typing"), true},
    };
    const QString pid = publicId.trimmed();
    if (pid.isEmpty())
        return out;
    const QVariantMap blob = privacyStore().value(pid).toMap();
    for (auto it = blob.begin(); it != blob.end(); ++it)
        out.insert(it.key(), it.value());
    // merge current global prefs when viewing self (legacy keys)
    return out;
}

void PrefsStore::setPrivacyFor(const QString &publicId, const QString &key, const QVariant &value)
{
    const QString pid = publicId.trimmed();
    if (pid.isEmpty() || key.isEmpty())
        return;
    QVariantMap data = privacyStore();
    QVariantMap blob = privacyFor(pid);
    blob.insert(key, value);
    data.insert(pid, blob);
    map_.insert(QStringLiteral("privacy_by_user"), data);
    // mirror to top-level prefs used by settings toggles
    map_.insert(key, value);
    save();
    emit changed();
}

namespace {
int parseHhmm(const QString &text)
{
    const QStringList parts = text.trimmed().split(QLatin1Char(':'));
    if (parts.size() < 2)
        return -1;
    bool okH = false;
    bool okM = false;
    const int h = parts.at(0).toInt(&okH);
    const int m = parts.at(1).left(2).toInt(&okM);
    if (!okH || !okM || h < 0 || h > 23 || m < 0 || m > 59)
        return -1;
    return h * 60 + m;
}
} // namespace

namespace {
QString mediaRoot()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

qint64 dirBytes(const QString &path)
{
    qint64 total = 0;
    QDirIterator it(path, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        total += it.fileInfo().size();
    }
    return total;
}

int removeFiles(const QString &path)
{
    int n = 0;
    QDirIterator it(path, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        if (QFile::remove(it.filePath()))
            ++n;
    }
    return n;
}
} // namespace

qint64 PrefsStore::mediaCacheBytes() const
{
    return dirBytes(mediaRoot() + QStringLiteral("/cache"));
}

int PrefsStore::clearMediaCache()
{
    return removeFiles(mediaRoot() + QStringLiteral("/cache"));
}

bool PrefsStore::mediaAutodownloadAllowed() const
{
    if (!QNetworkInformation::loadDefaultBackend() || !QNetworkInformation::instance())
        return getBool(QStringLiteral("wifi"));
    const auto medium = QNetworkInformation::instance()->transportMedium();
    if (medium == QNetworkInformation::TransportMedium::Cellular)
        return getBool(QStringLiteral("mobile"));
    return getBool(QStringLiteral("wifi"));
}

bool PrefsStore::inQuietHours() const
{
    if (!getBool(QStringLiteral("quiet_hours")))
        return false;
    const int start = parseHhmm(getString(QStringLiteral("quiet_start")));
    const int end = parseHhmm(getString(QStringLiteral("quiet_end")));
    if (start < 0 || end < 0 || start == end)
        return false;
    const QTime now = QTime::currentTime();
    const int cur = now.hour() * 60 + now.minute();
    if (start < end)
        return cur >= start && cur < end;
    return cur >= start || cur < end;
}

float PrefsStore::soundGain() const
{
    const QString level = volumeLevel();
    if (level == QLatin1String("quiet"))
        return 0.35f;
    if (level == QLatin1String("loud"))
        return 1.f;
    return 0.7f;
}

bool PrefsStore::outgoingSoundAllowed() const
{
    return getBool(QStringLiteral("sound")) && getBool(QStringLiteral("sound_out"));
}

bool PrefsStore::incomingSoundAllowed() const
{
    if (!getBool(QStringLiteral("sound")) || !getBool(QStringLiteral("sound_in")))
        return false;
    if (notifSound() == QLatin1String("none"))
        return false;
    if (!getBool(QStringLiteral("notif")))
        return false;
    if (inQuietHours())
        return false;
    return true;
}

bool PrefsStore::visibleInSearch(const QString &publicId) const
{
    const QVariantMap p = privacyFor(publicId);
    if (p.value(QStringLiteral("hide_search")).toBool())
        return false;
    // если per-user ещё пуст — глобальный тоггл текущего аккаунта для своего pid
    return true;
}
