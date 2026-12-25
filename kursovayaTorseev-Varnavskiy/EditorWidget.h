#ifndef EDITORWIDGET_H
#define EDITORWIDGET_H

#include <QWidget>
#include "FFmpegWrapper.h"
#include <QVector>

class WaveformLoader;
class WaveformWidget;
class EqualizerWidget;

class QLabel;
class QLineEdit;
class QPushButton;
class QDoubleSpinBox;
class QSpinBox;
class QComboBox;
class QProgressBar;

class EditorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit EditorWidget(QWidget *parent = nullptr);
    ~EditorWidget();

    void setAudioOnly(bool audioOnly);
    void setCurrentFile(const QString &path);
    void setDurationSeconds(double seconds);

private slots:
    void onFade();
    void onBrowseOutput();
    void onTrim();
    void onVolume();
    void onExtractAudio();
    void onConvert();
    void onCompress();
    void onApplyEqualizer();
    void onQualityChanged(int index);
    void onGrabFrame();
    void onLoadWaveform();
    void onWaveformLoaded(const QVector<qint16> &samples, double totalSec);
    void onWaveformFailed(const QString &message);
    void onWaveformSelectionChanged(double start, double end);
    void onFfmpegProgress(int percent);
    void onFfmpegFinished(bool ok, const QString &message);

private:
    QString suggestOutputPath(const QString &suffix) const;

    QLabel *fileLabel = nullptr;
    QLineEdit *outputEdit = nullptr;
    QPushButton *browseBtn = nullptr;
    QPushButton *trimBtn = nullptr;
    QPushButton *volumeBtn = nullptr;
    QPushButton *extractBtn = nullptr;
    QPushButton *convertBtn = nullptr;
    QPushButton *compressBtn = nullptr;
    QPushButton *equalizerBtn = nullptr;
    QPushButton *grabFrameBtn = nullptr;
    QPushButton *loadWaveBtn = nullptr;
    QDoubleSpinBox *startSpin = nullptr;
    QDoubleSpinBox *endSpin = nullptr;
    QComboBox *volumeCombo = nullptr;
    QComboBox *formatCombo = nullptr;
    QComboBox *qualityCombo = nullptr;
    QSpinBox *bitrateSpin = nullptr;
    QProgressBar *progressBar = nullptr;
    WaveformLoader *waveLoader = nullptr;
    WaveformWidget *waveform = nullptr;
    EqualizerWidget *equalizer = nullptr;
    QDoubleSpinBox *fadeInSpin = nullptr;
    QDoubleSpinBox *fadeOutSpin = nullptr;
    QPushButton *fadeBtn = nullptr;
    double probeDuration(const QString &path) const;
    FFmpegWrapper *ffmpeg = nullptr;
    QString currentFile;
    double duration = 0;
};

#endif
