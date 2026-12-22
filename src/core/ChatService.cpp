#include "core/AvatarGate.hpp"
#include "core/ChatService.hpp"
#include "core/RemoteApi.hpp"

#include <QJsonArray>
#include <QJsonObject>
#include "core/PrefsStore.hpp"
#include "core/Session.hpp"
#include "db/Database.hpp"
#include "models/ChatListModel.hpp"
#include "models/GroupListModel.hpp"
#include "models/MessageListModel.hpp"

#include <QAudioDevice>
#include <QAudioFormat>
#include <QAudioSink>
#include <QAudioSource>
#include <QBuffer>
#include <QtEndian>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QMediaDevices>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoFrame>
#include <QVideoSink>
#include <QFile>
#include <QHash>
#include <QSet>
#include <QFileInfo>
#include <QMetaType>
#include <QSet>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QTimer>
#include <QtMath>
#include <QUrl>
#include <QUuid>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

ChatService::ChatService(Database *db, Session *session, PrefsStore *prefs, ChatListModel *chats,
                         MessageListModel *messages, GroupListModel *groups,
                         QObject *parent)
    : QObject(parent)
    , db_(db)
    , session_(session)
    , prefs_(prefs)
    , chats_(chats)
    , messages_(messages)
    , groups_(groups)
{
    voiceTimer_ = new QTimer(this);
    voiceTimer_->setInterval(80);
    connect(voiceTimer_, &QTimer::timeout, this, [this]() {
        if (!recording_)
            return;
        voiceMs_ = int(QDateTime::currentMSecsSinceEpoch() - voiceStartedMs_);
        emit voiceTick();
    });
}

void ChatService::setError(const QString &error)
{
    if (lastError_ == error)
        return;
    lastError_ = error;
    emit lastErrorChanged();
}

void ChatService::clearError()
{
    setError(QString());
}

void ChatService::setNotice(const QString &notice)
{
    if (lastNotice_ == notice)
        return;
    lastNotice_ = notice;
    emit lastNoticeChanged();
}

void ChatService::noteIncoming(const QVector<ChatRow> &rows)
{
    const bool focused = QGuiApplication::applicationState() == Qt::ApplicationActive;
    for (const ChatRow &row : rows) {
        if (row.peerId <= 0 || row.lastId <= 0)
            continue;
        const int previous = seenLast_.value(row.peerId, 0);
        if (alertsPrimed_ && row.lastId > previous && !row.lastMine) {
            const bool openHere = focused && !activeIsGroup_ && activePeerId_ == row.peerId;
            if (!openHere && !row.lastMessage.trimmed().isEmpty())
                emit incomingMessage(row.title, row.lastMessage);
        }
        seenLast_.insert(row.peerId, qMax(previous, row.lastId));
    }
    alertsPrimed_ = true;
}

void ChatService::refreshChats()
{
    QVector<ChatRow> rows;
    if (!session_->loggedIn()) {
        chats_->setRows(rows);
        return;
    }
    const int me = session_->userId();
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        ChatRow saved;
        saved.peerId = -1;
        saved.title = QStringLiteral("Избранное");
        saved.lastMessage = QStringLiteral("Сохранённые сообщения");
        saved.pinned = true;
        saved.favorites = true;
        saved.seed = 11;
        if (remote_->get(QStringLiteral("/api/chats"), session_->token(), reply, netError)) {
            const QJsonArray list = reply.value(QStringLiteral("chats")).toArray();
            for (const QJsonValue &item : list) {
                const QJsonObject chat = item.toObject();
                if (chat.value(QStringLiteral("kind")).toString() != QLatin1String("direct"))
                    continue;
                const int peerId = chat.value(QStringLiteral("id")).toInt();
                if (peerId == me) {
                    const QString last = chat.value(QStringLiteral("last_body")).toString();
                    if (!last.isEmpty())
                        saved.lastMessage = last;
                    continue;
                }
                ChatRow row;
                row.peerId = peerId;
                row.publicId = chat.value(QStringLiteral("public_id")).toString();
                row.title = chat.value(QStringLiteral("title")).toString();
                row.lastMessage = chat.value(QStringLiteral("last_body")).toString();
                row.lastId = chat.value(QStringLiteral("last_id")).toInt();
                row.lastMine = chat.value(QStringLiteral("last_mine")).toInt() != 0;
                row.seed = row.peerId;
                rows.push_back(row);
            }
            setError(QString());
        } else {
            setError(netError);
        }
        rows.prepend(saved);
        noteIncoming(rows);
        if (!activeIsGroup_ && !activeIsFavorites_) {
            for (const ChatRow &row : rows) {
                if (row.peerId != activePeerId_)
                    continue;
                if (activePeerName_ != row.title || activePeerPublicId_ != row.publicId) {
                    activePeerName_ = row.title;
                    activePeerPublicId_ = row.publicId;
                    emit activePeerChanged();
                }
                break;
            }
        }
        chats_->setRows(rows);
        return;
    }

    // Favorites virtual row (Python ensure_favorites)
    {
        ChatRow fav;
        fav.peerId = -1;
        fav.title = QStringLiteral("Избранное");
        fav.lastMessage = QStringLiteral("Сюда можно сохранять мысли и файлы");
        fav.lastAt = QStringLiteral("19:36");
        fav.pinned = true;
        fav.favorites = true;
        fav.seed = 11;
        rows.push_back(fav);
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT u.id, u.public_id, u.first_name, u.last_name, u.nickname, u.role, "
        "  COALESCE(ch.pinned, 0) AS pinned, "
        "  (SELECT m.body FROM messages m WHERE m.is_deleted = 0 AND "
        "    ((m.sender_id = u.id AND m.receiver_id = :me) OR (m.sender_id = :me2 AND m.receiver_id = u.id)) "
        "   ORDER BY m.id DESC LIMIT 1) AS last_body, "
        "  (SELECT m.created_at FROM messages m WHERE m.is_deleted = 0 AND "
        "    ((m.sender_id = u.id AND m.receiver_id = :me3) OR (m.sender_id = :me4 AND m.receiver_id = u.id)) "
        "   ORDER BY m.id DESC LIMIT 1) AS last_at, "
        "  (SELECT COUNT(*) FROM messages m WHERE m.is_deleted = 0 AND m.is_read = 0 "
        "    AND m.sender_id = u.id AND m.receiver_id = :me5) AS unread, "
        "  u.avatar_path, "
        "  (SELECT m.sender_id FROM messages m WHERE m.is_deleted = 0 AND "
        "    ((m.sender_id = u.id AND m.receiver_id = :me8) OR (m.sender_id = :me9 AND m.receiver_id = u.id)) "
        "   ORDER BY m.id DESC LIMIT 1) AS last_sender, "
        "  (SELECT m.is_read FROM messages m WHERE m.is_deleted = 0 AND "
        "    ((m.sender_id = u.id AND m.receiver_id = :me10) OR (m.sender_id = :me11 AND m.receiver_id = u.id)) "
        "   ORDER BY m.id DESC LIMIT 1) AS last_is_read, "
        "  (SELECT m.id FROM messages m WHERE m.is_deleted = 0 AND "
        "    ((m.sender_id = u.id AND m.receiver_id = :me12) OR (m.sender_id = :me13 AND m.receiver_id = u.id)) "
        "   ORDER BY m.id DESC LIMIT 1) AS last_id, "
        "  c.alias "
        "FROM contacts c "
        "JOIN users u ON u.id = c.contact_id "
        "LEFT JOIN chats ch ON ch.owner_id = :me6 AND ch.peer_id = u.id "
        "WHERE c.owner_id = :me7 "
        "ORDER BY pinned DESC, datetime(COALESCE(last_at, '1970-01-01')) DESC, u.first_name"));
    q.bindValue(QStringLiteral(":me"), me);
    q.bindValue(QStringLiteral(":me2"), me);
    q.bindValue(QStringLiteral(":me3"), me);
    q.bindValue(QStringLiteral(":me4"), me);
    q.bindValue(QStringLiteral(":me5"), me);
    q.bindValue(QStringLiteral(":me6"), me);
    q.bindValue(QStringLiteral(":me7"), me);
    q.bindValue(QStringLiteral(":me8"), me);
    q.bindValue(QStringLiteral(":me9"), me);
    q.bindValue(QStringLiteral(":me10"), me);
    q.bindValue(QStringLiteral(":me11"), me);
    q.bindValue(QStringLiteral(":me12"), me);
    q.bindValue(QStringLiteral(":me13"), me);

    if (!q.exec()) {
        setError(q.lastError().text());
        chats_->setRows(rows);
        return;
    }

    while (q.next()) {
        ChatRow row;
        row.peerId = q.value(0).toInt();
        row.publicId = q.value(1).toString();
        const QString first = q.value(2).toString();
        const QString last = q.value(3).toString();
        const QString nick = q.value(4).toString();
        const QString alias = q.value(14).toString().trimmed();
        row.title = !alias.isEmpty()
                        ? alias
                        : (nick.isEmpty() ? (first + QLatin1Char(' ') + last).trimmed() : nick);
        if (row.title.isEmpty())
            row.title = row.publicId;
        const QString role = q.value(5).toString();
        if (role == QLatin1String("teacher"))
            row.tag = QStringLiteral("Учитель");
        row.pinned = q.value(6).toInt() != 0;
        row.lastMessage = q.value(7).toString();
        row.lastAt = q.value(8).toString();
        row.unread = q.value(9).toInt();
        row.seed = row.peerId;
        const bool hideAvatar = prefs_ && prefs_->privacyFor(row.publicId)
                                              .value(QStringLiteral("hide_avatar")).toBool();
        const QString avatarPath = q.value(10).toString();
        const int lastSender = q.value(11).toInt();
        row.lastMine = lastSender == me && lastSender > 0;
        row.lastRead = q.value(12).toInt() != 0;
        row.lastId = q.value(13).toInt();
        if (!hideAvatar && !avatarPath.isEmpty() && QFileInfo::exists(avatarPath))
            row.avatarUrl = QUrl::fromLocalFile(avatarPath).toString();
        if (prefs_ && prefs_->isBlocked(session_->publicId(), row.publicId))
            continue;
        rows.push_back(row);
    }
    noteIncoming(rows);
    chats_->setRows(rows);
    setError(QString());
}

void ChatService::refreshGroups()
{
    QVector<GroupRow> rows;
    if (!session_->loggedIn()) {
        groups_->setRows(rows);
        return;
    }
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        if (remote_->get(QStringLiteral("/api/groups"), session_->token(), reply, netError)) {
            const QJsonArray list = reply.value(QStringLiteral("groups")).toArray();
            for (const QJsonValue &item : list) {
                const QJsonObject group = item.toObject();
                GroupRow row;
                row.groupId = group.value(QStringLiteral("id")).toInt();
                row.title = group.value(QStringLiteral("title")).toString();
                row.about = group.value(QStringLiteral("about")).toString();
                row.seed = row.groupId;
                if (activeIsGroup_ && row.groupId == activeGroupId_) {
                    const QString code = group.value(QStringLiteral("invite_code")).toString();
                    if (groupInviteCode_ != code) {
                        groupInviteCode_ = code;
                        emit activePeerChanged();
                    }
                }
                rows.push_back(row);
            }
        }
        groups_->setRows(rows);
        return;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT g.id, g.title, g.seed, "
        "  (SELECT COUNT(*) FROM group_members gm WHERE gm.group_id = g.id) AS members, "
        "  (SELECT gm2.body FROM group_messages gm2 WHERE gm2.group_id = g.id "
        "   ORDER BY gm2.id DESC LIMIT 1) AS preview, "
        "  (SELECT gm3.created_at FROM group_messages gm3 WHERE gm3.group_id = g.id "
        "   ORDER BY gm3.id DESC LIMIT 1) AS last_at, "
        "  g.avatar_path, g.about, "
        "  (SELECT COUNT(*) FROM group_messages gu WHERE gu.group_id = g.id "
        "   AND gu.sender_id != ? AND gu.is_read = 0) AS unread "
        "FROM groups_ g "
        "JOIN group_members m ON m.group_id = g.id AND m.user_id = ? "
        "ORDER BY datetime(COALESCE(last_at, '1970-01-01')) DESC"));
    q.addBindValue(session_->userId());
    q.addBindValue(session_->userId());
    if (!q.exec()) {
        setError(q.lastError().text());
        groups_->setRows(rows);
        return;
    }
    while (q.next()) {
        GroupRow row;
        row.groupId = q.value(0).toInt();
        row.title = q.value(1).toString();
        row.seed = q.value(2).toInt();
        row.members = q.value(3).toInt();
        row.preview = q.value(4).toString();
        row.lastAt = q.value(5).toString();
        const QString avatarPath = q.value(6).toString();
        row.about = q.value(7).toString();
        if (row.preview.isEmpty())
            row.preview = row.about;
        if (!avatarPath.isEmpty() && QFileInfo::exists(avatarPath))
            row.avatarUrl = QUrl::fromLocalFile(avatarPath).toString();
        row.unread = q.value(8).toInt();
        rows.push_back(row);
    }
    groups_->setRows(rows);
}

namespace {
QString presenceLabel(const QString &seenAt, bool hideSeen);
}

void ChatService::notePeersChanged()
{
    if (!activeIsGroup_ && !activeIsFavorites_ && activePeerId_ > 0)
        loadPeerMeta(activePeerId_);
    if (activePeerId_ > 0 || activeIsGroup_)
        emit activePeerChanged();
}

