#ifndef PLAYLISTMODEL_H
#define PLAYLISTMODEL_H

#include <QAbstractListModel>
#include <QUrl>
#include <QList>

class PlaylistModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { UrlRole = Qt::UserRole + 1 };

    explicit PlaylistModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;
    Qt::DropActions supportedDropActions() const override;
    bool moveRows(const QModelIndex &sourceParent, int sourceRow, int count, const QModelIndex &destinationParent, int destinationChild) override;

    bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
    void removeAt(int index);
    void clear();
    void addMedia(const QList<QUrl> &urls);
    QUrl urlAt(int index) const;
    int nextIndex(int currentIndex) const;

private:
    QList<QUrl> items;
};

#endif
