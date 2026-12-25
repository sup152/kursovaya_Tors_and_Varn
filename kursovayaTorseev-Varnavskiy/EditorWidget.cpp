#include "EditorWidget.h"
#include "WaveformWidget.h"
#include "EqualizerWidget.h"
#include "WaveformLoader.h"
#include "FrameGrabber.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileInfo>
#include <QProcess>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QComboBox>
#include <QProgressBar>
#include <QMessageBox>
#include <QStandardPaths>
#include <QProcess>
#include <QFile>
#include <QDir>
#include <cstring>

EditorWidget::EditorWidget(QWidget *parent) : QWidget(parent)
{
    ffmpeg = new FFmpegWrapper(this);
    connect(ffmpeg, &FFmpegWrapper::progress, this, &EditorWidget::onFfmpegProgress);
    connect(ffmpeg, &FFmpegWrapper::finished, this, &EditorWidget::onFfmpegFinished);

    waveLoader = new WaveformLoader(this);
    connect(waveLoader, &WaveformLoader::loaded, this, &EditorWidget::onWaveformLoaded);
    connect(waveLoader, &WaveformLoader::failed, this, &EditorWidget::onWaveformFailed);

    fileLabel = new QLabel("Файл не открыт", this);
    fileLabel->setWordWrap(true);

    outputEdit = new QLineEdit(this);
    outputEdit->setPlaceholderText("Выходной файл…");
    browseBtn = new QPushButton("…", this);

    startSpin = new QDoubleSpinBox(this);
    startSpin->setRange(0, 100000);
    startSpin->setSuffix(" с");
    startSpin->setDecimals(2);

    endSpin = new QDoubleSpinBox(this);
    endSpin->setRange(0, 100000);
    endSpin->setSuffix(" с");
    endSpin->setDecimals(2);

    volumeCombo = new QComboBox(this);
    volumeCombo->addItems({"0.5", "1.0", "1.5", "2.0"});
    volumeCombo->setCurrentIndex(1);

    formatCombo = new QComboBox(this);
    formatCombo->addItems({"mp4", "mkv", "avi", "webm","mp3", "wav", "flac", "ogg", "aac"});
    formatCombo->setCurrentText("mp4");

    qualityCombo = new QComboBox(this);
    qualityCombo->addItems({"Без сжатия (высокое качество)","Среднее (рекомендуется)","Сильное (малый размер)"});
    qualityCombo->setCurrentIndex(1);

    bitrateSpin = new QSpinBox(this);
    bitrateSpin->setRange(64, 320);
    bitrateSpin->setSingleStep(32);
    bitrateSpin->setSuffix(" кбит/с");
    bitrateSpin->setValue(192);

    fadeInSpin = new QDoubleSpinBox(this);
    fadeInSpin->setRange(0, 60);
    fadeInSpin->setSuffix(" с");
    fadeInSpin->setDecimals(2);
    fadeInSpin->setValue(1.0);
    fadeInSpin->setToolTip("Длительность плавного появления (fade in)");

    fadeOutSpin = new QDoubleSpinBox(this);
    fadeOutSpin->setRange(0, 60);
    fadeOutSpin->setSuffix(" с");
    fadeOutSpin->setDecimals(2);
    fadeOutSpin->setValue(1.0);
    fadeOutSpin->setToolTip("Длительность плавного затухания (fade out)");

    fadeBtn = new QPushButton("Fade in/out", this);
    trimBtn = new QPushButton("Обрезать", this);
    volumeBtn = new QPushButton("Громкость", this);
    extractBtn = new QPushButton("Извлечь аудио", this);
    convertBtn = new QPushButton("Конвертировать", this);
    compressBtn = new QPushButton("Сжать", this);
    equalizerBtn = new QPushButton("Применить эквалайзер", this);
    grabFrameBtn = new QPushButton("Захватить кадр", this);
    loadWaveBtn = new QPushButton("Загрузить волну", this);

    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);

    waveform  = new WaveformWidget(this);
    equalizer = new EqualizerWidget(this);
    equalizer->setMaximumHeight(190);

    // --- компоновка ---
    QHBoxLayout *fileRow = new QHBoxLayout();
    fileRow->addWidget(new QLabel("Вход:", this));
    fileRow->addWidget(fileLabel, 1);

    QHBoxLayout *outRow = new QHBoxLayout();
    outRow->addWidget(new QLabel("Выход:", this));
    outRow->addWidget(outputEdit, 1);
    outRow->addWidget(browseBtn);

    QHBoxLayout *rangeRow = new QHBoxLayout();
    rangeRow->addWidget(new QLabel("Начало:", this));
    rangeRow->addWidget(startSpin);
    rangeRow->addWidget(new QLabel("Конец:", this));
    rangeRow->addWidget(endSpin);
    rangeRow->addSpacing(20);
    rangeRow->addWidget(new QLabel("Громкость:", this));
    rangeRow->addWidget(volumeCombo);

    QHBoxLayout *formatRow = new QHBoxLayout();
    formatRow->addWidget(new QLabel("Формат:", this));
    formatRow->addWidget(formatCombo);
    formatRow->addSpacing(20);
    formatRow->addWidget(new QLabel("Сжатие:", this));
    formatRow->addWidget(qualityCombo);
    formatRow->addSpacing(20);
    formatRow->addWidget(new QLabel("Битрейт:", this));
    formatRow->addWidget(bitrateSpin);
    formatRow->addSpacing(20);
    formatRow->addWidget(new QLabel("Fade in:", this));
    formatRow->addWidget(fadeInSpin);
    formatRow->addWidget(new QLabel("Fade out:", this));
    formatRow->addWidget(fadeOutSpin);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addWidget(trimBtn);
    btnRow->addWidget(volumeBtn);
    btnRow->addWidget(extractBtn);
    btnRow->addWidget(convertBtn);
    btnRow->addWidget(compressBtn);
    btnRow->addWidget(equalizerBtn);
    btnRow->addWidget(fadeBtn);
    btnRow->addWidget(grabFrameBtn);
    btnRow->addWidget(loadWaveBtn);

    QGroupBox *eqBox = new QGroupBox("Эквалайзер (10 полос)", this);
    QVBoxLayout *eqLay = new QVBoxLayout(eqBox);
    eqLay->addWidget(equalizer);

    QVBoxLayout *main = new QVBoxLayout(this);
    main->addLayout(fileRow);
    main->addLayout(outRow);
    main->addLayout(rangeRow);
    main->addLayout(formatRow);
    main->addLayout(btnRow);
    main->addWidget(progressBar);
    main->addWidget(eqBox);
    main->addWidget(waveform, 1);

    // --- связи ---
    connect(browseBtn,    &QPushButton::clicked, this, &EditorWidget::onBrowseOutput);
    connect(trimBtn,      &QPushButton::clicked, this, &EditorWidget::onTrim);
    connect(volumeBtn,    &QPushButton::clicked, this, &EditorWidget::onVolume);
    connect(extractBtn,   &QPushButton::clicked, this, &EditorWidget::onExtractAudio);
    connect(convertBtn,   &QPushButton::clicked, this, &EditorWidget::onConvert);
    connect(compressBtn,  &QPushButton::clicked, this, &EditorWidget::onCompress);
    connect(equalizerBtn, &QPushButton::clicked, this, &EditorWidget::onApplyEqualizer);
    connect(grabFrameBtn, &QPushButton::clicked, this, &EditorWidget::onGrabFrame);
    connect(loadWaveBtn,  &QPushButton::clicked, this, &EditorWidget::onLoadWaveform);
    connect(fadeBtn, &QPushButton::clicked, this, &EditorWidget::onFade);

    connect(waveform, &WaveformWidget::selectionChanged, this, &EditorWidget::onWaveformSelectionChanged);

    connect(qualityCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &EditorWidget::onQualityChanged);

    if (QStandardPaths::findExecutable("ffmpeg").isEmpty()) {
        QMessageBox::warning(this, "FFmpeg", "FFmpeg не найден. Установите FFmpeg и добавьте его в PATH.");
    }
}

