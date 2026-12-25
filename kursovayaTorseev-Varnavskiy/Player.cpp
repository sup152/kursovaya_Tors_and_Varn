#include "Player.h"

Player::Player(QObject *parent) : QObject(parent)
{
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    normalizer = new VolumeNormalizer(this);

    connect(normalizer, &VolumeNormalizer::gainCalculated, this, &Player::setNormalizationGain);
    connect(player, &QMediaPlayer::positionChanged, this, &Player::positionChanged);
    connect(player, &QMediaPlayer::durationChanged, this, &Player::durationChanged);
    connect(player, &QMediaPlayer::playbackStateChanged, this, &Player::stateChanged);
    connect(player, &QMediaPlayer::metaDataChanged,
            this, &Player::metaDataChanged);

    connect(player, &QMediaPlayer::mediaStatusChanged, this,[this](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia)
            emit mediaFinished();
    });
}

void Player::setVideoOutput(QVideoWidget *videoWidget) { player->setVideoOutput(videoWidget); }
void Player::setSource(const QUrl &url)
{
    normGain = 1.0f;
    applyFinalVolume();
    player->setSource(url);
    normalizer->analyze(url);
    emit mediaChanged(url.toLocalFile());
}

void Player::play()  { player->play(); }
void Player::pause() { player->pause(); }
void Player::stop()  { player->stop(); }
void Player::setPosition(qint64 position) { player->setPosition(position); }
void Player::setVolume(float volume) {
    userVolume = volume;
    applyFinalVolume();
}

void Player::setNormalizationGain(float gain) {
    normGain = gain;
    applyFinalVolume();
}

void Player::setNormalizationEnabled(bool enabled) {
    normalizer->setEnabled(enabled);
    if (!enabled) {
        normGain = 1.0f;
        applyFinalVolume();
    } else if (!player->source().isEmpty()) {
        normalizer->analyze(player->source());
    }
}

qint64 Player::position() const { return player->position(); }
qint64 Player::duration() const { return player->duration(); }

bool Player::isPlaying() { return player->isPlaying(); }

float Player::volume() const { return audioOutput->volume(); }


void Player::applyFinalVolume() {
    float finalVol = std::clamp(userVolume * normGain, 0.0f, 1.5f);
    audioOutput->setVolume(finalVol);
}

QMediaPlayer::PlaybackState Player::playbackState() const { return player->playbackState(); }
QMediaMetaData Player::metaData() const
{
    return player->metaData();
}
