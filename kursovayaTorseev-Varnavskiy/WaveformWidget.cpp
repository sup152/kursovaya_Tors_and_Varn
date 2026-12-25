#include "WaveformWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <utility>

WaveformWidget::WaveformWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(120);
    setMouseTracking(true);
}

void WaveformWidget::setSamples(const QVector<qint16> &samples1, double totalSeconds)
{
    samples = samples1;
    totalSeconds = totalSeconds;
    selStart = 0;
    selEnd = 0;
    update();
}

void WaveformWidget::clear()
{
    samples.clear();
    totalSeconds = 0;
    selStart = selEnd = 0;
    update();
}

double WaveformWidget::selectionStartSec() const
{
    if (samples.isEmpty() || width() == 0) return 0;
    return double(selStart) / width() * totalSeconds;
}

double WaveformWidget::selectionEndSec() const
{
    if (samples.isEmpty() || width() == 0) return 0;
    return double(selEnd) / width() * totalSeconds;
}

void WaveformWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), palette().base());

    if (samples.isEmpty()) {
        p.drawText(rect(), Qt::AlignCenter, "волновая форма не загружена");
        return;
    }

    const int w = width(), h = height(), mid = h / 2;
    const int step = qMax(1, samples.size() / qMax(1, w));

    p.setPen(palette().highlight().color());
    for (int x = 0; x < w; ++x) {
        qint16 mn = 0, mx = 0;
        const int begin = x * step;
        const int end = qMin(begin + step, samples.size());
        for (int i = begin; i < end; ++i) {
            mn = qMin(mn, samples[i]);
            mx = qMax(mx, samples[i]);
        }
        const int y1 = mid - int(mx / 32768.0 * mid);
        const int y2 = mid - int(mn / 32768.0 * mid);
        p.drawLine(x, y1, x, y2);
    }

    if (selEnd > selStart) {
        p.fillRect(QRect(selStart, 0, selEnd - selStart, h), QColor(0, 120, 215, 80));
    }
}

void WaveformWidget::mousePressEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton) {
        selecting = true;
        selStart = e->pos().x();
        selEnd = selStart;
        update();
    }
}

void WaveformWidget::mouseMoveEvent(QMouseEvent *e)
{
    if (selecting) {
        selEnd = e->pos().x();
        update();
    }
}

void WaveformWidget::mouseReleaseEvent(QMouseEvent *e)
{
    if (selecting && e->button() == Qt::LeftButton) {
        selecting = false;
        if (selEnd < selStart) std::swap(selStart, selEnd);
        emit selectionChanged(selectionStartSec(), selectionEndSec());
    }
}