EditorWidget::~EditorWidget() = default;

void EditorWidget::setCurrentFile(const QString &path)
{
    if (waveLoader->isRunning())
        waveLoader->cancel();

    currentFile = path;
    fileLabel->setText(path);
    outputEdit->clear();
    waveform->clear();

    loadWaveBtn->setText("Загрузить волну");
    loadWaveBtn->setEnabled(true);
}

void EditorWidget::setDurationSeconds(double seconds)
{
    duration = seconds;
    startSpin->setRange(0, seconds);
    endSpin->setRange(0, seconds);
    endSpin->setValue(seconds);
}

void EditorWidget::setAudioOnly(bool audioOnly)
{
    // Для аудио захват кадра бессмысленен
    grabFrameBtn->setEnabled(!audioOnly);
    grabFrameBtn->setToolTip(audioOnly ? "Недоступно для аудиофайлов" : "Сохранить кадр из видео");
}

QString EditorWidget::suggestOutputPath(const QString &suffix) const
{
    if (currentFile.isEmpty())
        return {};
    QFileInfo fi(currentFile);
    return fi.absolutePath() + "/" + fi.completeBaseName() + "_" + suffix + "." + fi.suffix();
}
double EditorWidget::probeDuration(const QString &path) const
{
    QProcess proc;
    proc.start("ffprobe",
        {"-v", "error",
        "-show_entries", "format=duration",
        "-of", "default=noprint_wrappers=1:nokey=1",
        path});
    if (!proc.waitForFinished(5000))
        return 0;
    return proc.readAllStandardOutput().trimmed().toDouble();
}
void EditorWidget::onBrowseOutput()
{
    const QString file = QFileDialog::getSaveFileName(this, "Сохранить как", currentFile, "Медиа (*.mp3 *.wav *.flac *.ogg *.aac " "*.mp4 *.mkv *.avi *.webm *.png *.jpg);;" "Все файлы (*.*)");
    if (!file.isEmpty())
        outputEdit->setText(file);
}

