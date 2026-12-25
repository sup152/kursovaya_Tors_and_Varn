#include "MainWindow.h"
#include "Player.h"
#include "PlayerWidget.h"
#include "PlaylistModel.h"
#include "PlaylistWidget.h"
#include "EditorWidget.h"
#include "Settings.h"

#include <QTabWidget>
#include <QWidget>
#include <QSplitter>
#include <QHBoxLayout>
#include <QFileInfo>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QUrl>
#include <QMessageBox>
#include <QStyleFactory>
#include <QPalette>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // --- Меню ---
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    QAction *actOpen = fileMenu->addAction("Открыть файлы…");
    QAction *actClear = fileMenu->addAction("Стереть плейлист");
    QAction *actQuit = fileMenu->addAction("Выход");
    connect(actOpen, &QAction::triggered, this, &MainWindow::onOpenFiles);
    connect(actQuit, &QAction::triggered, this, &QWidget::close);

    // --- Плеер / плейлист ---
    player = new Player(this);
    playerWidget = new PlayerWidget(player, this);
    player->setVideoOutput(playerWidget->videoWidget1());
    playlistModel = new PlaylistModel(this);
    playlistWidget = new PlaylistWidget(playlistModel, this);
    editor = new EditorWidget(this);
    set = new Settings(this);
    bool normEnabled = set->normalizationEnabled();
    playerWidget->setNormalizationChecked(normEnabled);
    player->setNormalizationEnabled(normEnabled);

    connect(actClear, &QAction::triggered, playlistModel, &PlaylistModel::clear);

    // --- Темная тема ---
    QMenu *viewMenu = menuBar()->addMenu("Вид");
    QAction *actDarkTheme = viewMenu->addAction("Тёмная тема");
    actDarkTheme->setCheckable(true);
    bool isDark = set->darkThemeEnabled();
    actDarkTheme->setChecked(isDark);
    applyTheme(isDark);

    connect(actDarkTheme, &QAction::toggled, this, [this](bool checked) {
        applyTheme(checked);
        set->setDarkThemeEnabled(checked);
    });

    // --- Вкладка «Плеер» ---
    QWidget *playerTab = new QWidget(this);
    QHBoxLayout *h = new QHBoxLayout(playerTab);
    h->addWidget(playerWidget, 3);
    h->addWidget(playlistWidget, 1);

    // --- Вкладки ---
    tabs = new QTabWidget(this);
    tabs->addTab(playerTab, "Плеер");
    tabs->addTab(editor, "Редактор");
    setCentralWidget(tabs);
    resize(1100, 700);

    // --- Связи ---
    connect(playlistWidget, &PlaylistWidget::mediaSelected, this, &MainWindow::onMediaSelected);

    connect(player, &Player::durationChanged, this, &MainWindow::onDurationChanged);


    connect(playerWidget, &PlayerWidget::normalizationToggled, player, [this](bool enabled) {
        player->setNormalizationEnabled(enabled);
        set->setNormalizationEnabled(enabled);
    });

    // Автопереход на следующий трек
    connect(player, &Player::mediaFinished, this, [this]() {
        const int current = playlistWidget->currentIndex().row();
        const int next = playlistModel->nextIndex(current);
        if (next != -1) {
            playlistWidget->playIndex(next);
        }
    });
    connect(playerWidget, &PlayerWidget::fullscreenRequested, this, [this](bool fullscreen) {
        if (fullscreen) {
            this->showFullScreen();
        } else if (this->isFullScreen()) {
            this->showNormal();
        }
    });

    connect(playerWidget, &PlayerWidget::resolutionPresetSaved, [this](const QString &preset) {
        set->setVideoResolution(preset);
    });
}
static bool isAudioFile(const QString &path)
{
    const QString ext = QFileInfo(path).suffix().toLower();
    static const QStringList audioExts = {"mp3", "wav", "flac", "ogg", "aac", "m4a", "opus", "wma", "aiff", "alac"};
    return audioExts.contains(ext);
}
void MainWindow::onOpenFiles()
{
    const QStringList files = QFileDialog::getOpenFileNames(this, "Открыть медиафайлы", QString(), "Медиа (*.mp3 *.wav *.flac *.ogg *.aac *.m4a *.opus *.wma " "*.mp4 *.avi *.mkv *.webm *.mov);;" "Аудио (*.mp3 *.wav *.flac *.ogg *.aac *.m4a *.opus *.wma);;" "Видео (*.mp4 *.avi *.mkv *.webm *.mov);;" "Все файлы (*.*)");

    if (files.isEmpty())
        return;

    QList<QUrl> urls;
    for (const QString &f : files) urls.append(QUrl::fromLocalFile(f));

    const int firstNew = playlistModel->rowCount();
    playlistModel->addMedia(urls);

    // Автоматически запустить первый добавленный файл,
    // чтобы он попал и в плеер, и в редактор.
    if (firstNew < playlistModel->rowCount())
        playlistWidget->playIndex(firstNew);
}

void MainWindow::onMediaSelected(const QUrl &url)
{
    player->setSource(url);
    player->play();

    if (url.isLocalFile()) {
        const QString path = url.toLocalFile();
        editor->setCurrentFile(path);

        const bool audio = isAudioFile(path);
        playerWidget->setAudioOnly(audio);
        editor->setAudioOnly(audio);
    }
}

void MainWindow::onDurationChanged(qint64 ms)
{
    editor->setDurationSeconds(ms / 1000.0);
}

void MainWindow::applyTheme(bool dark)
{
    if (dark) {
        QPalette darkPalette;
        darkPalette.setColor(QPalette::Window, QColor(45, 45, 48));
        darkPalette.setColor(QPalette::WindowText, Qt::white);
        darkPalette.setColor(QPalette::Base, QColor(30, 30, 30));
        darkPalette.setColor(QPalette::AlternateBase, QColor(45, 45, 48));
        darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
        darkPalette.setColor(QPalette::ToolTipText, Qt::white);
        darkPalette.setColor(QPalette::Text, Qt::white);
        darkPalette.setColor(QPalette::Button, QColor(55, 55, 58));
        darkPalette.setColor(QPalette::ButtonText, Qt::white);
        darkPalette.setColor(QPalette::BrightText, Qt::red);
        darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
        darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
        darkPalette.setColor(QPalette::HighlightedText, Qt::black);

        darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(127, 127, 127));
        darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(127, 127, 127));

        qApp->setPalette(darkPalette);
    } else {
        QPalette lightPalette;
        lightPalette.setColor(QPalette::Window, QColor(240, 240, 240));
        lightPalette.setColor(QPalette::WindowText, Qt::black);
        lightPalette.setColor(QPalette::Base, Qt::white);
        lightPalette.setColor(QPalette::AlternateBase, QColor(245, 245, 245));
        lightPalette.setColor(QPalette::ToolTipBase, QColor(255, 255, 220));
        lightPalette.setColor(QPalette::ToolTipText, Qt::black);
        lightPalette.setColor(QPalette::Text, Qt::black);
        lightPalette.setColor(QPalette::Button, QColor(240, 240, 240));
        lightPalette.setColor(QPalette::ButtonText, Qt::black);
        lightPalette.setColor(QPalette::BrightText, Qt::red);
        lightPalette.setColor(QPalette::Link, QColor(0, 102, 204));
        lightPalette.setColor(QPalette::Highlight, QColor(0, 120, 215));
        lightPalette.setColor(QPalette::HighlightedText, Qt::white);

        lightPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(120, 120, 120));
        lightPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(120, 120, 120));

        qApp->setPalette(lightPalette);
    }
}
