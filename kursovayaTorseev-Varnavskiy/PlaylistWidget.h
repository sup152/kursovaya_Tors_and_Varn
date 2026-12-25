#ifndef PLAYLISTWIDGET_H
#define PLAYLISTWIDGET_H

#include <QListView>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QKeyEvent>
#include <algorithm>
#include "PlaylistModel.h"

class PlaylistWidget : public QListView
{
    Q_OBJECT
public:
    explicit PlaylistWidget(PlaylistModel *model, QWidget *parent = nullptr);
    void playIndex(int row);

signals:
    void mediaSelected(const QUrl &url);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    PlaylistModel *model;
};

#endif
