#ifndef WAVEFORMLOADER_H
#define WAVEFORMLOADER_H

#include <QObject>
#include <QVector>
#include <QProcess>
#include <QString>

class WaveformLoader : public QObject
{
    Q_OBJECT
public:
    explicit WaveformLoader(QObject *parent = nullptr);

    bool isRunning() const;
    void load(const QString &filePath);
    void cancel();

signals:
    void loaded(const QVector<qint16> &samples, double totalSeconds);
    void failed(const QString &message);

private slots:
    void onFinished(int exitCode, QProcess::ExitStatus status);
    void onError(QProcess::ProcessError err);

private:
    QProcess *process = nullptr;
    QString tmpPath;
};

#endif