void ChatService::loadPeerMeta(int peerId)
{
    activePeerPublicId_.clear();
    activePeerStatus_.clear();
    activePeerRole_.clear();
    if (peerId <= 0)
        return;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        if (remote_->get(QStringLiteral("/api/users/%1").arg(peerId), session_->token(), reply, netError, 4000)) {
            const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
            activePeerPublicId_ = user.value(QStringLiteral("public_id")).toString();
            activePeerRole_ = user.value(QStringLiteral("role")).toString();
            activePeerStatus_ = presenceLabel(user.value(QStringLiteral("last_active_at")).toString(), false);
        } else {
            activePeerStatus_ = QStringLiteral("был(а) недавно");
        }
        return;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT public_id, status_text, role, first_name, last_name FROM users WHERE id = ?"));
    q.addBindValue(peerId);
    if (!q.exec() || !q.next())
        return;
    activePeerPublicId_ = q.value(0).toString();
    const bool hideSeen = prefs_
                          && prefs_->privacyFor(activePeerPublicId_)
                                 .value(QStringLiteral("hide_last_seen"))
                                 .toBool();
    QString seenAt;
    if (!hideSeen) {
        QSqlQuery seen(db_->connection());
        seen.prepare(QStringLiteral("SELECT last_active_at FROM users WHERE id = ?"));
        seen.addBindValue(peerId);
        if (seen.exec() && seen.next())
            seenAt = seen.value(0).toString().trimmed();
    }
    if (hideSeen)
        activePeerStatus_.clear();
    else
        activePeerStatus_ = presenceLabel(seenAt, false);
    activePeerRole_ = q.value(2).toString();
    if (activePeerName_.trimmed().isEmpty()) {
        activePeerName_ = (q.value(3).toString() + QLatin1Char(' ') + q.value(4).toString()).trimmed();
    }
}

void ChatService::noteOutgoing(int id, bool group)
{
    if (id <= 0 || online_ || activeIsFavorites_)
        return;
    const QString key = (group ? QStringLiteral("g") : QStringLiteral("m")) + QString::number(id);
    if (pending_.contains(key))
        return;
    pending_.insert(key);
    savePending();
    ++pendingTick_;
    emit pendingChanged();
}

void ChatService::savePending()
{
    if (!prefs_)
        return;
    prefs_->setString(QStringLiteral("net_pending"), QStringList(pending_.values()).join(QLatin1Char(',')));
}

void ChatService::loadPending()
{
    pending_.clear();
    if (!prefs_)
        return;
    const QString raw = prefs_->getString(QStringLiteral("net_pending"));
    const QStringList parts = raw.split(QLatin1Char(','), Qt::SkipEmptyParts);
    for (const QString &part : parts)
        pending_.insert(part.trimmed());
}

void ChatService::setReachable(bool online)
{
    online_ = online;
    if (!online || pending_.isEmpty())
        return;
    pending_.clear();
    savePending();
    ++pendingTick_;
    emit pendingChanged();
}

bool ChatService::messageWaiting(int id, bool group) const
{
    if (id <= 0)
        return false;
    const QString key = (group ? QStringLiteral("g") : QStringLiteral("m")) + QString::number(id);
    return pending_.contains(key);
}

QString ChatService::previewForMessage(int messageId) const
{
    if (messageId <= 0)
        return {};
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        q.prepare(QStringLiteral("SELECT body FROM group_messages WHERE id = ?"));
    } else {
        q.prepare(QStringLiteral("SELECT body FROM messages WHERE id = ?"));
    }
    q.addBindValue(messageId);
    if (!q.exec() || !q.next())
        return {};
    QString body = q.value(0).toString();
    if (body.size() > 80)
        body = body.left(77) + QStringLiteral("…");
    return body;
}

void ChatService::clearCompose()
{
    replyToId_ = 0;
    replyPreview_.clear();
    editingMessageId_ = 0;
    emit composeChanged();
}

void ChatService::setReplyTo(int messageId, const QString &preview)
{
    editingMessageId_ = 0;
    replyToId_ = messageId;
    replyPreview_ = preview.isEmpty() ? previewForMessage(messageId) : preview;
    emit composeChanged();
}

void ChatService::setEditing(int messageId, const QString &text)
{
    Q_UNUSED(text);
    replyToId_ = 0;
    replyPreview_.clear();
    editingMessageId_ = messageId;
    emit composeChanged();
}

void ChatService::openChat(int peerId, const QString &peerName)
{
    if (peerId < 0) {
        openFavorites();
        return;
    }
    clearError();
    clearCompose();
    activeIsFavorites_ = false;
    activeIsGroup_ = false;
    activeGroupId_ = 0;
    activeGroupMembers_ = 0;
    questionsCount_ = 0;
    activePeerId_ = peerId;
    activePeerName_ = peerName;
    touchActivity();
    loadPeerMeta(peerId);
    emit activePeerChanged();
    emit questionsChanged();
    refreshMessages();
}

void ChatService::openGroup(int groupId, const QString &title)
{
    qInfo() << "openGroup" << groupId << title
            << "wasGroup" << activeIsGroup_ << "wasFav" << activeIsFavorites_
            << "wasPeer" << activePeerId_;
    clearError();
    clearCompose();
    activeIsFavorites_ = false;
    activeIsGroup_ = true;
    activeGroupId_ = groupId;
    activePeerId_ = 0;
    activePeerName_ = title;
    touchActivity();
    activePeerPublicId_.clear();
    activePeerStatus_.clear();
    activePeerRole_.clear();
    groupInviteCode_.clear();

    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        if (remote_->get(QStringLiteral("/api/groups/%1/members").arg(groupId), session_->token(), reply, netError)) {
            groupInviteCode_ = reply.value(QStringLiteral("invite_code")).toString();
            activeGroupMembers_ = reply.value(QStringLiteral("members")).toArray().size();
            emit activePeerChanged();
            refreshQuestions();
            refreshMessages();
            qInfo() << "openGroup remote ok, members" << activeGroupMembers_;
            return;
        }
        qWarning() << "openGroup remote members failed" << netError;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("SELECT COUNT(*) FROM group_members WHERE group_id = ?"));
    q.addBindValue(groupId);
    activeGroupMembers_ = (q.exec() && q.next()) ? q.value(0).toInt() : 0;

    emit activePeerChanged();
    refreshQuestions();
    refreshMessages();
    qInfo() << "openGroup local ok, members" << activeGroupMembers_;
}

void ChatService::openFavorites()
{
    qInfo() << "openFavorites"
            << "wasGroup" << activeIsGroup_ << "wasPeer" << activePeerId_;
    clearError();
    clearCompose();
    activeIsFavorites_ = true;
    activeIsGroup_ = false;
    activeGroupId_ = 0;
    activeGroupMembers_ = 0;
    questionsCount_ = 0;
    activePeerId_ = (remote_ && RemoteApi::active(session_)) ? session_->userId() : -1;
    activePeerName_ = QStringLiteral("Избранное");
    activePeerPublicId_.clear();
    activePeerStatus_.clear();
    activePeerRole_.clear();
    touchActivity();
    emit activePeerChanged();
    emit questionsChanged();
    refreshMessages();
    qInfo() << "openFavorites done, peer" << activePeerId_;
}

void ChatService::closeChat()
{
    threadVisible_ = false;
    if (recording_)
        finishVoice(false);
    clearCompose();
    activePeerId_ = 0;
    activePeerName_.clear();
    activePeerPublicId_.clear();
    activePeerStatus_.clear();
    activePeerRole_.clear();
    activeIsFavorites_ = false;
    activeIsGroup_ = false;
    activeGroupId_ = 0;
    activeGroupMembers_ = 0;
    questionsCount_ = 0;
    messages_->setRows({});
    emit activePeerChanged();
    emit questionsChanged();
}

QVariantMap ChatService::peerProfile(int peerId) const
{
    QVariantMap m;
    if (peerId <= 0)
        return m;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        if (remote_->get(QStringLiteral("/api/users/%1").arg(peerId), session_->token(), reply, netError, 4000)) {
            const QJsonObject user = reply.value(QStringLiteral("user")).toObject();
            const QString first = user.value(QStringLiteral("first_name")).toString();
            const QString last = user.value(QStringLiteral("last_name")).toString();
            m.insert(QStringLiteral("userId"), user.value(QStringLiteral("id")).toInt());
            m.insert(QStringLiteral("publicId"), user.value(QStringLiteral("public_id")).toString());
            m.insert(QStringLiteral("firstName"), first);
            m.insert(QStringLiteral("lastName"), last);
            m.insert(QStringLiteral("nickname"), user.value(QStringLiteral("nickname")).toString());
            m.insert(QStringLiteral("role"), user.value(QStringLiteral("role")).toString());
            m.insert(QStringLiteral("statusText"), user.value(QStringLiteral("status_text")).toString());
            m.insert(QStringLiteral("city"), user.value(QStringLiteral("city")).toString());
            m.insert(QStringLiteral("className"), user.value(QStringLiteral("class_name")).toString());
            m.insert(QStringLiteral("schoolName"), user.value(QStringLiteral("school_name")).toString());
            m.insert(QStringLiteral("contactValue"), user.value(QStringLiteral("contact_value")).toString());
            m.insert(QStringLiteral("displayName"), user.value(QStringLiteral("display_name")).toString());
            if (m.value(QStringLiteral("displayName")).toString().isEmpty())
                m.insert(QStringLiteral("displayName"), (first + QLatin1Char(' ') + last).trimmed());
            m.insert(QStringLiteral("seen"), QStringLiteral("был(а) недавно"));
            return m;
        }
        m.insert(QStringLiteral("userId"), peerId);
        m.insert(QStringLiteral("publicId"), activePeerPublicId_);
        m.insert(QStringLiteral("displayName"), activePeerName_);
        m.insert(QStringLiteral("firstName"), activePeerName_);
        return m;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, public_id, first_name, last_name, nickname, role, status_text, "
        "city, class_name, school_name, contact_value, avatar_path, last_active_at FROM users WHERE id = ?"));
    q.addBindValue(peerId);
    if (!q.exec() || !q.next())
        return m;
    m.insert(QStringLiteral("userId"), q.value(0).toInt());
    m.insert(QStringLiteral("publicId"), q.value(1).toString());
    m.insert(QStringLiteral("firstName"), q.value(2).toString());
    m.insert(QStringLiteral("lastName"), q.value(3).toString());
    m.insert(QStringLiteral("nickname"), q.value(4).toString());
    m.insert(QStringLiteral("role"), q.value(5).toString());
    m.insert(QStringLiteral("statusText"), q.value(6).toString());
    m.insert(QStringLiteral("city"), q.value(7).toString());
    m.insert(QStringLiteral("className"), q.value(8).toString());
    m.insert(QStringLiteral("schoolName"), q.value(9).toString());
    m.insert(QStringLiteral("contactValue"), q.value(10).toString());
    const QString avatarPath = q.value(11).toString();
    const QString seenAt = q.value(12).toString();
    if (!avatarPath.isEmpty() && QFileInfo::exists(avatarPath))
        m.insert(QStringLiteral("avatarUrl"), QUrl::fromLocalFile(avatarPath).toString());
    m.insert(QStringLiteral("displayName"),
             (q.value(2).toString() + QLatin1Char(' ') + q.value(3).toString()).trimmed());
    QString seen = QStringLiteral("был(а) недавно");
    if (!seenAt.trimmed().isEmpty()) {
        QDateTime when = QDateTime::fromString(seenAt.trimmed(), QStringLiteral("yyyy-MM-dd HH:mm:ss"));
        when.setTimeSpec(Qt::UTC);
        const qint64 secs = when.isValid() ? when.secsTo(QDateTime::currentDateTimeUtc()) : -1;
        if (secs >= 0 && secs < 90)
            seen = QStringLiteral("в сети");
        else if (when.isValid() && when.toLocalTime().date() == QDate::currentDate())
            seen = QStringLiteral("был(а) в ") + when.toLocalTime().toString(QStringLiteral("HH:mm"));
        else if (when.isValid())
            seen = QStringLiteral("был(а) ") + when.toLocalTime().toString(QStringLiteral("dd.MM"));
    }
    m.insert(QStringLiteral("seen"), seen);
    if (prefs_) {
        const QVariantMap priv = prefs_->privacyFor(q.value(1).toString());
        const bool hideAvatar = priv.value(QStringLiteral("hide_avatar")).toBool();
        const bool hideSeen = priv.value(QStringLiteral("hide_last_seen")).toBool();
        const bool hideContact = priv.value(QStringLiteral("hide_contact")).toBool();
        const bool hideGroups = priv.value(QStringLiteral("hide_groups")).toBool();
        m.insert(QStringLiteral("hideAvatar"), hideAvatar);
        m.insert(QStringLiteral("hideLastSeen"), hideSeen);
        m.insert(QStringLiteral("hideContact"), hideContact);
        m.insert(QStringLiteral("hideGroups"), hideGroups);
        if (hideAvatar) {
            m.insert(QStringLiteral("displayName"), QStringLiteral("Пользователь"));
            m.insert(QStringLiteral("firstName"), QStringLiteral("?"));
            m.insert(QStringLiteral("lastName"), QString());
            m.remove(QStringLiteral("avatarUrl"));
        }
        if (hideSeen) {
            m.insert(QStringLiteral("statusText"), QStringLiteral("был(а) недавно"));
            m.insert(QStringLiteral("seen"), QStringLiteral("был(а) недавно"));
        }
        if (hideContact)
            m.insert(QStringLiteral("contactValue"), QString());
    }
    return m;
}

QVariantMap ChatService::groupProfile() const
{
    QVariantMap m;
    if (!activeIsGroup_ || activeGroupId_ <= 0)
        return m;
    m.insert(QStringLiteral("groupId"), activeGroupId_);
    m.insert(QStringLiteral("title"), activePeerName_);
    m.insert(QStringLiteral("members"), activeGroupMembers_);
    m.insert(QStringLiteral("questions"), questionsCount_);
    QSqlQuery meta(db_->connection());
    meta.prepare(QStringLiteral("SELECT about, avatar_path FROM groups_ WHERE id = ?"));
    meta.addBindValue(activeGroupId_);
    if (meta.exec() && meta.next()) {
        m.insert(QStringLiteral("about"), meta.value(0).toString());
        const QString avatarPath = meta.value(1).toString();
        if (!avatarPath.isEmpty() && QFileInfo::exists(avatarPath))
            m.insert(QStringLiteral("avatarUrl"), QUrl::fromLocalFile(avatarPath).toString());
    }
    return m;
}

