#ifndef PLAYERWIDGET_H
#define PLAYERWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QSlider>
#include <QVideoWidget>
#include <QSize>
#include <QComboBox>
#include <QLabel>
#include "Player.h"
#include "Settings.h"
class PlayerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PlayerWidget(Player *player, QWidget *parent = nullptr);
    void setAudioOnly(bool audioOnly);
    QVideoWidget* videoWidget1() const;
    void setNormalizationChecked(bool checked);
    void setResolutionPreset(const QString &preset);
    ~PlayerWidget() override;
signals:
    void normalizationToggled(bool enabled);
    void resolutionChanged(const QSize &size, bool isFullscreen);
    void fullscreenRequested(bool fullscreen);
    void resolutionPresetSaved(const QString &preset);
private slots:
    void updateMeta();
private:
    void setupShortcuts();
    void applyVideoResolution(const QSize &targetSize);

    Player *player1;
    QPushButton *playPauseBtn;
    QLabel *titleLabel;
    QWidget * videoContainer;
    QVideoWidget *videoWidget;
    QPushButton *stopBtn;
    QPushButton *btnNorm;
    QSlider *seekSlider;
    QSlider *volumeSlider;
    QString currentPath;
    Settings* set;
    bool isSliderPressed = false;
    int beforeMute = 50;
    QComboBox *comboResolution;
};

#endif
