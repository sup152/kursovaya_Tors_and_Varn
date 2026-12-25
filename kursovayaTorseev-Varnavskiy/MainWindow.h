#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUrl>
class Player;
class PlayerWidget;
class PlaylistModel;
class PlaylistWidget;
class EditorWidget;
class QTabWidget;
class Settings;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onOpenFiles();
    void onMediaSelected(const QUrl &url);
    void onDurationChanged(qint64 ms);
    void applyTheme(bool dark);

private:
    Player *player = nullptr;
    PlayerWidget *playerWidget = nullptr;
    PlaylistModel *playlistModel = nullptr;
    PlaylistWidget *playlistWidget = nullptr;
    EditorWidget *editor = nullptr;
    QTabWidget *tabs = nullptr;
    Settings *set = nullptr;
};

#endif