namespace {

QString presenceLabel(const QString &seenAt, bool hideSeen)
{
    if (hideSeen || seenAt.trimmed().isEmpty())
        return QStringLiteral("был(а) недавно");
    QDateTime when = QDateTime::fromString(seenAt.trimmed(), QStringLiteral("yyyy-MM-dd HH:mm:ss"));
    when.setTimeSpec(Qt::UTC);
    const qint64 secs = when.isValid() ? when.secsTo(QDateTime::currentDateTimeUtc()) : -1;
    if (secs >= 0 && secs < 90)
        return QStringLiteral("в сети");
    if (when.isValid() && when.toLocalTime().date() == QDate::currentDate())
        return QStringLiteral("был(а) в ") + when.toLocalTime().toString(QStringLiteral("HH:mm"));
    if (when.isValid())
        return QStringLiteral("был(а) ") + when.toLocalTime().toString(QStringLiteral("dd.MM"));
    return QStringLiteral("был(а) недавно");
}

QString avatarUrlFor(const QString &path)
{
    if (path.isEmpty() || !QFileInfo::exists(path))
        return {};
    return QUrl::fromLocalFile(path).toString();
}

QVariantMap personRow(int userId, const QString &first, const QString &last, const QString &publicId,
                      const QString &avatarPath, const QString &seenAt, bool hideSeen)
{
    QVariantMap row;
    row.insert(QStringLiteral("userId"), userId);
    row.insert(QStringLiteral("displayName"), (first + QLatin1Char(' ') + last).trimmed());
    row.insert(QStringLiteral("avatarUrl"), avatarUrlFor(avatarPath));
    row.insert(QStringLiteral("status"), presenceLabel(seenAt, hideSeen));
    row.insert(QStringLiteral("online"), row.value(QStringLiteral("status")).toString() == QLatin1String("в сети"));
    Q_UNUSED(publicId);
    return row;
}

} // namespace

QVariantList ChatService::listGroupMembers() const
{
    QVariantList out;
    if (!activeIsGroup_ || activeGroupId_ <= 0)
        return out;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/groups/%1/members").arg(activeGroupId_);
        if (!remote_->get(path, session_->token(), reply, netError))
            return out;
        const QJsonArray people = reply.value(QStringLiteral("members")).toArray();
        for (const QJsonValue &item : people) {
            const QJsonObject user = item.toObject();
            QVariantMap row;
            row.insert(QStringLiteral("userId"), user.value(QStringLiteral("id")).toInt());
            row.insert(QStringLiteral("displayName"), user.value(QStringLiteral("display_name")).toString());
            row.insert(QStringLiteral("publicId"), user.value(QStringLiteral("public_id")).toString());
            row.insert(QStringLiteral("status"), QStringLiteral("в группе"));
            out.append(row);
        }
        return out;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT u.id, u.first_name, u.last_name, u.public_id, u.avatar_path, u.last_active_at "
        "FROM group_members m JOIN users u ON u.id = m.user_id WHERE m.group_id = ? "
        "ORDER BY u.first_name, u.last_name"));
    q.addBindValue(activeGroupId_);
    if (!q.exec())
        return out;
    while (q.next()) {
        const QString publicId = q.value(3).toString();
        const bool hide = prefs_
                          && prefs_->privacyFor(publicId).value(QStringLiteral("hide_last_seen")).toBool();
        const QVariantMap row = personRow(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                                          publicId, q.value(4).toString(), q.value(5).toString(), hide);
        if (!row.value(QStringLiteral("displayName")).toString().isEmpty())
            out.append(row);
    }
    return out;
}

void ChatService::refreshQuestions()
{
    questionsCount_ = 0;
    if (!activeIsGroup_ || activeGroupId_ <= 0) {
        emit questionsChanged();
        return;
    }
    if (remote_ && RemoteApi::active(session_)) {
        questionsCount_ = listQuestions().size();
        emit questionsChanged();
        return;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("SELECT COUNT(*) FROM group_questions WHERE group_id = ?"));
    q.addBindValue(activeGroupId_);
    if (q.exec() && q.next())
        questionsCount_ = q.value(0).toInt();
    emit questionsChanged();
}

QVariantList ChatService::listQuestions() const
{
    QVariantList out;
    if (!activeIsGroup_ || activeGroupId_ <= 0)
        return out;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/groups/%1/questions").arg(activeGroupId_);
        if (!remote_->get(path, session_->token(), reply, netError))
            return out;
        const QJsonArray list = reply.value(QStringLiteral("questions")).toArray();
        for (const QJsonValue &item : list) {
            const QJsonObject question = item.toObject();
            const QString answer = question.value(QStringLiteral("answer")).toString();
            QVariantMap row;
            row.insert(QStringLiteral("id"), question.value(QStringLiteral("id")).toInt());
            row.insert(QStringLiteral("body"), question.value(QStringLiteral("body")).toString());
            row.insert(QStringLiteral("likes"), question.value(QStringLiteral("likes")).toInt());
            row.insert(QStringLiteral("answer"), answer);
            row.insert(QStringLiteral("answerBy"), question.value(QStringLiteral("answer_by")).toString());
            row.insert(QStringLiteral("answered"), !answer.isEmpty());
            row.insert(QStringLiteral("liked"), question.value(QStringLiteral("liked")).toBool());
            out.push_back(row);
        }
        return out;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, body, likes, answer_text, answer_by FROM group_questions "
        "WHERE group_id = ? ORDER BY likes DESC, id DESC"));
    q.addBindValue(activeGroupId_);
    if (!q.exec())
        return out;
    while (q.next()) {
        QVariantMap m;
        m.insert(QStringLiteral("id"), q.value(0).toInt());
        m.insert(QStringLiteral("body"), q.value(1).toString());
        m.insert(QStringLiteral("likes"), q.value(2).toInt());
        m.insert(QStringLiteral("answer"), q.value(3).toString());
        m.insert(QStringLiteral("answerBy"), q.value(4).toString());
        m.insert(QStringLiteral("answered"), !q.value(3).toString().isEmpty());
        bool liked = false;
        if (session_ && session_->loggedIn()) {
            QSqlQuery mine(db_->connection());
            mine.prepare(QStringLiteral(
                "SELECT 1 FROM question_likes WHERE question_id = ? AND user_id = ?"));
            mine.addBindValue(q.value(0).toInt());
            mine.addBindValue(session_->userId());
            liked = mine.exec() && mine.next();
        }
        m.insert(QStringLiteral("liked"), liked);
        out.push_back(m);
    }
    return out;
}

namespace {

QString foldQuestion(const QString &text)
{
    QString cleaned;
    cleaned.reserve(text.size());
    const QString lower = text.toLower().replace(QChar(0x0451), QChar(u'е'));
    for (const QChar ch : lower) {
        if (ch.isLetterOrNumber() || ch.isSpace())
            cleaned += ch;
        else
            cleaned += QLatin1Char(' ');
    }
    static const QHash<QString, QString> nums = {
        {QStringLiteral("ноль"), QStringLiteral("0")},
        {QStringLiteral("один"), QStringLiteral("1")},
        {QStringLiteral("одна"), QStringLiteral("1")},
        {QStringLiteral("первую"), QStringLiteral("1")},
        {QStringLiteral("первый"), QStringLiteral("1")},
        {QStringLiteral("первая"), QStringLiteral("1")},
        {QStringLiteral("два"), QStringLiteral("2")},
        {QStringLiteral("две"), QStringLiteral("2")},
        {QStringLiteral("вторую"), QStringLiteral("2")},
        {QStringLiteral("второй"), QStringLiteral("2")},
        {QStringLiteral("три"), QStringLiteral("3")},
        {QStringLiteral("третью"), QStringLiteral("3")},
        {QStringLiteral("третий"), QStringLiteral("3")},
        {QStringLiteral("третья"), QStringLiteral("3")},
        {QStringLiteral("четыре"), QStringLiteral("4")},
        {QStringLiteral("четвертую"), QStringLiteral("4")},
        {QStringLiteral("четвёртую"), QStringLiteral("4")},
        {QStringLiteral("пять"), QStringLiteral("5")},
        {QStringLiteral("пятую"), QStringLiteral("5")},
        {QStringLiteral("шесть"), QStringLiteral("6")},
        {QStringLiteral("семь"), QStringLiteral("7")},
        {QStringLiteral("восемь"), QStringLiteral("8")},
        {QStringLiteral("девять"), QStringLiteral("9")},
        {QStringLiteral("десять"), QStringLiteral("10")},
    };
    static const QSet<QString> stop = {
        QStringLiteral("пожалуйста"), QStringLiteral("подскажите"), QStringLiteral("скажите"),
        QStringLiteral("вопрос"), QStringLiteral("можно"), QStringLiteral("ли"),
        QStringLiteral("как"), QStringLiteral("что"), QStringLiteral("где"),
        QStringLiteral("когда"), QStringLiteral("из"), QStringLiteral("в"),
        QStringLiteral("на"), QStringLiteral("по"), QStringLiteral("к"),
        QStringLiteral("и"), QStringLiteral("а"),
    };
    QStringList parts;
    const QStringList words = cleaned.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    for (QString w : words) {
        w = nums.value(w, w);
        if (stop.contains(w))
            continue;
        if (w.startsWith(QStringLiteral("домаш")))
            w = QStringLiteral("дз");
        if (w.startsWith(QStringLiteral("задач")))
            w = QStringLiteral("задача");
        parts.append(w);
    }
    return parts.join(QLatin1Char(' '));
}

int longestCommon(const QString &a, const QString &b)
{
    if (a.isEmpty() || b.isEmpty())
        return 0;
    QVector<int> prev(b.size() + 1, 0);
    QVector<int> cur(b.size() + 1, 0);
    for (int i = 1; i <= a.size(); ++i) {
        for (int j = 1; j <= b.size(); ++j) {
            if (a.at(i - 1) == b.at(j - 1))
                cur[j] = prev[j - 1] + 1;
            else
                cur[j] = qMax(prev[j], cur[j - 1]);
        }
        prev.swap(cur);
        cur.fill(0);
    }
    return prev.last();
}

double questionSimilarity(const QString &a, const QString &b)
{
    const QString na = foldQuestion(a);
    const QString nb = foldQuestion(b);
    if (na.isEmpty() || nb.isEmpty())
        return 0.0;
    if (na == nb)
        return 1.0;
    const double seq = (2.0 * longestCommon(na, nb)) / (na.size() + nb.size());
    const QStringList la = na.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    const QStringList lb = nb.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    const QSet<QString> sa(la.cbegin(), la.cend());
    const QSet<QString> sb(lb.cbegin(), lb.cend());
    if (sa.isEmpty() || sb.isEmpty())
        return seq;
    int inter = 0;
    for (const QString &w : sa) {
        if (sb.contains(w))
            ++inter;
    }
    const int uni = sa.size() + sb.size() - inter;
    const double jacc = uni > 0 ? double(inter) / uni : 0.0;
    QSet<QString> numsA;
    QSet<QString> numsB;
    for (const QString &w : sa) {
        if (!w.isEmpty() && w.at(0).isDigit())
            numsA.insert(w);
    }
    for (const QString &w : sb) {
        if (!w.isEmpty() && w.at(0).isDigit())
            numsB.insert(w);
    }
    if (!numsA.isEmpty() && !numsB.isEmpty() && numsA != numsB)
        return qMin(seq, jacc) * 0.5;
    return qMax(seq, 0.55 * seq + 0.45 * jacc);
}

} // namespace

bool ChatService::addQuestion(const QString &text)
{
    setNotice(QString());
    const QString body = text.trimmed();
    if (!session_ || !session_->loggedIn()) {
        setError(QStringLiteral("Нужно войти в аккаунт"));
        return false;
    }
    if (!activeIsGroup_ || activeGroupId_ <= 0) {
        setError(QStringLiteral("Вопросы можно задавать только в группе"));
        return false;
    }
    if (body.isEmpty()) {
        setError(QStringLiteral("Напишите вопрос"));
        return false;
    }
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject payload;
        payload.insert(QStringLiteral("body"), body);
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/groups/%1/questions").arg(activeGroupId_);
        if (!remote_->post(path, payload, session_->token(), reply, netError)) {
            setError(netError);
            return false;
        }
        setNotice(QStringLiteral("Вопрос добавлен"));
        refreshQuestions();
        emit questionsChanged();
        return true;
    }

    QSqlQuery existing(db_->connection());
    existing.prepare(QStringLiteral(
        "SELECT id, body FROM group_questions WHERE group_id = ?"));
    existing.addBindValue(activeGroupId_);
    int bestId = 0;
    double bestScore = 0.0;
    if (existing.exec()) {
        while (existing.next()) {
            const double score = questionSimilarity(body, existing.value(1).toString());
            if (score >= 0.74 && score > bestScore) {
                bestScore = score;
                bestId = existing.value(0).toInt();
            }
        }
    }
    if (bestId > 0) {
        QSqlQuery like(db_->connection());
        like.prepare(QStringLiteral(
            "INSERT OR IGNORE INTO question_likes (question_id, user_id) VALUES (?,?)"));
        like.addBindValue(bestId);
        like.addBindValue(session_->userId());
        if (!like.exec())
            return false;
        if (like.numRowsAffected() > 0) {
            QSqlQuery up(db_->connection());
            up.prepare(QStringLiteral(
                "UPDATE group_questions SET likes = likes + 1 WHERE id = ?"));
            up.addBindValue(bestId);
            up.exec();
            setNotice(QStringLiteral("Похожий вопрос уже есть — засчитан лайк"));
        } else {
            setNotice(QStringLiteral("Похожий вопрос уже есть"));
        }
        refreshQuestions();
        emit questionsChanged();
        return true;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "INSERT INTO group_questions (group_id, author_id, body, likes) VALUES (?,?,?,1)"));
    q.addBindValue(activeGroupId_);
    q.addBindValue(session_->userId());
    q.addBindValue(body);
    if (!q.exec()) {
        setError(QStringLiteral("Не удалось сохранить вопрос"));
        return false;
    }
    setNotice(QStringLiteral("Вопрос добавлен"));
    refreshQuestions();
    emit questionsChanged();
    return true;
}

