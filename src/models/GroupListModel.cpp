#include "models/GroupListModel.hpp"

#include <QTimer>
#include <QVariantMap>

GroupListModel::GroupListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

QVariantMap GroupListModel::get(int row) const
{
    QVariantMap map;
    if (row < 0 || row >= rows_.size())
        return map;
    const GroupRow &r = rows_.at(row);
    map.insert(QStringLiteral("groupId"), r.groupId);
    map.insert(QStringLiteral("title"), r.title);
    map.insert(QStringLiteral("unread"), r.unread);
    map.insert(QStringLiteral("preview"), r.preview);
    return map;
}

int GroupListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : rows_.size();
}

QVariant GroupListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= rows_.size())
        return {};
    const GroupRow &row = rows_.at(index.row());
    switch (role) {
    case GroupIdRole: return row.groupId;
    case TitleRole: return row.title;
    case PreviewRole: return row.preview;
    case LastAtRole: return row.lastAt;
    case UnreadRole: return row.unread;
    case MembersRole: return row.members;
    case SeedRole: return row.seed;
    case AvatarUrlRole: return row.avatarUrl;
    case AboutRole: return row.about;
    default: return {};
    }
}

QHash<int, QByteArray> GroupListModel::roleNames() const
{
    return {
        {GroupIdRole, "groupId"},
        {TitleRole, "title"},
        {PreviewRole, "preview"},
        {LastAtRole, "lastAt"},
        {UnreadRole, "unread"},
        {MembersRole, "members"},
        {SeedRole, "seed"},
        {AvatarUrlRole, "avatarUrl"},
        {AboutRole, "about"},
    };
}

static bool sameStructure(const QVector<GroupRow> &a, const QVector<GroupRow> &b)
{
    if (a.size() != b.size())
        return false;
    for (int i = 0; i < a.size(); ++i) {
        if (a[i].groupId != b[i].groupId)
            return false;
    }
    return true;
}

static bool rowEqual(const GroupRow &a, const GroupRow &b)
{
    return a.groupId == b.groupId
        && a.title == b.title
        && a.preview == b.preview
        && a.lastAt == b.lastAt
        && a.unread == b.unread
        && a.members == b.members
        && a.seed == b.seed
        && a.avatarUrl == b.avatarUrl
        && a.about == b.about;
}

void GroupListModel::setRows(QVector<GroupRow> rows)
{
    // Если структура та же — обновляем на месте без reset (чтобы не моргало).
    // dataChanged откладываем, чтобы не словить краш при клике по группе.
    if (sameStructure(rows_, rows)) {
        QVector<int> changed;
        for (int i = 0; i < rows.size(); ++i) {
            if (!rowEqual(rows_[i], rows[i])) {
                rows_[i] = rows[i];
                changed.append(i);
            }
        }
        if (!changed.isEmpty()) {
            QTimer::singleShot(0, this, [this, changed]() {
                for (int i : changed) {
                    if (i >= 0 && i < rows_.size()) {
                        const QModelIndex idx = index(i);
                        emit dataChanged(idx, idx);
                    }
                }
                emit countChanged();
            });
        }
        return;
    }

    beginResetModel();
    rows_ = std::move(rows);
    endResetModel();
    emit countChanged();
}
