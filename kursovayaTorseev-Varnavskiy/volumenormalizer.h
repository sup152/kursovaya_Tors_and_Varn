#ifndef VOLUMENORMALIZER_H
#define VOLUMENORMALIZER_H

#include <QObject>
#include <QProcess>
#include <QUrl>
#include <QHash>

class VolumeNormalizer : public QObject
{
    Q_OBJECT
public:
    explicit VolumeNormalizer(QObject *parent = nullptr);
    void analyze(const QUrl &url);
    void setEnabled(bool enabled) { enabled = enabled; }
    bool isEnabled() const { return enabled; }
    void setTargetLufs(double target) { targetLufs = target; }
signals:
    void gainCalculated(float multiplier);
private:
    void parseFfmpegOutput(const QString &output, const QString &filePath);

    QProcess *process = nullptr;
    bool enabled = true;
    double targetLufs = -16.0;
    QHash<QString, float> cache;
};

#endif