bool ChatService::answerQuestion(int questionId, const QString &text)
{
    if (!session_ || !session_->loggedIn() || !activeIsGroup_ || activeGroupId_ <= 0 || questionId <= 0)
        return false;
    if (session_->role() != QLatin1String("teacher")) {
        setError(QStringLiteral("Отвечать может учитель"));
        return false;
    }
    const QString body = text.trimmed();
    if (body.isEmpty()) {
        setError(QStringLiteral("Ответ пустой"));
        return false;
    }
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject payload;
        payload.insert(QStringLiteral("body"), body);
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/questions/%1/answer").arg(questionId);
        if (!remote_->post(path, payload, session_->token(), reply, netError)) {
            setError(netError);
            return false;
        }
        setNotice(QStringLiteral("Ответ записан"));
        refreshQuestions();
        emit questionsChanged();
        return true;
    }
    const QString who = session_->displayName().trimmed().isEmpty()
                            ? QStringLiteral("Учитель")
                            : session_->displayName().trimmed();
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "UPDATE group_questions SET answer_text = ?, answer_by = ? WHERE id = ? AND group_id = ?"));
    q.addBindValue(body);
    q.addBindValue(who);
    q.addBindValue(questionId);
    q.addBindValue(activeGroupId_);
    if (!q.exec() || q.numRowsAffected() == 0) {
        setError(QStringLiteral("Не удалось сохранить ответ"));
        return false;
    }
    setNotice(QStringLiteral("Ответ записан на этом компьютере"));
    refreshQuestions();
    emit questionsChanged();
    return true;
}

void ChatService::toggleQuestionLike(int questionId)
{
    if (questionId <= 0 || !session_ || !session_->loggedIn())
        return;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/questions/%1/like").arg(questionId);
        if (remote_->post(path, QJsonObject(), session_->token(), reply, netError)) {
            refreshQuestions();
            emit questionsChanged();
        }
        return;
    }
    QSqlQuery has(db_->connection());
    has.prepare(QStringLiteral(
        "SELECT 1 FROM question_likes WHERE question_id = ? AND user_id = ?"));
    has.addBindValue(questionId);
    has.addBindValue(session_->userId());
    const bool liked = has.exec() && has.next();

    QSqlQuery q(db_->connection());
    if (liked) {
        q.prepare(QStringLiteral(
            "DELETE FROM question_likes WHERE question_id = ? AND user_id = ?"));
        q.addBindValue(questionId);
        q.addBindValue(session_->userId());
        if (!q.exec())
            return;
        QSqlQuery down(db_->connection());
        down.prepare(QStringLiteral(
            "UPDATE group_questions SET likes = MAX(0, likes - 1) WHERE id = ?"));
        down.addBindValue(questionId);
        down.exec();
    } else {
        q.prepare(QStringLiteral(
            "INSERT OR IGNORE INTO question_likes (question_id, user_id) VALUES (?,?)"));
        q.addBindValue(questionId);
        q.addBindValue(session_->userId());
        if (!q.exec() || q.numRowsAffected() <= 0)
            return;
        QSqlQuery up(db_->connection());
        up.prepare(QStringLiteral(
            "UPDATE group_questions SET likes = likes + 1 WHERE id = ?"));
        up.addBindValue(questionId);
        up.exec();
    }
    emit questionsChanged();
}

bool ChatService::deleteMessage(int messageId)
{
    if (!session_->loggedIn() || messageId <= 0)
        return false;
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        q.prepare(QStringLiteral("DELETE FROM group_messages WHERE id = ? AND sender_id = ?"));
    } else {
        q.prepare(QStringLiteral(
            "UPDATE messages SET is_deleted = 1 WHERE id = ? AND sender_id = ?"));
    }
    q.addBindValue(messageId);
    q.addBindValue(session_->userId());
    if (!q.exec() || q.numRowsAffected() <= 0)
        return false;
    clearCompose();
    refreshMessages();
    if (activeIsGroup_)
        refreshGroups();
    else
        refreshChats();
    return true;
}

bool ChatService::editMessage(int messageId, const QString &text)
{
    const QString body = text.trimmed();
    if (!session_->loggedIn() || messageId <= 0 || body.isEmpty())
        return false;
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        q.prepare(QStringLiteral(
            "UPDATE group_messages SET body = ? WHERE id = ? AND sender_id = ?"));
        q.addBindValue(body);
        q.addBindValue(messageId);
        q.addBindValue(session_->userId());
    } else {
        q.prepare(QStringLiteral(
            "UPDATE messages SET body = ?, edited_at = datetime('now') "
            "WHERE id = ? AND sender_id = ? AND is_deleted = 0"));
        q.addBindValue(body);
        q.addBindValue(messageId);
        q.addBindValue(session_->userId());
    }
    if (!q.exec() || q.numRowsAffected() <= 0)
        return false;
    clearCompose();
    refreshMessages();
    return true;
}

void ChatService::markThreadRead()
{
    if (!session_ || !session_->loggedIn())
        return;
    const int me = session_->userId();
    if (activeIsFavorites_) {
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral(
            "UPDATE messages SET is_read = 1 WHERE sender_id = ? AND receiver_id = ? AND is_read = 0"));
        q.addBindValue(me);
        q.addBindValue(me);
        q.exec();
        return;
    }
    if (activeIsGroup_ && activeGroupId_ > 0) {
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral(
            "UPDATE group_messages SET is_read = 1 WHERE group_id = ? AND sender_id != ? AND is_read = 0"));
        q.addBindValue(activeGroupId_);
        q.addBindValue(me);
        q.exec();
        return;
    }
    if (activePeerId_ <= 0)
        return;
    QSqlQuery incoming(db_->connection());
    incoming.prepare(QStringLiteral(
        "UPDATE messages SET is_read = 1 WHERE is_deleted = 0 AND receiver_id = ? "
        "AND sender_id = ? AND is_read = 0"));
    incoming.addBindValue(me);
    incoming.addBindValue(activePeerId_);
    incoming.exec();
    QSqlQuery outgoing(db_->connection());
    outgoing.prepare(QStringLiteral(
        "UPDATE messages SET is_read = 1 WHERE is_deleted = 0 AND sender_id = ? AND receiver_id = ? "
        "AND id < COALESCE((SELECT MAX(id) FROM messages WHERE is_deleted = 0 "
        "AND sender_id = ? AND receiver_id = ?), 0)"));
    outgoing.addBindValue(me);
    outgoing.addBindValue(activePeerId_);
    outgoing.addBindValue(activePeerId_);
    outgoing.addBindValue(me);
    outgoing.exec();
}

void ChatService::setThreadVisible(bool visible)
{
    if (threadVisible_ == visible)
        return;

    threadVisible_ = visible;

    if (threadVisible_)
        refreshMessages();
}

void ChatService::refreshMessages()
{
    QVector<MessageRow> rows;
    if (!session_->loggedIn()) {
        messages_->setRows(rows);
        reloadMessageLikes();
        return;
    }
    const int me = session_->userId();
    if (remote_ && RemoteApi::active(session_)) {
        reactions_.clear();
        reactionLine_.clear();
        QJsonObject reply;
        QString netError;

        if (!receiptSettingsLoaded_) {
            QJsonObject settingsReply;
            QString settingsError;
            if (remote_->get(QStringLiteral("/api/me/settings"),
                             session_->token(), settingsReply, settingsError)) {
                const QJsonObject settings =
                    settingsReply.value(QStringLiteral("settings")).toObject();
                readReceiptsEnabled_ =
                    settings.value(QStringLiteral("read_receipts")).toBool(true);
                receiptSettingsLoaded_ = true;
            }
        }

        QJsonArray deliveredIds;
        QJsonArray readIds;

        QString path;
        if (activeIsGroup_ && activeGroupId_ > 0)
            path = QStringLiteral("/api/groups/%1/messages").arg(activeGroupId_);
        else if (activePeerId_ > 0)
            path = QStringLiteral("/api/messages?peer_id=%1").arg(activePeerId_);
        if (!path.isEmpty() && remote_->get(path, session_->token(), reply, netError)) {
            const QJsonArray list = reply.value(QStringLiteral("messages")).toArray();
            for (const QJsonValue &item : list) {
                const QJsonObject message = item.toObject();
                const QString fileNameEarly = message.value(QStringLiteral("attachment_name")).toString();
                if (fileNameEarly.endsWith(QLatin1String(".gif"), Qt::CaseInsensitive))
                    continue;
                MessageRow row;
                row.id = message.value(QStringLiteral("id")).toInt();
                row.senderId = message.value(QStringLiteral("sender_id")).toInt();
                row.body = message.value(QStringLiteral("body")).toString();
                row.createdAt = message.value(QStringLiteral("created_at")).toString();
                row.mine = row.senderId == me;
                row.deliveredAt = message.value(QStringLiteral("delivered_at")).toString();
                row.readAt = message.value(QStringLiteral("read_at")).toString();
                row.isRead = message.value(QStringLiteral("is_read")).toBool()
                             || !row.readAt.isEmpty();

                if (!activeIsGroup_ && !activeIsFavorites_
                    && row.id > 0 && !row.mine) {
                    if (row.deliveredAt.isEmpty())
                        deliveredIds.append(row.id);

                    if (threadVisible_ && readReceiptsEnabled_
                        && row.readAt.isEmpty() && !row.isRead)
                        readIds.append(row.id);
                }

                row.attachmentType = message.value(QStringLiteral("attachment_type")).toString();
                const QString fileName = message.value(QStringLiteral("attachment_name")).toString();
                if (!fileName.isEmpty()) {
                    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                           + QStringLiteral("/cache/server");
                    QDir().mkpath(folder);
                    const QString saved = folder + QLatin1Char('/') + fileName;
                    if (!QFileInfo::exists(saved)) {
                        QByteArray bytes;
                        QString fileError;
                        if (remote_->getBytes(QStringLiteral("/api/media/") + fileName,
                                              session_->token(), bytes, fileError)) {
                            QFile file(saved);
                            if (file.open(QIODevice::WriteOnly))
                                file.write(bytes);
                        }
                    }
                    if (QFileInfo::exists(saved)) {
                        QFile probe(saved);
                        if (probe.open(QIODevice::ReadOnly) && probe.read(6).startsWith("GIF8")) {
                            probe.close();
                            QFile::remove(saved);
                            continue;
                        }
                        row.attachmentPath = saved;
                    }
                }
                const QJsonArray marks = message.value(QStringLiteral("reactions")).toArray();
                QStringList line;
                for (const QJsonValue &mark : marks) {
                    const QString emoji = mark.toString();
                    if (!emoji.isEmpty() && !line.contains(emoji))
                        line.append(emoji);
                }
                reactionLine_.insert(row.id, line.join(QStringLiteral(" ")));
                const QString mine = message.value(QStringLiteral("my_reaction")).toString();
                if (!mine.isEmpty())
                    reactions_.insert(row.id, mine);
                rows.push_back(row);
            }
        }
        if (!activeIsGroup_ && !activeIsFavorites_ && activePeerId_ > 0
            && (!deliveredIds.isEmpty() || !readIds.isEmpty())) {
            QJsonObject receipts;
            receipts.insert(QStringLiteral("peer_id"), activePeerId_);
            receipts.insert(QStringLiteral("delivered_ids"), deliveredIds);
            receipts.insert(QStringLiteral("read_ids"), readIds);

            QJsonObject receiptsReply;
            QString receiptsError;
            if (!remote_->post(QStringLiteral("/api/messages/receipts"),
                               receipts, session_->token(),
                               receiptsReply, receiptsError)) {
                qWarning() << "Message receipts failed:" << receiptsError;
            }
        }

        messages_->setRows(rows);
        emit likesChanged();
        return;
    }
    markThreadRead();

    if (activeIsGroup_ && activeGroupId_ > 0) {
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral(
            "SELECT gm.id, gm.sender_id, gm.body, gm.created_at, "
            "u.first_name, u.last_name, gm.is_read, gm.attachment_path, gm.attachment_type "
            "FROM group_messages gm "
            "LEFT JOIN users u ON u.id = gm.sender_id "
            "WHERE gm.group_id = ? ORDER BY gm.id ASC"));
        q.addBindValue(activeGroupId_);
        if (q.exec()) {
            while (q.next()) {
                MessageRow row;
                row.id = q.value(0).toInt();
                row.senderId = q.value(1).toInt();
                row.body = q.value(2).toString();
                row.createdAt = q.value(3).toString();
                row.mine = row.senderId == me;
                row.senderName = (q.value(4).toString() + QLatin1Char(' ') + q.value(5).toString()).trimmed();
                row.isRead = q.value(6).toInt() != 0;
                row.attachmentPath = q.value(7).toString();
                row.attachmentType = q.value(8).toString();
                rows.push_back(row);
            }
        }
        messages_->setRows(rows);
        reloadMessageLikes();
        return;
    }

    if (activeIsFavorites_) {
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral(
            "SELECT id, sender_id, body, created_at, reply_to_id, edited_at, "
            "attachment_path, attachment_type, is_read FROM messages "
            "WHERE is_deleted = 0 AND sender_id = ? AND receiver_id = ? ORDER BY id ASC"));
        q.addBindValue(me);
        q.addBindValue(me);
        if (q.exec()) {
            while (q.next()) {
                MessageRow row;
                row.id = q.value(0).toInt();
                row.senderId = q.value(1).toInt();
                row.body = q.value(2).toString();
                row.createdAt = q.value(3).toString();
                row.replyToId = q.value(4).toInt();
                row.edited = !q.value(5).toString().isEmpty();
                row.attachmentPath = q.value(6).toString();
                row.attachmentType = q.value(7).toString();
                row.isRead = q.value(8).toInt() != 0;
                row.mine = true;
                if (row.replyToId > 0)
                    row.replyPreview = previewForMessage(row.replyToId);
                rows.push_back(row);
            }
        }
        messages_->setRows(rows);
        reloadMessageLikes();
        return;
    }

    if (activePeerId_ <= 0) {
        messages_->setRows(rows);
        reloadMessageLikes();
        return;
    }

    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, sender_id, body, created_at, reply_to_id, edited_at, "
        "attachment_path, attachment_type, is_read FROM messages "
        "WHERE is_deleted = 0 AND "
        "((sender_id = :me AND receiver_id = :peer) OR "
        " (sender_id = :peer2 AND receiver_id = :me2)) "
        "ORDER BY id ASC"));
    q.bindValue(QStringLiteral(":me"), me);
    q.bindValue(QStringLiteral(":peer"), activePeerId_);
    q.bindValue(QStringLiteral(":peer2"), activePeerId_);
    q.bindValue(QStringLiteral(":me2"), me);
    if (!q.exec()) {
        setError(q.lastError().text());
        messages_->setRows(rows);
        reloadMessageLikes();
        return;
    }
    while (q.next()) {
        MessageRow row;
        row.id = q.value(0).toInt();
        row.senderId = q.value(1).toInt();
        row.body = q.value(2).toString();
        row.createdAt = q.value(3).toString();
        row.replyToId = q.value(4).toInt();
        row.edited = !q.value(5).toString().isEmpty();
        row.attachmentPath = q.value(6).toString();
        row.attachmentType = q.value(7).toString();
        row.isRead = q.value(8).toInt() != 0;
        row.mine = row.senderId == me;
        if (row.replyToId > 0)
            row.replyPreview = previewForMessage(row.replyToId);
        rows.push_back(row);
    }

    if (!prefs_ || prefs_->getBool(QStringLiteral("read_receipts"))) {
        QSqlQuery mark(db_->connection());
        mark.prepare(QStringLiteral(
            "UPDATE messages SET is_read = 1 WHERE receiver_id = ? AND sender_id = ? AND is_read = 0"));
        mark.addBindValue(me);
        mark.addBindValue(activePeerId_);
        mark.exec();
    }

    messages_->setRows(rows);
    reloadMessageLikes();
    setError(QString());
}

