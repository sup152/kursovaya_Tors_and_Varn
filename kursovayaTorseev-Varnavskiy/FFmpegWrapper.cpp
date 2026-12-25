#include "FFmpegWrapper.h"
#include <QRegularExpression>

FFmpegWrapper::FFmpegWrapper(QObject *parent) : QObject(parent)
{
    process = new QProcess(this);
    connect(process, &QProcess::readyReadStandardError, this, &FFmpegWrapper::onReadyReadStandardError);
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &FFmpegWrapper::onProcessFinished);
}

bool FFmpegWrapper::isRunning() const
{
    return process->state() != QProcess::NotRunning;
}

void FFmpegWrapper::run(const QStringList &args, double totalSeconds)
{
    if (isRunning()) return;
    totalSeconds = totalSeconds;
    stderrBuffer.clear();
    process->start("ffmpeg", args);
}

void FFmpegWrapper::onReadyReadStandardError()
{
    const QString text = QString::fromLocal8Bit(process->readAllStandardError());
    stderrBuffer += text;

    QRegularExpression re("time=(\\d+):(\\d+):(\\d+\\.\\d+)");
    auto it = re.globalMatch(stderrBuffer);
    QRegularExpressionMatch last;
    while (it.hasNext()) last = it.next();

    if (last.hasMatch() && totalSeconds > 0) {
        const int h = last.captured(1).toInt();
        const int m = last.captured(2).toInt();
        const double s = last.captured(3).toDouble();
        const double current = h * 3600 + m * 60 + s;
        emit progress(qBound(0, int(current / totalSeconds * 100.0), 100));
    }
}

void FFmpegWrapper::onProcessFinished(int exitCode, QProcess::ExitStatus status)
{
    const bool ok = (status == QProcess::NormalExit && exitCode == 0);
    if (ok)
        emit finished(true, "Готово");
    else
        emit finished(false, QString::fromLocal8Bit(process->readAllStandardError()));
}
