#include "PlayerWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include<QShortcut>
#include <QFileInfo>
#include <QFont>
PlayerWidget::PlayerWidget(Player *player, QWidget *parent)
    : QWidget(parent), player1(player)
{
    videoContainer = new QWidget(this);
    videoContainer->setStyleSheet("background-color: black");
    videoContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    titleLabel = new QLabel("Нет трека", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont f = titleLabel->font();
    f.setBold(true);
    f.setPointSize(f.pointSize() + 2);
    titleLabel->setFont(f);
    titleLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    videoWidget = new QVideoWidget(videoContainer);
    videoWidget->setAspectRatioMode(Qt::KeepAspectRatio);

    player1->setVideoOutput(videoWidget);
    set = new Settings(this);

    float savedVol = set->volume();

    playPauseBtn = new QPushButton("Play", this);
    stopBtn = new QPushButton("Stop", this);
    btnNorm = new QPushButton("Norm", this);
    btnNorm->setCheckable(true);
    seekSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(static_cast<int>(savedVol * 100));
    player->setVolume(savedVol);

    comboResolution = new QComboBox(this);
    comboResolution->addItem("Авто", QSize(0, 0));
    comboResolution->addItem("480p (854×480)", QSize(854, 480));
    comboResolution->addItem("720p (1280×720)", QSize(1280, 720));
    comboResolution->addItem("1080p (1920×1080)", QSize(1920, 1080));
    comboResolution->addItem("Весь экран", QSize(-1, -1));

    QVBoxLayout *videoContainerLayout = new QVBoxLayout(videoContainer);
    videoContainerLayout->setContentsMargins(0, 0, 0, 0);
    videoContainerLayout->addWidget(videoWidget);

    QHBoxLayout *controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(playPauseBtn);
    controlsLayout->addWidget(stopBtn);
    controlsLayout->addWidget(seekSlider, 1);
    controlsLayout->addWidget(volumeSlider);
    controlsLayout->addWidget(comboResolution);
    controlsLayout->addWidget(btnNorm);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(videoContainer, 1);
    mainLayout->addLayout(controlsLayout);


    connect(playPauseBtn, &QPushButton::clicked, this, [this]() {
        if (player1->playbackState() == QMediaPlayer::PlayingState)
            player1->pause();
        else
            player1->play();
    });
    connect(stopBtn, &QPushButton::clicked, player, &Player::stop);
    connect(btnNorm, &QPushButton::toggled, this, &PlayerWidget::normalizationToggled);
    connect(volumeSlider, &QSlider::valueChanged, this, [this](int val) {
        player1->setVolume(val / 100.0f);
    });

    connect(seekSlider, &QSlider::sliderPressed, this, [this]() { isSliderPressed = true; });
    connect(seekSlider, &QSlider::sliderReleased, this, [this]() {
        isSliderPressed = false;
        player1->setPosition(seekSlider->value());
    });

    connect(player1, &Player::durationChanged, this, [this](qint64 duration) {
        const int maxValue = int(qMin<qint64>(duration, std::numeric_limits<int>::max()));
        seekSlider->setMaximum(maxValue);
    });
    connect(player1, &Player::positionChanged, this, [this](qint64 pos) {
        if (!isSliderPressed)
            seekSlider->setValue(int(qMin<qint64>(pos, seekSlider->maximum())));
    });
    connect(player, &Player::stateChanged, this,[this](QMediaPlayer::PlaybackState state) {
        playPauseBtn->setText(state == QMediaPlayer::PlayingState ? "Pause" : "Play");
    });
    connect(player, &Player::mediaChanged, this, [this](const QString &path) {
        currentPath = path;
        titleLabel->setText("Загрузка…");
        updateMeta();
    });
    connect(player, &Player::metaDataChanged, this, &PlayerWidget::updateMeta);

    connect(comboResolution, &QComboBox::currentIndexChanged, this, [this](int index) {
        QSize targetSize = comboResolution->itemData(index).toSize();
        QString presetText = comboResolution->itemText(index);

        if (targetSize.width() == -1) {
            applyVideoResolution(QSize(0, 0));
            emit fullscreenRequested(true);
        } else {
            emit fullscreenRequested(false);
            if (targetSize.width() == -2) {
                QSize nativeSize = videoWidget->sizeHint();
                applyVideoResolution(nativeSize.isValid() ? nativeSize : QSize(0, 0));
            } else {
                applyVideoResolution(targetSize);
            }
        }

        emit resolutionPresetSaved(presetText);
    });
    setupShortcuts();
}
PlayerWidget::~PlayerWidget() {
    set->setVolume(player1->volume());
}

void PlayerWidget::setNormalizationChecked(bool checked) {
    QSignalBlocker blocker(btnNorm);
    btnNorm->setChecked(checked);
}

void PlayerWidget::setupShortcuts() {
    auto addShortcut = [this](const QKeySequence& key, auto slot) {
        auto* shortcut = new QShortcut(key, this);
        shortcut->setContext(Qt::WindowShortcut);
        connect(shortcut, &QShortcut::activated, this, slot);
    };

    // Play / Pause (Пробел и мультимедийная клавиша клавиатуры)
    auto togglePlay = [this]() {
        if (player1->isPlaying()){
            player1->pause();
        } else player1->play();
    };
    addShortcut(QKeySequence(Qt::Key_Space), togglePlay);
    addShortcut(QKeySequence(Qt::Key_MediaTogglePlayPause), togglePlay);

    // Перемотка на 5 секунд (5000 мс)
    addShortcut(QKeySequence(Qt::Key_Right), [this]() {
        qint64 newPos = qMin(player1->position() + 5000, player1->duration());
        player1->setPosition(newPos);
    });
    addShortcut(QKeySequence(Qt::Key_Left), [this]() {
        qint64 newPos = qMax(player1->position() - 5000, 0LL);
        player1->setPosition(newPos);
    });

    // Громкость +/- 5%
    addShortcut(QKeySequence(Qt::Key_Up), [this]() {
        volumeSlider->setValue(qMin(volumeSlider->value() + 5, 100));
    });
    addShortcut(QKeySequence(Qt::Key_Down), [this]() {
        volumeSlider->setValue(qMax(volumeSlider->value() - 5, 0));
    });

    // Mute / Unmute (M)
    addShortcut(QKeySequence(Qt::Key_M), [this]() {
        if (volumeSlider->value() > 0) {
            beforeMute = volumeSlider->value();
            volumeSlider->setValue(0);
        } else {
            if (beforeMute > 0){
                volumeSlider->setValue(beforeMute);
            }else volumeSlider->setValue(50);
        }
    });
}

QVideoWidget *PlayerWidget::videoWidget1() const{
    return videoWidget;
}

void PlayerWidget::applyVideoResolution(const QSize &targetSize) {
    QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(videoContainer->layout());
    if (!layout) return;

    if (targetSize.isEmpty()) {
        videoWidget->setMinimumSize(0, 0);
        videoWidget->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        layout->setAlignment(videoWidget, Qt::Alignment()); // Сброс выравнивания по центру
    } else {
        layout->setAlignment(videoWidget, Qt::AlignCenter);
        videoWidget->setFixedSize(targetSize);
    }
}
void PlayerWidget::setAudioOnly(bool audioOnly)
{
    videoWidget->setVisible(!audioOnly);
}

void PlayerWidget::updateMeta()
{
    const QMediaMetaData md = player1->metaData();

    QString title = md.value(QMediaMetaData::Title).toString();
    QString artist = md.value(QMediaMetaData::ContributingArtist).toString();

    if (title.isEmpty() && !currentPath.isEmpty())
        title = QFileInfo(currentPath).completeBaseName();

    if (title.isEmpty()) {
        titleLabel->setText("—");
        return;
    }

    if (artist.isEmpty())
        titleLabel->setText(title);
    else
        titleLabel->setText(QString("%1 — %2").arg(title, artist));
}