namespace {

bool imageExt(const QString &ext)
{
    return ext == QLatin1String("jpg") || ext == QLatin1String("jpeg")
           || ext == QLatin1String("png") || ext == QLatin1String("webp")
           || ext == QLatin1String("gif");
}

bool videoExt(const QString &ext)
{
    return ext == QLatin1String("mp4") || ext == QLatin1String("mov")
           || ext == QLatin1String("webm");
}

bool oversizedMedia(const QFileInfo &fi)
{
    const QString ext = fi.suffix().toLower();
    return (imageExt(ext) || videoExt(ext)) && fi.size() > 25LL * 1024 * 1024;
}

} // namespace

bool ChatService::sendAttachment(const QString &localPath, const QString &caption)
{
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    QString src = localPath;
    if (src.startsWith(QStringLiteral("file:///")))
        src = QUrl(src).toLocalFile();
    else if (src.startsWith(QStringLiteral("file://")))
        src = QUrl(src).toLocalFile();

    QFileInfo fi(src);
    if (!fi.exists() || !fi.isFile()) {
        setError(QStringLiteral("Файл не найден"));
        return false;
    }

    const QString ext = fi.suffix().toLower();
    static const QStringList allowed = {
        QStringLiteral("jpg"), QStringLiteral("jpeg"), QStringLiteral("png"),
        QStringLiteral("webp"), QStringLiteral("pdf"), QStringLiteral("gif"),
        QStringLiteral("mp3"), QStringLiteral("m4a"), QStringLiteral("ogg"),
        QStringLiteral("mp4"), QStringLiteral("mov"), QStringLiteral("webm"),
        QStringLiteral("txt"), QStringLiteral("zip"),
        QStringLiteral("doc"), QStringLiteral("docx")
    };
    if (!allowed.contains(ext)) {
        setError(QStringLiteral("Тип файла не поддерживается"));
        return false;
    }
    const bool asFile = oversizedMedia(fi);
    const qint64 maxBytes = (ext == QLatin1String("pdf") ? 5 : 25) * 1024 * 1024;
    if (fi.size() <= 0 || (!asFile && fi.size() > maxBytes)) {
        setError(QStringLiteral("Файл слишком большой или пустой"));
        return false;
    }
    if (remote_ && RemoteApi::active(session_)) {
        if (fi.size() > 12 * 1024 * 1024) {
            setError(QStringLiteral("Для сервера файл должен быть не больше 12 МБ"));
            return false;
        }
        QFile file(src);
        if (!file.open(QIODevice::ReadOnly)) {
            setError(QStringLiteral("Файл не читается"));
            return false;
        }
        QJsonObject payload;
        payload.insert(QStringLiteral("body"), caption.trimmed());
        payload.insert(QStringLiteral("attachment_name"), fi.fileName());
        payload.insert(QStringLiteral("attachment_base64"),
                       QString::fromLatin1(file.readAll().toBase64()));
        QString path = QStringLiteral("/api/messages");
        if (activeIsGroup_ && activeGroupId_ > 0)
            path = QStringLiteral("/api/groups/%1/messages").arg(activeGroupId_);
        else if (activePeerId_ > 0)
            payload.insert(QStringLiteral("peer_id"), activePeerId_);
        else {
            setError(QStringLiteral("Чат не открыт"));
            return false;
        }
        QJsonObject reply;
        QString netError;
        if (!remote_->post(path, payload, session_->token(), reply, netError)) {
            setError(netError);
            return false;
        }
        refreshMessages();
        refreshChats();
        setError(QString());
        emit messageSent();
        return true;
    }

    const bool isImageFile = imageExt(ext);
    const bool isAudio = (ext == QLatin1String("mp3") || ext == QLatin1String("m4a")
                          || ext == QLatin1String("ogg"));
    const bool isVideo = videoExt(ext);
    const bool keepInChat = true;
    QString stored = src;
    const QString destName = QUuid::createUuid().toString(QUuid::WithoutBraces) + QLatin1Char('.') + ext;
    if (keepInChat) {
        const QString uploads = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                + QStringLiteral("/uploads/chat");
        QDir().mkpath(uploads);
        const QString dest = uploads + QLatin1Char('/') + destName;
        if (!QFile::copy(src, dest)) {
            setError(QStringLiteral("Не удалось сохранить файл"));
            return false;
        }
        stored = dest;
    }
    if (!asFile && isImageFile && prefs_ && prefs_->getBool(QStringLiteral("gallery"))) {
        const QString gallery = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                + QStringLiteral("/gallery");
        QDir().mkpath(gallery);
        QFile::copy(src, gallery + QLatin1Char('/') + destName);
    }

    const bool isImage = isImageFile && !asFile;
    const QString type = asFile ? QStringLiteral("file")
                                : (isAudio ? QStringLiteral("audio")
                                           : (isVideo ? QStringLiteral("video")
                                                      : (isImage ? QStringLiteral("image") : QStringLiteral("file"))));
    const QString cap = caption.trimmed();
    const QString body = asFile ? fi.fileName()
                                : (isAudio ? QStringLiteral("Музыка")
                                           : (isVideo ? fi.fileName()
                                                      : (isImage ? (cap.isEmpty() ? QStringLiteral("Фото") : cap)
                                                                 : fi.fileName())));

    const int me = session_->userId();
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        if (activeGroupId_ <= 0) {
            setError(QStringLiteral("Чат не открыт"));
            return false;
        }
        if (!q.prepare(QStringLiteral(
                "INSERT INTO group_messages (group_id, sender_id, body, attachment_path, attachment_type) "
                "VALUES (?,?,?,?,?)"))) {
            setError(q.lastError().text());
            return false;
        }
        q.addBindValue(activeGroupId_);
        q.addBindValue(me);
        q.addBindValue(body);
        q.addBindValue(stored);
        q.addBindValue(type);
    } else {
        int receiver = activePeerId_;
        if (activeIsFavorites_)
            receiver = me;
        else if (receiver <= 0) {
            setError(QStringLiteral("Чат не открыт"));
            return false;
        }
        if (!q.prepare(QStringLiteral(
                "INSERT INTO messages (sender_id, receiver_id, body, reply_to_id, is_read, "
                "attachment_path, attachment_type) VALUES (?,?,?,?,0,?,?)"))) {
            setError(q.lastError().text());
            return false;
        }
        q.addBindValue(me);
        q.addBindValue(receiver);
        q.addBindValue(body);
        q.addBindValue(replyToId_ > 0 ? QVariant(replyToId_) : QVariant());
        q.addBindValue(stored);
        q.addBindValue(type);
    }
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }

    MessageRow row;
    row.id = q.lastInsertId().toInt();
    noteOutgoing(row.id, activeIsGroup_);
    row.senderId = me;
    row.body = body;
    row.createdAt = QStringLiteral("сейчас");
    row.mine = true;
    row.replyToId = replyToId_;
    row.replyPreview = replyPreview_;
    row.attachmentPath = stored;
    row.attachmentType = type;
    if (activeIsGroup_)
        row.senderName = session_->displayName();
    messages_->appendRow(row);
    clearCompose();
    if (activeIsGroup_)
        refreshGroups();
    else
        refreshChats();
    touchActivity();
    setError(QString());
    emit messageSent();
    return true;
}

bool ChatService::sendAlbum(const QVariantList &paths, const QString &caption)
{
    if (paths.size() == 1)
        return sendAttachment(paths.first().toString(), caption);
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    if (paths.isEmpty() || paths.size() > 10) {
        setError(QStringLiteral("Можно выбрать до 10"));
        return false;
    }

    QStringList stored;
    QStringList files;
    int images = 0;
    int movies = 0;
    for (const QVariant &item : paths) {
        QString src = item.toString();
        if (src.startsWith(QStringLiteral("file:///")))
            src = QUrl(src).toLocalFile();
        else if (src.startsWith(QStringLiteral("file://")))
            src = QUrl(src).toLocalFile();
        QFileInfo fi(src);
        if (!fi.exists() || !fi.isFile()) {
            setError(QStringLiteral("Файл не найден"));
            return false;
        }
        const QString ext = fi.suffix().toLower();
        const bool isImage = imageExt(ext);
        const bool isVideo = videoExt(ext);
        if (!isImage && !isVideo) {
            setError(QStringLiteral("В одном сообщении только фото и видео"));
            return false;
        }
        if (fi.size() <= 0) {
            setError(QStringLiteral("Файл слишком большой или пустой"));
            return false;
        }
        if (oversizedMedia(fi)) {
            files.push_back(src);
            continue;
        }
        const QString destName = QUuid::createUuid().toString(QUuid::WithoutBraces) + QLatin1Char('.') + ext;
        const QString uploads = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                + QStringLiteral("/uploads/chat");
        QDir().mkpath(uploads);
        const QString dest = uploads + QLatin1Char('/') + destName;
        if (!QFile::copy(src, dest)) {
            setError(QStringLiteral("Не удалось сохранить файл"));
            return false;
        }
        stored.push_back(dest);
        if (isImage)
            ++images;
        else
            ++movies;
    }

    if (stored.isEmpty()) {
        bool ok = !files.isEmpty();
        for (const QString &path : files)
            ok = sendAttachment(path, QString()) && ok;
        return ok;
    }

    QString body = caption.trimmed();
    if (body.isEmpty()) {
        if (movies == 0)
            body = images == 1 ? QStringLiteral("Фото") : QString::number(images) + QStringLiteral(" фото");
        else if (images == 0)
            body = movies == 1 ? QStringLiteral("Видео") : QString::number(movies) + QStringLiteral(" видео");
        else
            body = QString::number(images) + QStringLiteral(" фото, ") + QString::number(movies) + QStringLiteral(" видео");
    }

    const int me = session_->userId();
    const QString albumPath = stored.join(QLatin1Char('\n'));
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        if (activeGroupId_ <= 0) {
            setError(QStringLiteral("Чат не открыт"));
            return false;
        }
        if (!q.prepare(QStringLiteral(
                "INSERT INTO group_messages (group_id, sender_id, body, attachment_path, attachment_type) "
                "VALUES (?,?,?,?,?)"))) {
            setError(q.lastError().text());
            return false;
        }
        q.addBindValue(activeGroupId_);
        q.addBindValue(me);
        q.addBindValue(body);
        q.addBindValue(albumPath);
        q.addBindValue(QStringLiteral("album"));
    } else {
        int receiver = activePeerId_;
        if (activeIsFavorites_)
            receiver = me;
        else if (receiver <= 0) {
            setError(QStringLiteral("Чат не открыт"));
            return false;
        }
        if (!q.prepare(QStringLiteral(
                "INSERT INTO messages (sender_id, receiver_id, body, reply_to_id, is_read, "
                "attachment_path, attachment_type) VALUES (?,?,?,?,0,?,?)"))) {
            setError(q.lastError().text());
            return false;
        }
        q.addBindValue(me);
        q.addBindValue(receiver);
        q.addBindValue(body);
        q.addBindValue(replyToId_ > 0 ? QVariant(replyToId_) : QVariant());
        q.addBindValue(albumPath);
        q.addBindValue(QStringLiteral("album"));
    }
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }

    MessageRow row;
    row.id = q.lastInsertId().toInt();
    noteOutgoing(row.id, activeIsGroup_);
    row.senderId = me;
    row.body = body;
    row.createdAt = QStringLiteral("сейчас");
    row.mine = true;
    row.replyToId = replyToId_;
    row.replyPreview = replyPreview_;
    row.attachmentPath = albumPath;
    row.attachmentType = QStringLiteral("album");
    if (activeIsGroup_)
        row.senderName = session_->displayName();
    messages_->appendRow(row);
    clearCompose();
    if (activeIsGroup_)
        refreshGroups();
    else
        refreshChats();
    touchActivity();
    setError(QString());
    emit messageSent();
    for (const QString &path : files)
        sendAttachment(path, QString());
    return true;
}

