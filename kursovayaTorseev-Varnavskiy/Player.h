#ifndef PLAYER_H
#define PLAYER_H

#include "volumenormalizer.h"
#include <QObject>
#include <QMediaPlayer>
#include <QMediaMetaData>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QUrl>

class Player : public QObject
{
    Q_OBJECT
public:
    explicit Player(QObject *parent = nullptr);

    void setVideoOutput(QVideoWidget *videoWidget);
    void setSource(const QUrl &url);

    void play();
    void pause();
    void stop();
    void setPosition(qint64 position);
    void setVolume(float volume);
    bool isPlaying();
    void setNormalizationGain(float gain);
    void setNormalizationEnabled(bool enabled);
    QMediaPlayer::PlaybackState playbackState() const;
    QMediaMetaData metaData() const;
    float volume() const;
    qint64 position() const;
    qint64 duration() const;

signals:
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void stateChanged(QMediaPlayer::PlaybackState state);
    void mediaFinished();
    void mediaChanged(const QString &localFile);
    void metaDataChanged();

private:
    void applyFinalVolume();
    QMediaPlayer *player = nullptr;
    QAudioOutput *audioOutput = nullptr;
    VolumeNormalizer *normalizer;
    float userVolume = 0.75f;
    float normGain = 1.0f;
};

#endif
