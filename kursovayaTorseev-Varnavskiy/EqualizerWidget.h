#ifndef EQUALIZERWIDGET_H
#define EQUALIZERWIDGET_H

#include <QWidget>
#include <QVector>

class QSlider;
class QComboBox;
class QLabel;

class EqualizerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit EqualizerWidget(QWidget *parent = nullptr);

    QVector<int> bandGains() const;   // 10 полос, dB
    QString ffmpegFilter() const;     // строка для -af
    bool isFlat() const;

signals:
    void equalizerChanged();

private slots:
    void onPresetChanged(int index);
    void onSliderChanged();

private:
    static const QVector<int> kFreqs;
    static const QVector<QPair<QString, QVector<int>>> kPresets;

    QVector<QSlider*> sliders;
    QVector<QLabel*>  valueLabels;
    QComboBox *presetCombo = nullptr;
    bool updating = false;
};

#endif
