#include "WaveformLoader.h"
#include <QDir>
#include <QFile>
#include <cstring>

WaveformLoader::WaveformLoader(QObject *parent) : QObject(parent)
{
    process = new QProcess(this);

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &WaveformLoader::onFinished);

    connect(process, &QProcess::errorOccurred, this, &WaveformLoader::onError);
}

bool WaveformLoader::isRunning() const
{
    return process->state() != QProcess::NotRunning;
}

void WaveformLoader::load(const QString &filePath)
{
    if (isRunning()) {
        emit failed("Загрузка уже идёт");
        return;
    }

    tmpPath = QDir::tempPath() + "/waveform.pcm";

    QStringList args;
    args << "-y" << "-i" << filePath << "-ac" << "1" << "-ar" << "8000" << "-f" << "s16le" << "-acodec" << "pcm_s16le" << tmpPath;

    process->start("ffmpeg", args);
}

void WaveformLoader::cancel()
{
    if (process->state() != QProcess::NotRunning) {
        process->kill();
        if (!process->waitForFinished(500)) {
            process->terminate();
            process->waitForFinished(500);
        }
    }
    if (!tmpPath.isEmpty())
        QFile::remove(tmpPath);
}

void WaveformLoader::onFinished(int exitCode, QProcess::ExitStatus status)
{
    if (status != QProcess::NormalExit || exitCode != 0) {
        const QString err =
            QString::fromLocal8Bit(process->readAllStandardError());
        QFile::remove(tmpPath);
        emit failed(err.isEmpty() ? "FFmpeg завершился с ошибкой" : err);
        return;
    }

    QFile f(tmpPath);
    if (!f.open(QIODevice::ReadOnly)) {
        QFile::remove(tmpPath);
        emit failed("Не удалось открыть временный файл PCM");
        return;
    }

    const QByteArray raw = f.readAll();
    f.close();
    QFile::remove(tmpPath);

    const int sampleCount = raw.size() / 2;
    QVector<qint16> samples(sampleCount);
    std::memcpy(samples.data(), raw.constData(), sampleCount * sizeof(qint16));

    const double totalSec = samples.size() / 8000.0;
    emit loaded(samples, totalSec);
}

void WaveformLoader::onError(QProcess::ProcessError err)
{
    if (err == QProcess::FailedToStart) {
        QFile::remove(tmpPath);
        emit failed("Не удалось запустить FFmpeg. " "Проверьте, что он установлен и доступен в PATH.");
    }
}
