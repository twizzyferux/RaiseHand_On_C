#pragma once

#include <QAbstractListModel>
#include <QVector>

struct GroupRow {
    int groupId = 0;
    QString title;
    QString preview;
    QString lastAt;
    int unread = 0;
    int members = 0;
    int seed = 0;
    QString avatarUrl;
    QString about;
};

class GroupListModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        GroupIdRole = Qt::UserRole + 1,
        TitleRole,
        PreviewRole,
        LastAtRole,
        UnreadRole,
        MembersRole,
        SeedRole,
        AvatarUrlRole,
        AboutRole,
    };

    explicit GroupListModel(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    void setRows(QVector<GroupRow> rows);
    Q_INVOKABLE QVariantMap get(int row) const;

signals:
    void countChanged();

private:
    QVector<GroupRow> rows_;
};