bool ChatService::sendMessage(const QString &text)
{
    const QString body = text.trimmed();
    if (!session_->loggedIn()) {
        setError(QStringLiteral("Нет сессии"));
        return false;
    }
    if (body.isEmpty()) {
        setError(QStringLiteral("Сообщение пустое"));
        return false;
    }
    if (remote_ && RemoteApi::active(session_) && editingMessageId_ <= 0) {
        QJsonObject payload;
        payload.insert(QStringLiteral("body"), body);
        QString path = QStringLiteral("/api/messages");
        if (activeIsGroup_ && activeGroupId_ > 0) {
            path = QStringLiteral("/api/groups/%1/messages").arg(activeGroupId_);
        } else if (activePeerId_ > 0) {
            payload.insert(QStringLiteral("peer_id"), activePeerId_);
        } else {
            setError(QStringLiteral("Чат не открыт"));
            return false;
        }
        QJsonObject reply;
        QString netError;
        if (!remote_->post(path, payload, session_->token(), reply, netError)) {
            setError(netError);
            return false;
        }
        refreshMessages();
        clearCompose();
        refreshChats();
        refreshGroups();
        setError(QString());
        emit messageSent();
        return true;
    }

    if (editingMessageId_ > 0)
        return editMessage(editingMessageId_, body);

    const int me = session_->userId();

    if (activeIsGroup_ && activeGroupId_ > 0) {
        QSqlQuery q(db_->connection());
        q.prepare(QStringLiteral(
            "INSERT INTO group_messages (group_id, sender_id, body) VALUES (?,?,?)"));
        q.addBindValue(activeGroupId_);
        q.addBindValue(me);
        q.addBindValue(body);
        if (!q.exec()) {
            setError(q.lastError().text());
            return false;
        }
        MessageRow row;
        row.id = q.lastInsertId().toInt();
    noteOutgoing(row.id, activeIsGroup_);
        row.senderId = me;
        row.body = body;
        row.createdAt = QStringLiteral("сейчас");
        row.mine = true;
        row.senderName = session_->displayName();
        messages_->appendRow(row);
        refreshGroups();
        clearCompose();
        touchActivity();
        setError(QString());
        emit messageSent();
        return true;
    }

    int receiver = activePeerId_;
    if (activeIsFavorites_)
        receiver = me;
    else if (receiver <= 0) {
        setError(QStringLiteral("Чат не открыт"));
        return false;
    }

    if (!activeIsFavorites_ && prefs_) {
        const QString mePid = session_->publicId();
        const QString peerPid = activePeerPublicId_;
        if (!peerPid.isEmpty()) {
            if (prefs_->isBlocked(mePid, peerPid) || prefs_->isBlocked(peerPid, mePid)) {
                setError(QStringLiteral("Пользователь в чёрном списке"));
                return false;
            }
            const QVariantMap peerPriv = prefs_->privacyFor(peerPid);
            const QString who = peerPriv.value(QStringLiteral("who_can_write"),
                                              QStringLiteral("all")).toString();
            if (who == QLatin1String("nobody")) {
                setError(QStringLiteral("Собеседник ограничил личные сообщения"));
                return false;
            }
            if (who == QLatin1String("contacts")) {
                QSqlQuery c(db_->connection());
                c.prepare(QStringLiteral(
                    "SELECT 1 FROM contacts WHERE owner_id = ? AND contact_id = ?"));
                c.addBindValue(receiver);
                c.addBindValue(me);
                if (!c.exec() || !c.next()) {
                    setError(QStringLiteral("Писать могут только контакты собеседника"));
                    return false;
                }
            }
        }
    }

    QSqlQuery q(db_->connection());
    if (!q.prepare(QStringLiteral(
            "INSERT INTO messages (sender_id, receiver_id, body, reply_to_id, is_read) "
            "VALUES (?,?,?,?,0)"))) {
        setError(QStringLiteral("Ошибка подготовки: %1").arg(q.lastError().text()));
        return false;
    }
    q.addBindValue(me);
    q.addBindValue(receiver);
    q.addBindValue(body);
    q.addBindValue(replyToId_ > 0 ? QVariant(replyToId_) : QVariant());
    if (!q.exec()) {
        setError(QStringLiteral("Не удалось отправить: %1").arg(q.lastError().text()));
        return false;
    }

    MessageRow row;
    row.id = q.lastInsertId().toInt();
    noteOutgoing(row.id, activeIsGroup_);
    row.senderId = me;
    row.body = body;
    row.createdAt = QStringLiteral("сейчас");
    row.mine = true;
    row.replyToId = replyToId_;
    row.replyPreview = replyPreview_;
    messages_->appendRow(row);
    clearCompose();
    refreshChats();
    touchActivity();
    setError(QString());
    emit messageSent();
    return true;
}

QString ChatService::likeScope() const
{
    return activeIsGroup_ ? QStringLiteral("g") : QStringLiteral("d");
}

void ChatService::reloadMessageLikes()
{
    reactions_.clear();
    reactionLine_.clear();
    if (!session_ || !session_->loggedIn())
        return;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT message_id, reaction FROM message_likes WHERE user_id = ? AND scope = ?"));
    q.addBindValue(session_->userId());
    q.addBindValue(likeScope());
    if (!q.exec())
        return;
    while (q.next()) {
        QString mark = q.value(1).toString();
        if (mark.isEmpty())
            mark = reactionChoices().value(1);
        reactions_.insert(q.value(0).toInt(), mark);
        reactionLine_.insert(q.value(0).toInt(), mark);
    }
}

QStringList ChatService::reactionChoices() const
{
    return {
        QString::fromUtf8("👍"),
        QString::fromUtf8("❤️"),
        QString::fromUtf8("😂"),
        QString::fromUtf8("🔥"),
        QString::fromUtf8("🎉"),
        QString::fromUtf8("😮"),
        QString::fromUtf8("😢"),
        QString::fromUtf8("🙏"),
        QString::fromUtf8("👏"),
        QString::fromUtf8("😍"),
        QString::fromUtf8("🤔"),
        QString::fromUtf8("😎"),
        QString::fromUtf8("😭"),
        QString::fromUtf8("🤣"),
        QString::fromUtf8("👀"),
        QString::fromUtf8("💯"),
        QString::fromUtf8("✨"),
        QString::fromUtf8("😡"),
        QString::fromUtf8("😴"),
        QString::fromUtf8("🥳")
    };
}

void ChatService::setMessageReaction(int messageId, const QString &emoji)
{
    const QString mark = emoji.trimmed();
    if (messageId <= 0 || mark.isEmpty() || !session_ || !session_->loggedIn())
        return;
    if (remote_ && RemoteApi::active(session_)) {
        const bool remove = reactions_.value(messageId) == mark;
        QJsonObject body;
        body.insert(QStringLiteral("message_id"), messageId);
        body.insert(QStringLiteral("scope"), activeIsGroup_ ? QStringLiteral("g") : QStringLiteral("d"));
        body.insert(QStringLiteral("emoji"), remove ? QString() : mark);
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/reactions"), body, session_->token(), reply, netError)) {
            setError(netError);
            return;
        }
        refreshMessages();
        return;
    }
    QSqlQuery q(db_->connection());
    if (reactions_.value(messageId) == mark) {
        q.prepare(QStringLiteral(
            "DELETE FROM message_likes WHERE scope = ? AND message_id = ? AND user_id = ?"));
        q.addBindValue(likeScope());
        q.addBindValue(messageId);
        q.addBindValue(session_->userId());
        if (!q.exec())
            return;
        reactions_.remove(messageId);
        reactionLine_.remove(messageId);
    } else {
        q.prepare(QStringLiteral(
            "INSERT INTO message_likes (scope, message_id, user_id, reaction) VALUES (?,?,?,?) "
            "ON CONFLICT(scope, message_id, user_id) DO UPDATE SET reaction = excluded.reaction"));
        q.addBindValue(likeScope());
        q.addBindValue(messageId);
        q.addBindValue(session_->userId());
        q.addBindValue(mark);
        if (!q.exec())
            return;
        reactions_.insert(messageId, mark);
        reactionLine_.insert(messageId, mark);
    }
    emit likesChanged();
}

QString ChatService::myReaction(int messageId) const
{
    return reactions_.value(messageId);
}

void ChatService::toggleMessageLike(int messageId)
{
    setMessageReaction(messageId, reactionChoices().value(1));
}

QString ChatService::messageReaction(int messageId) const
{
    const QString line = reactionLine_.value(messageId);
    return line.isEmpty() ? reactions_.value(messageId) : line;
}

bool ChatService::messageLiked(int messageId) const
{
    return reactions_.contains(messageId) || !reactionLine_.value(messageId).isEmpty();
}

void ChatService::togglePin(int peerId)
{
    if (!session_->loggedIn() || peerId <= 0)
        return;
    const int me = session_->userId();
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("SELECT pinned FROM chats WHERE owner_id = ? AND peer_id = ?"));
    q.addBindValue(me);
    q.addBindValue(peerId);
    int pinned = 0;
    if (q.exec() && q.next())
        pinned = q.value(0).toInt() ? 0 : 1;
    else
        pinned = 1;
    QSqlQuery up(db_->connection());
    up.prepare(QStringLiteral(
        "INSERT INTO chats (owner_id, peer_id, pinned) VALUES (?,?,?) "
        "ON CONFLICT(owner_id, peer_id) DO UPDATE SET pinned = excluded.pinned"));
    up.addBindValue(me);
    up.addBindValue(peerId);
    up.addBindValue(pinned);
    up.exec();
    refreshChats();
}

int ChatService::createGroup(const QString &title, const QString &about, const QString &avatarUrl,
                            const QVariantList &memberIds)
{
    const QString name = title.trimmed();
    if (!session_->loggedIn() || name.isEmpty()) {
        setError(QStringLiteral("Введите название группы"));
        return 0;
    }
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject payload;
        payload.insert(QStringLiteral("title"), name);
        payload.insert(QStringLiteral("about"), about.trimmed());
        QJsonObject reply;
        QString netError;
        if (!remote_->post(QStringLiteral("/api/groups"), payload, session_->token(), reply, netError)) {
            setError(netError);
            return 0;
        }
        const int gid = reply.value(QStringLiteral("group")).toObject().value(QStringLiteral("id")).toInt();
        refreshGroups();
        setError(QString());
        return gid;
    }
    QString localAvatar = avatarUrl.trimmed();
    if (localAvatar.startsWith(QLatin1String("file:")))
        localAvatar = QUrl(localAvatar).toLocalFile();
    if (!localAvatar.isEmpty()) {
        const AvatarGateResult gate = checkAvatarFile(localAvatar);
        if (!gate.ok) {
            setError(gate.reason.isEmpty()
                         ? QStringLiteral("Фото не прошло автоматическую проверку")
                         : gate.reason);
            return 0;
        }
    }
    QSqlQuery ins(db_->connection());
    ins.prepare(QStringLiteral(
        "INSERT INTO groups_ (title, seed, owner_id, about) VALUES (?,?,?,?)"));
    ins.addBindValue(name);
    ins.addBindValue(session_->userId());
    ins.addBindValue(session_->userId());
    ins.addBindValue(about.trimmed());
    if (!ins.exec()) {
        setError(QStringLiteral("Не удалось создать группу"));
        return 0;
    }
    const int gid = ins.lastInsertId().toInt();

    if (!localAvatar.isEmpty() && QFileInfo::exists(localAvatar)) {
        const QString ext = QFileInfo(localAvatar).suffix().toLower();
        if (ext == QLatin1String("png") || ext == QLatin1String("jpg")
            || ext == QLatin1String("jpeg") || ext == QLatin1String("webp")) {
            const QString useExt = ext == QLatin1String("jpeg") ? QStringLiteral("jpg") : ext;
            QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                     + QStringLiteral("/avatars"));
            dir.mkpath(QStringLiteral("."));
            const QString dest = dir.filePath(QStringLiteral("group-%1.%2").arg(gid).arg(useExt));
            QFile::remove(dest);
            if (QFile::copy(localAvatar, dest)) {
                QSqlQuery av(db_->connection());
                av.prepare(QStringLiteral("UPDATE groups_ SET avatar_path = ? WHERE id = ?"));
                av.addBindValue(dest);
                av.addBindValue(gid);
                av.exec();
            }
        }
    }

    QSqlQuery mem(db_->connection());
    mem.prepare(QStringLiteral(
        "INSERT OR IGNORE INTO group_members (group_id, user_id) VALUES (?,?)"));
    mem.addBindValue(gid);
    mem.addBindValue(session_->userId());
    mem.exec();
    for (const QVariant &item : memberIds) {
        const int uid = item.toInt();
        if (uid <= 0 || uid == session_->userId())
            continue;
        mem.bindValue(0, gid);
        mem.bindValue(1, uid);
        mem.exec();
    }
    refreshGroups();
    openGroup(gid, name);
    return gid;
}

bool ChatService::updateGroup(const QString &title, const QString &about)
{
    if (!session_ || !session_->loggedIn() || !activeIsGroup_ || activeGroupId_ <= 0)
        return false;
    const QString name = title.trimmed();
    if (name.isEmpty()) {
        setError(QStringLiteral("Введите название группы"));
        return false;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral("UPDATE groups_ SET title = ?, about = ? WHERE id = ?"));
    q.addBindValue(name);
    q.addBindValue(about.trimmed());
    q.addBindValue(activeGroupId_);
    if (!q.exec()) {
        setError(QStringLiteral("Не удалось сохранить группу"));
        return false;
    }
    activePeerName_ = name;
    emit activePeerChanged();
    refreshGroups();
    return true;
}