void EditorWidget::onTrim()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }
    if (outputEdit->text().isEmpty())
        outputEdit->setText(suggestOutputPath("trim"));

    const double start = startSpin->value();
    const double end   = endSpin->value();
    if (end <= start) {
        QMessageBox::warning(this, "Ошибка", "Конец должен быть больше начала");
        return;
    }

    QStringList args;
    args << "-y" << "-i" << currentFile << "-ss" << QString::number(start, 'f', 3) << "-to" << QString::number(end,   'f', 3) << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, end - start);
}

void EditorWidget::onVolume()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }
    if (outputEdit->text().isEmpty())
        outputEdit->setText(suggestOutputPath("vol"));

    const double vol = volumeCombo->currentText().toDouble();

    QStringList args;
    args << "-y" << "-i" << currentFile << "-filter:a" << QString("volume=%1").arg(vol) << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, duration);
}

void EditorWidget::onExtractAudio()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }
    if (outputEdit->text().isEmpty())
        outputEdit->setText(suggestOutputPath("audio"));

    QStringList args;
    args << "-y" << "-i" << currentFile << "-vn" << "-c:a" << "libmp3lame" << "-b:a" << QString("%1k").arg(bitrateSpin->value()) << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, duration);
}

void EditorWidget::onConvert()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }

    const QString fmt = formatCombo->currentText();

    if (outputEdit->text().isEmpty()) {
        QFileInfo fi(currentFile);
        outputEdit->setText(fi.absolutePath() + "/" + fi.completeBaseName() + "_conv." + fmt);
    }

    QStringList args;
    args << "-y" << "-i" << currentFile;

    if (fmt == "mp3")      args << "-c:a" << "libmp3lame";
    else if (fmt == "aac") args << "-c:a" << "aac";
    else if (fmt == "ogg") args << "-c:a" << "libvorbis";
    else if (fmt == "flac")args << "-c:a" << "flac";

    if (fmt == "mp3" || fmt == "aac" || fmt == "ogg")
        args << "-b:a" << QString("%1k").arg(bitrateSpin->value());

    args << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, duration);
}

