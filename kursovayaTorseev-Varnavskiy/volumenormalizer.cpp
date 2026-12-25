#include "volumenormalizer.h"
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonObject>
#include <cmath>
#include <algorithm>

VolumeNormalizer::VolumeNormalizer(QObject *parent) : QObject(parent) {
    process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
}

void VolumeNormalizer::analyze(const QUrl &url) {
    if (!enabled || !url.isLocalFile()) {
        emit gainCalculated(1.0f);
        return;
    }

    QString filePath = url.toLocalFile();

    // Если файл уже анализировался — берем значение из кэша мгновенно
    if (cache.contains(filePath)) {
        emit gainCalculated(cache.value(filePath));
        return;
    }

    if (process->state() != QProcess::NotRunning) {
        process->kill();
        process->waitForFinished(100);
    }

    disconnect(process, nullptr, this, nullptr);
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, filePath](int, QProcess::ExitStatus) {
                parseFfmpegOutput(QString::fromUtf8(process->readAll()), filePath);
            });

    // Запускаем быстрый проход loudnorm без декодирования видео (-vn)
    QStringList args = {"-hide_banner", "-nostats", "-i", filePath, "-vn", "-af", "loudnorm=print_format=json", "-f", "null", "-"};

    process->start("ffmpeg", args);
}

void VolumeNormalizer::parseFfmpegOutput(const QString &output, const QString &filePath) {

    QRegularExpression regex(R"(\{\s*"input_i"\s*:.*?\})", QRegularExpression::DotMatchesEverythingOption);
    QRegularExpressionMatch match = regex.match(output);

    if (!match.hasMatch()) {
        emit gainCalculated(1.0f);
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(match.captured(0).toUtf8());
    QJsonObject obj = doc.object();

    bool ok = false;
    double inputLufs = obj.value("input_i").toString().toDouble(&ok);


    if ((!ok) || (inputLufs < -70.0) || (inputLufs > 0.0)) {
        emit gainCalculated(1.0f);
        return;
    }

    double diffDb = targetLufs - inputLufs;
    float multiplier = static_cast<float>(std::pow(10.0, diffDb / 20.0));

    multiplier = std::clamp(multiplier, 0.2f, 2.5f);

    cache.insert(filePath, multiplier);
    emit gainCalculated(multiplier);
}