bool ChatService::setGroupAvatar(const QString &avatarUrl)
{
    if (!session_ || !session_->loggedIn() || !activeIsGroup_ || activeGroupId_ <= 0)
        return false;
    QString local = avatarUrl.trimmed();
    if (local.startsWith(QLatin1String("file:")))
        local = QUrl(local).toLocalFile();
    QString dest;
    if (!local.isEmpty()) {
        const AvatarGateResult gate = checkAvatarFile(local);
        if (!gate.ok) {
            setError(gate.reason.isEmpty()
                         ? QStringLiteral("Фото не прошло автоматическую проверку")
                         : gate.reason);
            return false;
        }
        if (!QFileInfo::exists(local)) {
            setError(QStringLiteral("Фото не найдено"));
            return false;
        }
        const QString ext = QFileInfo(local).suffix().toLower();
        if (ext != QLatin1String("png") && ext != QLatin1String("jpg")
            && ext != QLatin1String("jpeg") && ext != QLatin1String("webp")) {
            setError(QStringLiteral("Нужна картинка png, jpg или webp"));
            return false;
        }
        const QString useExt = ext == QLatin1String("jpeg") ? QStringLiteral("jpg") : ext;
        QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                 + QStringLiteral("/avatars"));
        dir.mkpath(QStringLiteral("."));
        dest = dir.filePath(QStringLiteral("group-%1.%2").arg(activeGroupId_).arg(useExt));
        QFile::remove(dest);
        if (!QFile::copy(local, dest)) {
            setError(QStringLiteral("Не удалось сохранить фото"));
            return false;
        }
    }
    QSqlQuery av(db_->connection());
    av.prepare(QStringLiteral("UPDATE groups_ SET avatar_path = ? WHERE id = ?"));
    av.addBindValue(dest);
    av.addBindValue(activeGroupId_);
    if (!av.exec()) {
        setError(QStringLiteral("Не удалось сохранить фото"));
        return false;
    }
    emit activePeerChanged();
    refreshGroups();
    return true;
}

QVariantList ChatService::listInviteCandidates() const
{
    QVariantList out;
    if (!session_ || !session_->loggedIn() || !activeIsGroup_ || activeGroupId_ <= 0)
        return out;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/groups/%1/candidates").arg(activeGroupId_);
        if (!remote_->get(path, session_->token(), reply, netError))
            return out;
        const QJsonArray people = reply.value(QStringLiteral("users")).toArray();
        for (const QJsonValue &item : people) {
            const QJsonObject user = item.toObject();
            QVariantMap row;
            row.insert(QStringLiteral("userId"), user.value(QStringLiteral("id")).toInt());
            row.insert(QStringLiteral("displayName"), user.value(QStringLiteral("display_name")).toString());
            row.insert(QStringLiteral("publicId"), user.value(QStringLiteral("public_id")).toString());
            out.append(row);
        }
        return out;
    }
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT id, first_name, last_name, public_id, avatar_path, last_active_at FROM users "
        "WHERE id != ? AND role != 'contact' "
        "AND id NOT IN (SELECT user_id FROM group_members WHERE group_id = ?) "
        "ORDER BY first_name, last_name LIMIT 40"));
    q.addBindValue(session_->userId());
    q.addBindValue(activeGroupId_);
    if (!q.exec())
        return out;
    while (q.next()) {
        const QString publicId = q.value(3).toString();
        const bool hide = prefs_
                          && prefs_->privacyFor(publicId).value(QStringLiteral("hide_last_seen")).toBool();
        out.append(personRow(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                             publicId, q.value(4).toString(), q.value(5).toString(), hide));
    }
    return out;
}

bool ChatService::joinGroup(const QString &code)
{
    const QString compact = code.trimmed().toUpper().remove(QLatin1Char(' ')).remove(QLatin1Char('-'));
    if (!session_ || !session_->loggedIn() || compact.size() < 4) {
        setError(QStringLiteral("Введите код группы"));
        return false;
    }
    if (!(remote_ && RemoteApi::active(session_))) {
        setError(QStringLiteral("Код группы работает, когда есть связь с сервером"));
        return false;
    }
    QJsonObject payload;
    payload.insert(QStringLiteral("code"), compact);
    QJsonObject reply;
    QString netError;
    if (!remote_->post(QStringLiteral("/api/groups/join"), payload, session_->token(), reply, netError)) {
        setError(netError);
        return false;
    }
    refreshGroups();
    const QJsonObject group = reply.value(QStringLiteral("group")).toObject();
    openGroup(group.value(QStringLiteral("id")).toInt(), group.value(QStringLiteral("title")).toString());
    setError(QString());
    return true;
}

int ChatService::inviteGroupMembers(const QVariantList &memberIds)
{
    if (!session_ || !session_->loggedIn() || !activeIsGroup_ || activeGroupId_ <= 0)
        return 0;
    if (remote_ && RemoteApi::active(session_)) {
        QJsonArray ids;
        for (const QVariant &item : memberIds) {
            const int uid = item.toInt();
            if (uid > 0 && uid != session_->userId())
                ids.append(uid);
        }
        QJsonObject payload;
        payload.insert(QStringLiteral("user_ids"), ids);
        QJsonObject reply;
        QString netError;
        const QString path = QStringLiteral("/api/groups/%1/members").arg(activeGroupId_);
        if (!remote_->post(path, payload, session_->token(), reply, netError)) {
            setError(netError);
            return 0;
        }
        const int added = reply.value(QStringLiteral("members")).toArray().size();
        refreshGroups();
        return added;
    }
    QSqlQuery mem(db_->connection());
    mem.prepare(QStringLiteral(
        "INSERT OR IGNORE INTO group_members (group_id, user_id) VALUES (?,?)"));
    int added = 0;
    for (const QVariant &item : memberIds) {
        const int uid = item.toInt();
        if (uid <= 0 || uid == session_->userId())
            continue;
        mem.bindValue(0, activeGroupId_);
        mem.bindValue(1, uid);
        if (mem.exec() && mem.numRowsAffected() > 0)
            ++added;
    }
    QSqlQuery count(db_->connection());
    count.prepare(QStringLiteral("SELECT COUNT(*) FROM group_members WHERE group_id = ?"));
    count.addBindValue(activeGroupId_);
    if (count.exec() && count.next())
        activeGroupMembers_ = count.value(0).toInt();
    emit activePeerChanged();
    refreshGroups();
    return added;
}

QVariantList ChatService::sharedWithPeer(const QString &kind) const
{
    QVariantList out;
    if (!session_->loggedIn() || activeIsFavorites_)
        return out;
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        q.prepare(QStringLiteral(
            "SELECT id, body, '', '' FROM group_messages WHERE group_id = ? "
            "ORDER BY id DESC LIMIT 120"));
        q.addBindValue(activeGroupId_);
    } else if (activePeerId_ > 0) {
        q.prepare(QStringLiteral(
            "SELECT id, body, attachment_type, attachment_path FROM messages "
            "WHERE is_deleted = 0 AND "
            "((sender_id = ? AND receiver_id = ?) OR (sender_id = ? AND receiver_id = ?)) "
            "ORDER BY id DESC LIMIT 120"));
        q.addBindValue(session_->userId());
        q.addBindValue(activePeerId_);
        q.addBindValue(activePeerId_);
        q.addBindValue(session_->userId());
    } else {
        return out;
    }
    if (!q.exec())
        return out;
    while (q.next()) {
        const QString body = q.value(1).toString();
        const QString att = q.value(2).toString();
        const QString path = q.value(3).toString();
        const bool isLink = body.contains(QStringLiteral("http://"))
                            || body.contains(QStringLiteral("https://"));
        const bool isVoice = att == QLatin1String("voice");
        const bool isMusic = att == QLatin1String("audio");
        const bool isPhoto = att == QLatin1String("image");
        const bool want = (kind == QLatin1String("links") && isLink)
                          || (kind == QLatin1String("voice") && isVoice)
                          || (kind == QLatin1String("music") && isMusic)
                          || (kind == QLatin1String("media") && (isPhoto || att == QLatin1String("file")));
        if (!want)
            continue;
        QVariantMap row;
        row.insert(QStringLiteral("id"), q.value(0).toInt());
        row.insert(QStringLiteral("text"), body);
        row.insert(QStringLiteral("path"), path);
        row.insert(QStringLiteral("kind"), att);
        out.push_back(row);
        if (out.size() >= 40)
            break;
    }
    return out;
}

void ChatService::requestChatSearch()
{
    emit chatSearchRequested();
}

QString ChatService::threadKey() const
{
    if (activeIsGroup_)
        return QStringLiteral("g%1").arg(activeGroupId_);
    return QStringLiteral("d%1").arg(activePeerId_);
}

void ChatService::setTyping(bool on)
{
    if (!session_ || !session_->loggedIn() || activeIsFavorites_ || activePeerId_ <= 0 && !activeIsGroup_)
        return;
    QSqlQuery q(db_->connection());
    if (!on) {
        q.prepare(QStringLiteral("DELETE FROM typing WHERE user_id = ? AND peer_key = ?"));
        q.addBindValue(session_->userId());
        q.addBindValue(threadKey());
        q.exec();
        return;
    }
    q.prepare(QStringLiteral(
        "INSERT INTO typing (user_id, peer_key, updated_at) VALUES (?,?,datetime('now')) "
        "ON CONFLICT(user_id, peer_key) DO UPDATE SET updated_at = datetime('now')"));
    q.addBindValue(session_->userId());
    q.addBindValue(threadKey());
    q.exec();
}

bool ChatService::peerIsTyping() const
{
    if (!session_ || !session_->loggedIn() || activeIsFavorites_)
        return false;
    if (!activeIsGroup_ && activePeerId_ <= 0)
        return false;
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "SELECT 1 FROM typing WHERE peer_key = ? AND user_id != ? "
        "AND datetime(updated_at) > datetime('now', '-6 seconds') LIMIT 1"));
    q.addBindValue(threadKey());
    q.addBindValue(session_->userId());
    return q.exec() && q.next();
}

void ChatService::touchActivity()
{
    if (!session_ || !session_->loggedIn())
        return;
    QSqlQuery t(db_->connection());
    t.prepare(QStringLiteral("UPDATE users SET last_active_at = datetime('now') WHERE id = ?"));
    t.addBindValue(session_->userId());
    t.exec();
}

namespace {

QByteArray wavHeader(quint32 dataBytes)
{
    QByteArray h;
    auto le32 = [&](quint32 v) {
        h.append(char(v & 255));
        h.append(char((v >> 8) & 255));
        h.append(char((v >> 16) & 255));
        h.append(char((v >> 24) & 255));
    };
    auto le16 = [&](quint16 v) {
        h.append(char(v & 255));
        h.append(char((v >> 8) & 255));
    };
    h.append("RIFF");
    le32(36 + dataBytes);
    h.append("WAVEfmt ");
    le32(16);
    le16(1);
    le16(1);
    le32(16000);
    le32(16000 * 2);
    le16(2);
    le16(16);
    h.append("data");
    le32(dataBytes);
    return h;
}

} // namespace

bool ChatService::startVoice()
{
    if (recording_)
        return true;
    if (activeIsGroup_) {
        setError(QStringLiteral("Голосовые доступны в личном чате"));
        return false;
    }
    if (!session_ || !session_->loggedIn()
        || (!activeIsFavorites_ && activePeerId_ <= 0)) {
        setError(QStringLiteral("Чат не открыт"));
        return false;
    }
    stopVoicePlayback();
    const QAudioDevice device = QMediaDevices::defaultAudioInput();
    if (device.isNull()) {
        setError(QStringLiteral("Микрофон не найден"));
        return false;
    }
    QAudioFormat fmt;
    fmt.setSampleRate(16000);
    fmt.setChannelCount(1);
    fmt.setSampleFormat(QAudioFormat::Int16);
    if (!device.isFormatSupported(fmt)) {
        setError(QStringLiteral("Микрофон не поддерживает запись"));
        return false;
    }
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                        + QStringLiteral("/uploads/voice");
    QDir().mkpath(dir);
    const QString path = dir + QLatin1Char('/')
                         + QUuid::createUuid().toString(QUuid::WithoutBraces) + QStringLiteral(".wav");
    auto *file = new QFile(path, this);
    if (!file->open(QIODevice::WriteOnly)) {
        delete file;
        setError(QStringLiteral("Не удалось начать запись"));
        return false;
    }
    file->write(wavHeader(0));
    auto *mic = new QAudioSource(device, fmt, this);
    QIODevice *io = mic->start();
    if (!io) {
        file->close();
        file->remove();
        delete file;
        delete mic;
        setError(QStringLiteral("Не удалось начать запись"));
        return false;
    }
    mic_ = mic;
    micIo_ = io;
    wavFile_ = file;
    recording_ = true;
    connect(io, &QIODevice::readyRead, this, [this]() {
        if (!recording_ || !wavFile_ || !wavFile_->isOpen() || !micIo_)
            return;
        const QByteArray bytes = micIo_->readAll();
        wavFile_->write(bytes);
        const int n = bytes.size() / int(sizeof(qint16));
        if (n < 8)
            return;
        const auto *samples = reinterpret_cast<const qint16 *>(bytes.constData());
        double acc = 0;
        int used = 0;
        for (int i = 0; i < n; i += 8) {
            const double v = samples[i] / 32768.0;
            acc += v * v;
            ++used;
        }
        voiceLevel_ = qBound(0.0, qSqrt(acc / qMax(1, used)) * 7.0, 1.0);
    });
    voiceStartedMs_ = QDateTime::currentMSecsSinceEpoch();
    voiceMs_ = 0;
    voiceLevel_ = 0;
    voiceTimer_->start();
    emit recordingChanged();
    emit voiceTick();
    setError(QString());
    return true;
}

bool ChatService::stopVoice()
{
    return finishVoice(true);
}

void ChatService::cancelVoice()
{
    finishVoice(false);
}