void EditorWidget::onCompress()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }

    const QString fmt = formatCombo->currentText();
    const bool isAudio = (fmt == "mp3" || fmt == "aac" || fmt == "ogg" || fmt == "wav" || fmt == "flac");

    if (outputEdit->text().isEmpty()) {
        QFileInfo fi(currentFile);
        outputEdit->setText(fi.absolutePath() + "/" + fi.completeBaseName() + "_compressed." + fmt);
    }

    QStringList args;
    args << "-y" << "-i" << currentFile;

    const int level = qualityCombo->currentIndex();
    const int bitrate = bitrateSpin->value();

    if (isAudio) {
        args << "-b:a" << QString("%1k").arg(bitrate);

        if (fmt == "mp3")      args << "-c:a" << "libmp3lame";
        else if (fmt == "aac") args << "-c:a" << "aac";
        else if (fmt == "ogg") args << "-c:a" << "libvorbis";
        else if (fmt == "flac")args << "-c:a" << "flac";
    } else {
        const int crf = (level == 0) ? 18: (level == 1) ? 26 : 34;
        const QString preset = (level == 0) ? "slow" : (level == 1) ? "medium" : "veryfast";

        args << "-c:v" << "libx264" << "-crf" << QString::number(crf) << "-preset" << preset << "-c:a" << "aac" << "-b:a" << QString("%1k").arg(bitrate);
    }

    args << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, duration);
}

void EditorWidget::onApplyEqualizer()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }

    const QString filter = equalizer->ffmpegFilter();
    if (filter.isEmpty()) {
        QMessageBox::information(this, "Эквалайзер", "Все полосы на нуле — фильтр не применяется.");
        return;
    }

    const QString fmt = formatCombo->currentText();
    const bool isAudioOutput = (fmt == "mp3" || fmt == "wav" || fmt == "flac" || fmt == "ogg" || fmt == "aac");
    const bool lossyAudio = (fmt == "mp3" || fmt == "aac" || fmt == "ogg" || fmt == "mp4" || fmt == "mkv" || fmt == "webm" || fmt == "avi");

    if (outputEdit->text().isEmpty()) {
        QFileInfo fi(currentFile);
        outputEdit->setText(fi.absolutePath() + "/" + fi.completeBaseName() + "_eq." + fmt);
    }

    QStringList args;
    args << "-y" << "-i" << currentFile << "-af" << filter;

    if (isAudioOutput) {
        args << "-vn";
        if (fmt == "mp3")      args << "-c:a" << "libmp3lame";
        else if (fmt == "aac") args << "-c:a" << "aac";
        else if (fmt == "ogg") args << "-c:a" << "libvorbis";
        else if (fmt == "flac")args << "-c:a" << "flac";
    } else {
        args << "-c:v" << "copy" << "-c:a" << "aac";
    }

    if (lossyAudio)
        args << "-b:a" << QString("%1k").arg(bitrateSpin->value());

    args << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, duration);
}
void EditorWidget::onFade()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }

    const double fadeIn  = fadeInSpin->value();
    const double fadeOut = fadeOutSpin->value();

    if (fadeIn <= 0 && fadeOut <= 0) {
        QMessageBox::information(this, "Fade",
                                 "Укажите длительность fade in или fade out больше нуля.");
        return;
    }

    double total = duration;
    if (total <= 0)
        total = probeDuration(currentFile);
    if (total <= 0) {
        QMessageBox::warning(this, "Fade",
                             "Не удалось определить длительность файла.");
        return;
    }

    QStringList filters;
    if (fadeIn > 0) {
        filters << QString("afade=t=in:st=0:d=%1")
        .arg(fadeIn);
    }
    if (fadeOut > 0) {
        double st = total - fadeOut;
        if (st < 0) st = 0;
        filters << QString("afade=t=out:st=%1:d=%2")
                       .arg(st).arg(fadeOut);
    }

    const QString fmt = formatCombo->currentText();
    const bool isAudioOutput = (fmt == "mp3" || fmt == "aac"
        || fmt == "ogg" || fmt == "wav"
        || fmt == "flac");

    if (outputEdit->text().isEmpty()) {
        QFileInfo fi(currentFile);
        outputEdit->setText(fi.absolutePath() + "/"
        + fi.completeBaseName()
        + "_fade." + fmt);
    }

    QStringList args;
    args << "-y"
         << "-i" << currentFile
         << "-af" << filters.join(",");

    if (isAudioOutput) {
        args << "-vn";
        if (fmt == "mp3")      args << "-c:a" << "libmp3lame";
        else if (fmt == "aac") args << "-c:a" << "aac";
        else if (fmt == "ogg") args << "-c:a" << "libvorbis";
        else if (fmt == "flac")args << "-c:a" << "flac";
    } else {
        args << "-c:v" << "copy"
             << "-c:a" << "aac";
    }

    if (fmt == "mp3" || fmt == "aac" || fmt == "ogg"
        || fmt == "mp4" || fmt == "mkv" || fmt == "avi" || fmt == "webm")
        args << "-b:a" << QString("%1k").arg(bitrateSpin->value());

    args << outputEdit->text();

    progressBar->setValue(0);
    ffmpeg->run(args, total);
}

