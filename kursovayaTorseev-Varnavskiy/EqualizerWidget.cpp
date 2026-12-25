#include "EqualizerWidget.h"

#include <QSlider>
#include <QComboBox>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSignalBlocker>

const QVector<int> EqualizerWidget::kFreqs = {31, 62, 125, 250, 500, 1000, 2000, 4000, 8000, 16000};

const QVector<QPair<QString, QVector<int>>> EqualizerWidget::kPresets = {
    {"Flat",      { 0,  0,  0,  0,  0,  0,  0,  0,  0,  0}},
    {"Rock",      { 5,  4,  3,  1, -1, -1,  1,  3,  4,  5}},
    {"Pop",       {-1,  2,  4,  4,  2,  0, -1, -1, -1, -1}},
    {"Jazz",      { 3,  2,  1,  2, -1, -1,  0,  1,  2,  3}},
    {"Classical", { 4,  3,  2,  1, -1, -1,  0,  2,  3,  4}},
    {"Bass",      { 8,  7,  5,  3,  1,  0,  0,  0,  0,  0}},
    {"Vocal",     {-2, -1,  0,  3,  5,  5,  4,  3,  1,  0}},
    {"Treble",    { 0,  0,  0,  0,  0,  1,  3,  5,  7,  8}},
    };

EqualizerWidget::EqualizerWidget(QWidget *parent) : QWidget(parent)
{
    presetCombo = new QComboBox(this);
    for (const auto &p : kPresets) presetCombo->addItem(p.first);
    presetCombo->addItem("Custom");
    presetCombo->setCurrentIndex(0);

    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->addWidget(new QLabel("Пресет:", this));
    topRow->addWidget(presetCombo);
    topRow->addStretch();

    QHBoxLayout *bandsRow = new QHBoxLayout();
    bandsRow->setSpacing(4);

    for (int i = 0; i < kFreqs.size(); ++i) {
        QVBoxLayout *bandCol = new QVBoxLayout();

        QLabel *freqLabel = new QLabel(QString::number(kFreqs[i]), this);
        freqLabel->setAlignment(Qt::AlignCenter);

        QSlider *slider = new QSlider(Qt::Vertical, this);
        slider->setRange(-20, 20);
        slider->setValue(0);
        slider->setTickPosition(QSlider::TicksBothSides);
        slider->setTickInterval(10);
        slider->setMinimumHeight(120);

        QLabel *valLabel = new QLabel("0 дБ", this);
        valLabel->setAlignment(Qt::AlignCenter);

        bandCol->addWidget(valLabel);
        bandCol->addWidget(slider, 1);
        bandCol->addWidget(freqLabel);

        bandsRow->addLayout(bandCol);

        sliders.append(slider);
        valueLabels.append(valLabel);

        connect(slider, &QSlider::valueChanged, this, &EqualizerWidget::onSliderChanged);
    }

    QVBoxLayout *main = new QVBoxLayout(this);
    main->addLayout(topRow);
    main->addLayout(bandsRow);

    connect(presetCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &EqualizerWidget::onPresetChanged);
}

QVector<int> EqualizerWidget::bandGains() const
{
    QVector<int> g(sliders.size());
    for (int i = 0; i < sliders.size(); ++i) g[i] = sliders[i]->value();
    return g;
}

QString EqualizerWidget::ffmpegFilter() const
{
    QStringList parts;
    for (int i = 0; i < sliders.size(); ++i) {
        const int gain = sliders[i]->value();
        if (gain == 0)
            continue;
        parts << QString("equalizer=f=%1:t=q:w=1:g=%2").arg(kFreqs[i]).arg(gain);
    }
    return parts.join(",");
}

bool EqualizerWidget::isFlat() const
{
    for (auto *s : sliders)
        if (s->value() != 0)
            return false;
    return true;
}

void EqualizerWidget::onPresetChanged(int index)
{
    if (index < 0 || index >= kPresets.size())
        return; // Custom

    updating = true;
    const auto &gains = kPresets[index].second;
    for (int i = 0; i < sliders.size(); ++i) sliders[i]->setValue(gains[i]);
    updating = false;

    emit equalizerChanged();
}

void EqualizerWidget::onSliderChanged()
{
    if (updating)
        return;

    for (int i = 0; i < sliders.size(); ++i) {
        const int v = sliders[i]->value();
        valueLabels[i]->setText(QString("%1 дБ").arg(v));
    }

    int matched = -1;
    for (int p = 0; p < kPresets.size(); ++p) {
        bool ok = true;
        for (int i = 0; i < sliders.size(); ++i) {
            if (sliders[i]->value() != kPresets[p].second[i]) {
                ok = false;
                break;
            }
        }
        if (ok) { matched = p; break; }
    }

    {
        QSignalBlocker blocker(presetCombo);
        presetCombo->setCurrentIndex(matched >= 0 ? matched : kPresets.size());
    }

    emit equalizerChanged();
}
