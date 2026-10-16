#pragma once

#include <QPoint>
#include <QDateTime>
#include <QString>
#include <QVector>
#include <QWidget>

class QMouseEvent;
class QWheelEvent;

struct Candlestick {
    QDateTime timestamp;
    double open = 0.0;
    double high = 0.0;
    double low = 0.0;
    double close = 0.0;
    double quantity = 0.0;
    double volume = 0.0;
    QString label;
};

class CandlestickChart : public QWidget {
    Q_OBJECT

public:
    explicit CandlestickChart(QWidget* parent = nullptr);

    void setCandles(const QVector<Candlestick>& candles);
    void setTitle(const QString& title);
    void setShowVolume(bool visible);
    void setShowGrid(bool visible);
    void resetView();

signals:
    void candleHovered(int index);
    void candleSelected(int index);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    void generateDemoData();
    void clampView();
    int candleAtPosition(int x) const;
    QString candleSummary(int index) const;

private:
    QVector<Candlestick> m_candles;
    QString m_title = "Candlestick chart";
    int m_firstCandle = 0;
    int m_visibleCandleCount = 48;
    int m_hoveredCandle = -1;
    int m_lastMouseX = 0;
    int m_pressMouseX = 0;
    QPoint m_hoverPosition;
    bool m_dragging = false;
    bool m_showVolume = true;
    bool m_showGrid = true;
};
