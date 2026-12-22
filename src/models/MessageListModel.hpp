#pragma once

#include <QAbstractListModel>
#include <QVector>

struct MessageRow {
    int id = 0;
    int senderId = 0;
    QString body;
    QString createdAt;
    bool mine = false;
    int replyToId = 0;
    QString replyPreview;
    bool edited = false;
    QString senderName;
    QString attachmentPath;
    QString attachmentType;
    bool isRead = false;
    QString deliveredAt;
    QString readAt;
};

class MessageListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        SenderIdRole,
        BodyRole,
        CreatedAtRole,
        MineRole,
        ReplyToIdRole,
        ReplyPreviewRole,
        EditedRole,
        SenderNameRole,
        AttachmentPathRole,
        AttachmentTypeRole,
        ReadRole,
        DeliveredAtRole,
        ReadAtRole,
    };

    explicit MessageListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setRows(QVector<MessageRow> rows);
    void appendRow(const MessageRow &row);

signals:
    void countChanged();

private:
    QVector<MessageRow> rows_;
};
