#pragma once

#include <QAbstractListModel>
#include <QVector>

struct ChatRow {
    int peerId = 0;
    QString publicId;
    QString title;
    QString lastMessage;
    QString lastAt;
    int unread = 0;
    bool pinned = false;
    bool favorites = false;
    QString tag;
    QString avatarUrl;
    int seed = 0;
    bool lastMine = false;
    bool lastRead = false;
    int lastId = 0;
};

class ChatListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        PeerIdRole = Qt::UserRole + 1,
        PublicIdRole,
        TitleRole,
        LastMessageRole,
        LastAtRole,
        UnreadRole,
        PinnedRole,
        FavoritesRole,
        TagRole,
        AvatarUrlRole,
        SeedRole,
        LastMineRole,
        LastReadRole,
        LastIdRole,
    };

    explicit ChatListModel(QObject *parent = nullptr);

    Q_INVOKABLE QVariantMap get(int row) const;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setRows(QVector<ChatRow> rows);

signals:
    void countChanged();

private:
    QVector<ChatRow> rows_;
};