bool ChatService::finishVoice(bool send)
{
    if (!recording_)
        return false;
    recording_ = false;
    if (micIo_)
        QObject::disconnect(micIo_, nullptr, this, nullptr);
    if (micIo_ && wavFile_ && wavFile_->isOpen()) {
        const QByteArray tail = micIo_->readAll();
        if (!tail.isEmpty())
            wavFile_->write(tail);
        wavFile_->flush();
    }
    if (mic_) {
        mic_->stop();
        mic_->deleteLater();
        mic_ = nullptr;
    }
    micIo_ = nullptr;
    QString path;
    qint64 dataBytes = 0;
    if (wavFile_) {
        path = wavFile_->fileName();
        if (wavFile_->isOpen()) {
            dataBytes = qMax<qint64>(0, wavFile_->size() - 44);
            wavFile_->seek(0);
            wavFile_->write(wavHeader(quint32(dataBytes)));
            wavFile_->close();
        }
        wavFile_->deleteLater();
        wavFile_ = nullptr;
    }
    recording_ = false;
    voiceTimer_->stop();
    const int spokenMs = voiceMs_;
    voiceMs_ = 0;
    voiceLevel_ = 0;
    emit recordingChanged();
    emit voiceTick();
    if (!send || dataBytes < 1600) {
        QFile::remove(path);
        if (send)
            setError(QStringLiteral("Запись слишком короткая"));
        return false;
    }
    if (!session_ || (!activeIsGroup_ && !activeIsFavorites_ && activePeerId_ <= 0)) {
        QFile::remove(path);
        return false;
    }
    const int me = session_->userId();
    const int secs = qMax(1, spokenMs / 1000);
    const QString label = QStringLiteral("%1:%2")
                              .arg(secs / 60)
                              .arg(secs % 60, 2, 10, QLatin1Char('0'));
    QSqlQuery q(db_->connection());
    if (activeIsGroup_) {
        q.prepare(QStringLiteral(
            "INSERT INTO group_messages (group_id, sender_id, body, attachment_path, attachment_type) "
            "VALUES (?,?,?,?,?)"));
        q.addBindValue(activeGroupId_);
        q.addBindValue(me);
        q.addBindValue(label);
        q.addBindValue(path);
        q.addBindValue(QStringLiteral("voice"));
    } else {
        q.prepare(QStringLiteral(
            "INSERT INTO messages (sender_id, receiver_id, body, is_read, attachment_path, attachment_type) "
            "VALUES (?,?,?,0,?,?)"));
        q.addBindValue(me);
        q.addBindValue(activeIsFavorites_ ? me : activePeerId_);
        q.addBindValue(label);
        q.addBindValue(path);
        q.addBindValue(QStringLiteral("voice"));
    }
    if (!q.exec()) {
        setError(q.lastError().text());
        return false;
    }
    MessageRow row;
    row.id = q.lastInsertId().toInt();
    noteOutgoing(row.id, activeIsGroup_);
    row.senderId = me;
    row.body = label;
    row.createdAt = QStringLiteral("сейчас");
    row.mine = true;
    row.attachmentPath = path;
    row.attachmentType = QStringLiteral("voice");
    if (activeIsGroup_)
        row.senderName = session_->displayName();
    messages_->appendRow(row);
    if (activeIsGroup_)
        refreshGroups();
    else
        refreshChats();
    touchActivity();
    setError(QString());
    emit messageSent();
    return true;
}

void ChatService::clearVideoFrame()
{
    if (videoFrame_.isNull())
        return;
    videoFrame_ = QImage();
    emit videoFrameChanged();
}

void ChatService::stopVoicePlayback()
{
    clearVideoFrame();
    if (playClock_)
        playClock_->stop();
    if (voiceSink_) {
        voiceSink_->stop();
        voiceSink_->deleteLater();
        voiceSink_ = nullptr;
    }
    if (voicePlayBuf_) {
        voicePlayBuf_->close();
        voicePlayBuf_->deleteLater();
        voicePlayBuf_ = nullptr;
    }
}

void ChatService::playWav(const QString &shownPath, const QString &localPath, qreal ratio)
{
    QFile file(localPath);
    if (!file.open(QIODevice::ReadOnly)) {
        setError(QStringLiteral("Не удалось открыть запись"));
        return;
    }
    const QByteArray all = file.readAll();
    const int dataAt = all.indexOf("data");
    if (dataAt < 0 || dataAt + 8 >= all.size()) {
        setError(QStringLiteral("Запись повреждена"));
        return;
    }
    const quint32 chunk = qFromLittleEndian<quint32>(
        reinterpret_cast<const uchar *>(all.constData() + dataAt + 4));
    const int pcmStart = dataAt + 8;
    int pcmSize = qMin(int(chunk), all.size() - pcmStart);
    pcmSize -= pcmSize % 2;
    if (pcmSize < 1600) {
        setError(QStringLiteral("Запись слишком короткая"));
        return;
    }
    const QByteArray pcm = all.mid(pcmStart, pcmSize);
    ratio = qBound(0.0, ratio, 0.98);
    int offset = int(ratio * pcm.size());
    offset -= offset % 2;

    if (player_)
        player_->stop();
    stopVoicePlayback();

    voicePlayBuf_ = new QBuffer(this);
    voicePlayBuf_->setData(pcm.mid(offset));
    voicePlayBuf_->open(QIODevice::ReadOnly);

    QAudioFormat fmt;
    fmt.setSampleRate(16000);
    fmt.setChannelCount(1);
    fmt.setSampleFormat(QAudioFormat::Int16);
    const QAudioDevice device = QMediaDevices::defaultAudioOutput();
    if (device.isNull() || !device.isFormatSupported(fmt)) {
        setError(QStringLiteral("Динамик не поддерживает запись"));
        stopVoicePlayback();
        return;
    }
    voiceSink_ = new QAudioSink(device, fmt, this);
    voiceSink_->setVolume(1.0);
    QAudioSink *sink = voiceSink_;
    connect(sink, &QAudioSink::stateChanged, this, [this, sink](QAudio::State state) {
        if (sink != voiceSink_ || state != QAudio::IdleState || !voicePlayBuf_
            || voicePlayBuf_->bytesAvailable() > 0)
            return;
        playing_ = false;
        playMs_ = 0;
        playingPath_.clear();
        if (playClock_)
            playClock_->stop();
        emit playbackChanged();
    });
    voiceSink_->start(voicePlayBuf_);
    if (voiceSink_->error() != QAudio::NoError) {
        setError(QStringLiteral("Не удалось воспроизвести"));
        stopVoicePlayback();
        playing_ = false;
        playingPath_.clear();
        emit playbackChanged();
        return;
    }

    playOriginMs_ = int(qint64(offset) * 1000 / 32000);
    playDurMs_ = int(qint64(pcm.size()) * 1000 / 32000);
    playMs_ = playOriginMs_;
    playingPath_ = shownPath;
    playing_ = true;
    if (!playClock_) {
        playClock_ = new QTimer(this);
        playClock_->setInterval(40);
        connect(playClock_, &QTimer::timeout, this, [this]() {
            if (!playing_ || !voiceSink_)
                return;
            playMs_ = playOriginMs_ + int(voiceSink_->processedUSecs() / 1000);
            if (playDurMs_ > 0)
                playMs_ = qMin(playMs_, playDurMs_);
            emit playbackChanged();
        });
    }
    playClock_->start();
    setError(QString());
    emit playbackChanged();
}

void ChatService::ensurePlayer()
{
    if (player_)
        return;
    audioOut_ = new QAudioOutput(this);
    audioOut_->setVolume(1.0);
    player_ = new QMediaPlayer(this);
    player_->setAudioOutput(audioOut_);
    videoSink_ = new QVideoSink(this);
    player_->setVideoSink(videoSink_);
    connect(videoSink_, &QVideoSink::videoFrameChanged, this, [this](const QVideoFrame &frame) {
        QImage img = frame.toImage();
        if (img.isNull())
            return;
        if (img.width() > 1280 || img.height() > 1280)
            img = img.scaled(1280, 1280, Qt::KeepAspectRatio, Qt::FastTransformation);
        QMetaObject::invokeMethod(this, [this, img = std::move(img)]() mutable {
            videoFrame_ = std::move(img);
            emit videoFrameChanged();
        }, Qt::QueuedConnection);
    });
    connect(player_, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &text) {
        setError(text.isEmpty() ? QStringLiteral("Не удалось показать видео") : text);
    });
    connect(player_, &QMediaPlayer::positionChanged, this, [this](qint64 pos) {
        playMs_ = int(pos);
        emit playbackChanged();
    });
    connect(player_, &QMediaPlayer::durationChanged, this, [this](qint64 dur) {
        playDurMs_ = int(dur);
        if (pendingSeek_ >= 0 && dur > 0) {
            player_->setPosition(int(qBound(0.0, pendingSeek_, 1.0) * dur));
            pendingSeek_ = -1;
        }
        emit playbackChanged();
    });
    connect(player_, &QMediaPlayer::playbackStateChanged, this, [this](QMediaPlayer::PlaybackState state) {
        playing_ = state == QMediaPlayer::PlayingState;
        emit playbackChanged();
    });
    connect(player_, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus status) {
        if (status != QMediaPlayer::EndOfMedia)
            return;
        playing_ = false;
        playMs_ = 0;
        playingPath_.clear();
        pendingSeek_ = -1;
        emit playbackChanged();
    });
}

QString ChatService::localMediaPath(const QString &path) const
{
    if (path.startsWith(QStringLiteral("file:")))
        return QUrl(path).toLocalFile();
    return path;
}

void ChatService::playFile(const QString &path)
{
    const QString local = localMediaPath(path);
    if (local.isEmpty() || !QFileInfo::exists(local)) {
        setError(QStringLiteral("Запись не найдена"));
        return;
    }
    ensurePlayer();
    const bool wav = local.endsWith(QStringLiteral(".wav"), Qt::CaseInsensitive);
    if (wav) {
        playWav(path, local, 0);
        return;
    }
    stopVoicePlayback();
    playingPath_ = path;
    playMs_ = 0;
    player_->setSource(QUrl::fromLocalFile(local));
    player_->play();
    emit playbackChanged();
}

void ChatService::togglePlay(const QString &path)
{
    const QString local = localMediaPath(path);
    if (local.isEmpty() || !QFileInfo::exists(local)) {
        setError(QStringLiteral("Запись не найдена"));
        return;
    }
    ensurePlayer();
    if (playingPath_ == path && local.endsWith(QStringLiteral(".wav"), Qt::CaseInsensitive) && voiceSink_) {
        if (playing_) {
            voiceSink_->suspend();
            playing_ = false;
            if (playClock_)
                playClock_->stop();
        } else {
            voiceSink_->resume();
            playing_ = true;
            if (playClock_)
                playClock_->start();
        }
        emit playbackChanged();
        return;
    }
    if (playingPath_ == path) {
        if (playing_)
            player_->pause();
        else
            player_->play();
        return;
    }
    playFile(path);
}

void ChatService::seekPlay(const QString &path, qreal ratio)
{
    const QString local = localMediaPath(path);
    if (local.isEmpty() || !QFileInfo::exists(local)) {
        setError(QStringLiteral("Запись не найдена"));
        return;
    }
    ratio = qBound(0.0, ratio, 1.0);
    if (local.endsWith(QStringLiteral(".wav"), Qt::CaseInsensitive)) {
        playWav(path, local, ratio);
        return;
    }
    if (playingPath_ != path) {
        pendingSeek_ = ratio;
        playFile(path);
        return;
    }
    ensurePlayer();
    const int dur = playDurMs_ > 0 ? playDurMs_ : voiceFileMs(local);
    if (dur <= 0) {
        pendingSeek_ = ratio;
        return;
    }
    pendingSeek_ = -1;
    player_->setPosition(int(ratio * dur));
    if (!playing_)
        player_->play();
}

int ChatService::voiceFileMs(const QString &path) const
{
    const QFileInfo fi(localMediaPath(path));
    if (!fi.exists())
        return 0;
    const qint64 data = qMax<qint64>(0, fi.size() - 44);
    return int(data * 1000 / 32000);
}

QString ChatService::fileBytes(const QString &path) const
{
    const QFileInfo fi(localMediaPath(path));
    if (!fi.exists())
        return {};
    const qint64 bytes = fi.size();
    if (bytes <= 0)
        return {};
    if (bytes < 1024)
        return QStringLiteral("%1 Б").arg(bytes);
    if (bytes < 1024 * 1024)
        return QStringLiteral("%1 КБ").arg(QString::number(bytes / 1024.0, 'f', 1));
    return QStringLiteral("%1 МБ").arg(QString::number(bytes / (1024.0 * 1024.0), 'f', 1));
}

void ChatService::recordCall(int peerId, const QString &body, bool video)
{
    if (!session_ || !session_->loggedIn() || peerId <= 0 || body.trimmed().isEmpty())
        return;
    const int me = session_->userId();
    QSqlQuery q(db_->connection());
    q.prepare(QStringLiteral(
        "INSERT INTO messages (sender_id, receiver_id, body, is_read, attachment_type) "
        "VALUES (?,?,?,1,?)"));
    q.addBindValue(me);
    q.addBindValue(peerId);
    q.addBindValue(body.trimmed());
    q.addBindValue(video ? QStringLiteral("video_call") : QStringLiteral("call"));
    if (!q.exec())
        return;
    if (activePeerId_ == peerId && !activeIsGroup_ && !activeIsFavorites_) {
        MessageRow row;
        row.id = q.lastInsertId().toInt();
    noteOutgoing(row.id, activeIsGroup_);
        row.senderId = me;
        row.body = body.trimmed();
        row.createdAt = QStringLiteral("сейчас");
        row.mine = true;
        row.attachmentType = video ? QStringLiteral("video_call") : QStringLiteral("call");
        messages_->appendRow(row);
    }
    refreshChats();
}
