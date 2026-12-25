#include "PlaylistWidget.h"

PlaylistWidget::PlaylistWidget(PlaylistModel *model, QWidget *parent)
    : QListView(parent), model(model)
{
    setModel(model);
    setAcceptDrops(true);
    setDragEnabled(true);
    setDropIndicatorShown(true);
    setDragDropMode(QAbstractItemView::DragDrop);
    setDefaultDropAction(Qt::MoveAction);

    connect(this, &QListView::doubleClicked, this, [this](const QModelIndex &index) {
        playIndex(index.row());
    });
}

void PlaylistWidget::playIndex(int row)
{
    QUrl url = model->urlAt(row);
    if (url.isValid()) {
        setCurrentIndex(model->index(row, 0));
        emit mediaSelected(url);
    }
}

void PlaylistWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) event->acceptProposedAction();
    else QListView::dragEnterEvent(event);
}

void PlaylistWidget::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasUrls()) event->acceptProposedAction();
    else QListView::dragMoveEvent(event);
}

void PlaylistWidget::dropEvent(QDropEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        model->addMedia(event->mimeData()->urls());
        event->acceptProposedAction();
    } else {
        QListView::dropEvent(event);
    }
}

void PlaylistWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete) {
        QModelIndexList selected = selectionModel()->selectedRows();
        if (selected.isEmpty())
            return;

        // Сортируем индексы по убыванию, чтобы удалять с конца списка
        std::sort(selected.begin(), selected.end(), [](const QModelIndex &a, const QModelIndex &b) {
            return a.row() > b.row();
        });

        for (const QModelIndex &index : selected) {
            model->removeAt(index.row());
        }
        return;
    }

    QListView::keyPressEvent(event);
}
