#ifndef WAVEFORMWIDGET_H
#define WAVEFORMWIDGET_H

#include <QWidget>
#include <QVector>

class WaveformWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WaveformWidget(QWidget *parent = nullptr);

    void setSamples(const QVector<qint16> &samples, double totalSeconds);
    void clear();

    double selectionStartSec() const;
    double selectionEndSec() const;

signals:
    void selectionChanged(double startSec, double endSec);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QVector<qint16> samples;
    double totalSeconds = 0;
    int selStart = 0;
    int selEnd = 0;
    bool selecting = false;
};

#endif
