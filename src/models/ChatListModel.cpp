#include "models/ChatListModel.hpp"

#include <QVariantMap>

ChatListModel::ChatListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

QVariantMap ChatListModel::get(int row) const
{
    QVariantMap map;
    if (row < 0 || row >= rows_.size())
        return map;
    const ChatRow &r = rows_.at(row);
    map.insert(QStringLiteral("peerId"), r.peerId);
    map.insert(QStringLiteral("title"), r.title);
    map.insert(QStringLiteral("lastMessage"), r.lastMessage);
    map.insert(QStringLiteral("lastAt"), r.lastAt);
    map.insert(QStringLiteral("unread"), r.unread);
    map.insert(QStringLiteral("pinned"), r.pinned);
    map.insert(QStringLiteral("favorites"), r.favorites);
    map.insert(QStringLiteral("tag"), r.tag);
    return map;
}

int ChatListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : rows_.size();
}

QVariant ChatListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= rows_.size())
        return {};
    const ChatRow &row = rows_.at(index.row());
    switch (role) {
    case PeerIdRole: return row.peerId;
    case PublicIdRole: return row.publicId;
    case TitleRole: return row.title;
    case LastMessageRole: return row.lastMessage;
    case LastAtRole: return row.lastAt;
    case UnreadRole: return row.unread;
    case PinnedRole: return row.pinned;
    case FavoritesRole: return row.favorites;
    case TagRole: return row.tag;
    case AvatarUrlRole: return row.avatarUrl;
    case SeedRole: return row.seed;
    case LastMineRole: return row.lastMine;
    case LastReadRole: return row.lastRead;
    case LastIdRole: return row.lastId;
    default: return {};
    }
}

QHash<int, QByteArray> ChatListModel::roleNames() const
{
    return {
        {PeerIdRole, "peerId"},
        {PublicIdRole, "publicId"},
        {TitleRole, "title"},
        {LastMessageRole, "lastMessage"},
        {LastAtRole, "lastAt"},
        {UnreadRole, "unread"},
        {PinnedRole, "pinned"},
        {FavoritesRole, "favorites"},
        {TagRole, "tag"},
        {AvatarUrlRole, "avatarUrl"},
        {SeedRole, "seed"},
        {LastMineRole, "lastMine"},
        {LastReadRole, "lastRead"},
        {LastIdRole, "lastId"},
    };
}

void ChatListModel::setRows(QVector<ChatRow> rows)
{
    bool same = rows.size() == rows_.size();
    for (int i = 0; same && i < rows.size(); ++i) {
        const ChatRow &next = rows.at(i);
        const ChatRow &have = rows_.at(i);
        same = next.peerId == have.peerId
            && next.title == have.title
            && next.lastMessage == have.lastMessage
            && next.lastAt == have.lastAt
            && next.unread == have.unread
            && next.pinned == have.pinned
            && next.publicId == have.publicId
            && next.avatarUrl == have.avatarUrl
            && next.lastId == have.lastId;
    }
    if (same)
        return;
    beginResetModel();
    rows_ = std::move(rows);
    endResetModel();
    emit countChanged();
}
