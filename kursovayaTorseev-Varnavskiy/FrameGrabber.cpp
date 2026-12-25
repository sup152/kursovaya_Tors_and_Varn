#include "FrameGrabber.h"
#include <QProcess>
#include <QFile>

bool FrameGrabber::grab(const QString &videoPath, double seconds, const QString &outPath)
{
    QStringList args;
    args << "-y" << "-ss" << QString::number(seconds, 'f', 3) << "-i" << videoPath << "-frames:v" << "1" << outPath;

    QProcess process;
    process.start("ffmpeg", args);
    if (!process.waitForFinished(15000)) return false;

    return process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0 && QFile::exists(outPath);
}
