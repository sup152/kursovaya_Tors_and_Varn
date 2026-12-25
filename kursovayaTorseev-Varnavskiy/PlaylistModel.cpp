#include "PlaylistModel.h"

PlaylistModel::PlaylistModel(QObject *parent) : QAbstractListModel(parent) {}

int PlaylistModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : items.size();
}

QVariant PlaylistModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= items.size()) return {};
    if (role == Qt::DisplayRole) return items.at(index.row()).fileName();
    if (role == UrlRole) return items.at(index.row());
    return {};
}

Qt::ItemFlags PlaylistModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags f = QAbstractListModel::flags(index);
    if (index.isValid())
        return f | Qt::ItemIsDragEnabled;
    return f | Qt::ItemIsDropEnabled;
}

Qt::DropActions PlaylistModel::supportedDropActions() const
{
    return Qt::MoveAction;
}

bool PlaylistModel::moveRows(const QModelIndex &sourceParent, int sourceRow, int count, const QModelIndex &destinationParent, int destinationChild)
{
    if (count != 1 || sourceRow == destinationChild || sourceRow + 1 == destinationChild)
        return false;

    beginMoveRows(sourceParent, sourceRow, sourceRow, destinationParent, destinationChild);
    int targetRow = (destinationChild > sourceRow) ? destinationChild - 1 : destinationChild;
    items.move(sourceRow, targetRow);
    endMoveRows();
    return true;
}

void PlaylistModel::addMedia(const QList<QUrl> &urls)
{
    if (urls.isEmpty()) return;
    beginInsertRows(QModelIndex(), items.size(), items.size() + urls.size() - 1);
    items.append(urls);
    endInsertRows();
}

QUrl PlaylistModel::urlAt(int index) const
{
    return (index >= 0 && index < items.size()) ? items.at(index) : QUrl();
}

int PlaylistModel::nextIndex(int currentIndex) const
{
    if (items.isEmpty()) return -1;
    return (currentIndex + 1 < items.size()) ? currentIndex + 1 : -1;
}
bool PlaylistModel::removeRows(int row, int count, const QModelIndex &parent)
{
    if (parent.isValid() || row < 0 || count <= 0 || row + count > items.size())
        return false;

    beginRemoveRows(parent, row, row + count - 1);
    items.remove(row, count);
    endRemoveRows();
    return true;
}

void PlaylistModel::removeAt(int index)
{
    removeRows(index, 1);
}

void PlaylistModel::clear()
{
    if (items.isEmpty())
        return;

    beginResetModel();
    items.clear();
    endResetModel();
}