void EditorWidget::onQualityChanged(int index)
{
    const int bitrate = (index == 0) ? 320 : (index == 1) ? 192 : 128;
    bitrateSpin->setValue(bitrate);
}

void EditorWidget::onGrabFrame()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }

    const QString out = QFileDialog::getSaveFileName(this, "Сохранить кадр", "frame.png", "Изображения (*.png *.jpg)");
    if (out.isEmpty())
        return;

    const double sec = startSpin->value();
    if (FrameGrabber::grab(currentFile, sec, out))
        QMessageBox::information(this, "Кадр", "Сохранено: " + out);
    else
        QMessageBox::warning(this, "Кадр", "Не удалось сохранить кадр");
}

void EditorWidget::onLoadWaveform()
{
    if (currentFile.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сначала откройте файл");
        return;
    }
    if (waveLoader->isRunning()) {
        QMessageBox::information(this, "Волна", "Загрузка уже идёт");
        return;
    }

    loadWaveBtn->setEnabled(false);
    loadWaveBtn->setText("Загрузка…");
    waveLoader->load(currentFile);
}

void EditorWidget::onWaveformLoaded(const QVector<qint16> &samples, double totalSec)
{
    waveform->setSamples(samples, totalSec);
    endSpin->setValue(qMin(endSpin->value(), totalSec));
    startSpin->setRange(0, totalSec);
    endSpin->setRange(0, totalSec);

    loadWaveBtn->setText("Загрузить волну");
    loadWaveBtn->setEnabled(true);
}

void EditorWidget::onWaveformFailed(const QString &message)
{
    QMessageBox::warning(this, "Волна", "Не удалось извлечь PCM:\n" + message);
    loadWaveBtn->setText("Загрузить волну");
    loadWaveBtn->setEnabled(true);
}

void EditorWidget::onWaveformSelectionChanged(double start, double end)
{
    startSpin->setValue(start);
    endSpin->setValue(end);
}

void EditorWidget::onFfmpegProgress(int percent)
{
    progressBar->setValue(percent);
}

void EditorWidget::onFfmpegFinished(bool ok, const QString &message)
{
    if (ok) {
        progressBar->setValue(100);
        QMessageBox::information(this, "Готово", "Операция завершена");
    } else {
        QMessageBox::critical(this, "Ошибка FFmpeg", message);
    }
}
