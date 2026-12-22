#include "models/MessageListModel.hpp"

MessageListModel::MessageListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int MessageListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return rows_.size();
}

QVariant MessageListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= rows_.size())
        return {};
    const MessageRow &row = rows_.at(index.row());
    switch (role) {
    case IdRole: return row.id;
    case SenderIdRole: return row.senderId;
    case BodyRole: return row.body;
    case CreatedAtRole: return row.createdAt;
    case MineRole: return row.mine;
    case ReplyToIdRole: return row.replyToId;
    case ReplyPreviewRole: return row.replyPreview;
    case EditedRole: return row.edited;
    case SenderNameRole: return row.senderName;
    case AttachmentPathRole: return row.attachmentPath;
    case AttachmentTypeRole: return row.attachmentType;
    case ReadRole: return row.isRead;
    case DeliveredAtRole: return row.deliveredAt;
    case ReadAtRole: return row.readAt;
    default: return {};
    }
}

QHash<int, QByteArray> MessageListModel::roleNames() const
{
    return {
        {IdRole, "messageId"},
        {SenderIdRole, "senderId"},
        {BodyRole, "body"},
        {CreatedAtRole, "createdAt"},
        {MineRole, "mine"},
        {ReplyToIdRole, "replyToId"},
        {ReplyPreviewRole, "replyPreview"},
        {EditedRole, "edited"},
        {SenderNameRole, "senderName"},
        {AttachmentPathRole, "attachmentPath"},
        {AttachmentTypeRole, "attachmentType"},
        {ReadRole, "read"},
        {DeliveredAtRole, "deliveredAt"},
        {ReadAtRole, "readAt"},
    };
}

void MessageListModel::setRows(QVector<MessageRow> rows)
{
    bool same = rows.size() == rows_.size();
    for (int i = 0; same && i < rows.size(); ++i) {
        const MessageRow &next = rows.at(i);
        const MessageRow &have = rows_.at(i);
        same = next.id == have.id
            && next.senderId == have.senderId
            && next.mine == have.mine
            && next.isRead == have.isRead
            && next.deliveredAt == have.deliveredAt
            && next.readAt == have.readAt
            && next.body == have.body
            && next.attachmentPath == have.attachmentPath
            && next.attachmentType == have.attachmentType;
    }
    if (same)
        return;
    beginResetModel();
    rows_ = std::move(rows);
    endResetModel();
    emit countChanged();
}

void MessageListModel::appendRow(const MessageRow &row)
{
    const int at = rows_.size();
    beginInsertRows(QModelIndex(), at, at);
    rows_.push_back(row);
    endInsertRows();
    emit countChanged();
}
