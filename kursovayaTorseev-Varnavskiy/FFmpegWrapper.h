#ifndef FFMPEGWRAPPER_H
#define FFMPEGWRAPPER_H

#include <QObject>
#include <QProcess>
#include <QStringList>

class FFmpegWrapper : public QObject
{
    Q_OBJECT
public:
    explicit FFmpegWrapper(QObject *parent = nullptr);

    bool isRunning() const;
    void run(const QStringList &args, double totalSeconds = 0);

signals:
    void progress(int percent);
    void finished(bool ok, const QString &message);

private slots:
    void onReadyReadStandardError();
    void onProcessFinished(int exitCode, QProcess::ExitStatus status);

private:
    QProcess *process = nullptr;
    double totalSeconds = 0;
    QString stderrBuffer;
};

#endif
