#include "candlestick_chart.h"

#include <QMouseEvent>
#include <QDate>
#include <QTime>
#include <QPainter>
#include <QRandomGenerator>
#include <QToolTip>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>

namespace {

constexpr int kLeftMargin = 68;
constexpr int kTopMargin = 32;
constexpr int kRightMargin = 66;
constexpr int kBottomMargin = 46;

struct PriceScale {
    double minimum = 0.0;
    double maximum = 1.0;
    double step = 0.2;
};

double randomSigned(QRandomGenerator& generator)
{
    return generator.generateDouble() * 2.0 - 1.0;
}

QDateTime nextMarketTimestamp(const QDateTime& current)
{
    auto next = current.addSecs(30 * 60);
    if (next.time() >= QTime(16, 0)) {
        next = QDateTime(next.date().addDays(1), QTime(9, 30));
    }
    while (next.date().dayOfWeek() >= 6) {
        next = QDateTime(next.date().addDays(1), QTime(9, 30));
    }
    return next;
}

PriceScale makeNicePriceScale(double minimum, double maximum)
{
    const double range = std::max(0.001, maximum - minimum);
    const double roughStep = range / 5.0;
    const double magnitude = std::pow(10.0, std::floor(std::log10(roughStep)));
    const double normalized = roughStep / magnitude;

    double niceStep = 1.0;
    if (normalized > 5.0) {
        niceStep = 10.0;
    } else if (normalized > 2.0) {
        niceStep = 5.0;
    } else if (normalized > 1.0) {
        niceStep = 2.0;
    }
    niceStep *= magnitude;

    return {
        std::floor(minimum / niceStep) * niceStep,
        std::ceil(maximum / niceStep) * niceStep,
        niceStep
    };
}

} // namespace

CandlestickChart::CandlestickChart(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("candlestickChart");
    setMinimumSize(560, 320);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    generateDemoData();
}

void CandlestickChart::setCandles(const QVector<Candlestick>& candles)
{
    m_candles = candles;
    resetView();
}

void CandlestickChart::setTitle(const QString& title)
{
    m_title = title;
    update();
}

void CandlestickChart::setShowVolume(bool visible)
{
    m_showVolume = visible;
    update();
}

void CandlestickChart::setShowGrid(bool visible)
{
    m_showGrid = visible;
    update();
}

void CandlestickChart::resetView()
{
    const int candleCount = static_cast<int>(m_candles.size());
    m_visibleCandleCount = std::min(48, std::max(1, candleCount));
    m_firstCandle = std::max(0, candleCount - m_visibleCandleCount);
    m_hoveredCandle = -1;
    update();
}

void CandlestickChart::generateDemoData()
{
    QRandomGenerator generator(0x5EED1234u);
    double price = 100.0;
    QDateTime timestamp(QDate(2025, 1, 6), QTime(9, 30));

    m_candles.reserve(140);
    for (int i = 0; i < 140; ++i) {
        const double wave = std::sin(static_cast<double>(i) / 12.0) * 0.55;
        const double trend = i < 35 ? 0.22 : (i < 78 ? 0.05 : -0.10);
        const double volatility = i > 92 && i < 112 ? 2.1 : 1.15;
        const double open = price;
        const double change = trend + wave + randomSigned(generator) * volatility;
        const double close = std::max(8.0, open + change);
        const double wick = 0.35 + generator.generateDouble() * volatility * 0.7;

        Candlestick candle;
        candle.timestamp = timestamp;
        candle.open = open;
        candle.close = close;
        candle.high = std::max(open, close) + wick;
        candle.low = std::max(
            1.0,
            std::min(open, close) - wick * (0.8 + generator.generateDouble() * 0.5));
        candle.quantity = 1200.0 + generator.generateDouble() * 2800.0 + std::abs(change) * 180.0;
        candle.volume = 35.0 + generator.generateDouble() * 55.0 + std::abs(change) * 24.0;
        m_candles.push_back(candle);
        price = close;
        timestamp = nextMarketTimestamp(timestamp);
    }

    resetView();
}

void CandlestickChart::clampView()
{
    const int candleCount = static_cast<int>(m_candles.size());
    const int minimumVisible = std::min(12, std::max(1, candleCount));
    const int maximumVisible = std::max(minimumVisible, candleCount);
    m_visibleCandleCount = std::clamp(
        m_visibleCandleCount,
        minimumVisible,
        maximumVisible);
    const int maxFirst = std::max(0, candleCount - m_visibleCandleCount);
    m_firstCandle = std::clamp(m_firstCandle, 0, maxFirst);
}

int CandlestickChart::candleAtPosition(int x) const
{
    const int chartWidth = width() - kLeftMargin - kRightMargin;
    if (chartWidth <= 0 || x < kLeftMargin || x > width() - kRightMargin) {
        return -1;
    }

    const double candleSlot = chartWidth / static_cast<double>(m_visibleCandleCount);
    const int localIndex = static_cast<int>((x - kLeftMargin) / candleSlot);
    const int index = m_firstCandle + localIndex;
    return index >= 0 && index < m_candles.size() ? index : -1;
}

QString CandlestickChart::candleSummary(int index) const
{
    if (index < 0 || index >= m_candles.size()) {
        return {};
    }

    const Candlestick& candle = m_candles.at(index);
    const QString timestamp = candle.timestamp.isValid()
        ? candle.timestamp.toString("dd MMM yyyy  HH:mm")
        : (candle.label.isEmpty() ? QString("Candle %1").arg(index + 1) : candle.label);
    return QString("%1\nOpen      %2\nHigh      %3\nLow       %4\nClose     %5\nQuantity  %6\nVolume    %7")
        .arg(timestamp)
        .arg(candle.open, 0, 'f', 2)
        .arg(candle.high, 0, 'f', 2)
        .arg(candle.low, 0, 'f', 2)
        .arg(candle.close, 0, 'f', 2)
        .arg(candle.quantity, 0, 'f', 0)
        .arg(candle.volume, 0, 'f', 0);
}

void CandlestickChart::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF plotRect(
        kLeftMargin,
        kTopMargin,
        width() - kLeftMargin - kRightMargin,
        height() - kTopMargin - kBottomMargin);

    painter.fillRect(rect(), QColor("#111820"));
    painter.setPen(QColor("#d8e4ef"));
    painter.drawText(16, 20, m_title);
    painter.setPen(QColor("#7f93a7"));
    painter.drawText(16, height() - 12,
                     "Drag to pan  •  Scroll to zoom  •  Hover for OHLCV  •  Double-click to reset");

    if (m_candles.isEmpty() || plotRect.width() <= 0 || plotRect.height() <= 0) {
        return;
    }

    const int candleCount = static_cast<int>(m_candles.size());
    const int lastCandle = std::min(candleCount, m_firstCandle + m_visibleCandleCount);
    double visibleMinimum = m_candles.at(m_firstCandle).low;
    double visibleMaximum = m_candles.at(m_firstCandle).high;
    double maxVolume = 1.0;
    for (int i = m_firstCandle; i < lastCandle; ++i) {
        visibleMinimum = std::min(visibleMinimum, m_candles.at(i).low);
        visibleMaximum = std::max(visibleMaximum, m_candles.at(i).high);
        maxVolume = std::max(maxVolume, m_candles.at(i).volume);
    }

    const double volumeHeight = m_showVolume
        ? std::min(58.0, plotRect.height() * 0.22)
        : 0.0;
    const QRectF priceRect = plotRect.adjusted(0, 0, 0, -volumeHeight);
    const QRectF volumeRect(
        plotRect.left(),
        priceRect.bottom() + 8,
        plotRect.width(),
        std::max(0.0, volumeHeight - 8));
    const PriceScale scale = makeNicePriceScale(visibleMinimum, visibleMaximum);
    const double priceRange = std::max(0.001, scale.maximum - scale.minimum);
    const auto priceToY = [&](double value) {
        return priceRect.bottom() -
               (value - scale.minimum) / priceRange * priceRect.height();
    };

    const double candleSlot = plotRect.width() / static_cast<double>(m_visibleCandleCount);
    const double bodyWidth = std::max(2.0, candleSlot * 0.62);

    if (m_showGrid) {
        painter.setPen(QColor("#263441"));
        for (double value = scale.minimum;
             value <= scale.maximum + scale.step * 0.5;
             value += scale.step) {
            const double y = priceToY(value);
            painter.drawLine(QPointF(priceRect.left(), y), QPointF(priceRect.right(), y));
            painter.setPen(QColor("#8ca0b2"));
            painter.drawText(5, y + 4, QString::number(value, 'f', 2));
            painter.setPen(QColor("#263441"));
        }

        const int xTickEvery = std::max(1, m_visibleCandleCount / 6);
        for (int index = m_firstCandle; index < lastCandle; ++index) {
            const int localIndex = index - m_firstCandle;
            if (localIndex % xTickEvery != 0) {
                continue;
            }

            const double x = plotRect.left() + (localIndex + 0.5) * candleSlot;
            painter.drawLine(QPointF(x, priceRect.top()), QPointF(x, plotRect.bottom()));
            const Candlestick& candle = m_candles.at(index);
            const QString label = candle.timestamp.isValid()
                ? candle.timestamp.toString("dd MMM\nHH:mm")
                : (candle.label.isEmpty() ? QString::number(index + 1) : candle.label);
            painter.setPen(QColor("#8ca0b2"));
            painter.drawText(QRectF(x - candleSlot * 1.5,
                                    plotRect.bottom() + 6,
                                    candleSlot * 3.0,
                                    32),
                             Qt::AlignHCenter | Qt::TextWordWrap,
                             label);
            painter.setPen(QColor("#263441"));
        }
    }

    for (int index = m_firstCandle; index < lastCandle; ++index) {
        const Candlestick& candle = m_candles.at(index);
        const double localIndex = index - m_firstCandle + 0.5;
        const double x = plotRect.left() + localIndex * candleSlot;
        const bool rising = candle.close >= candle.open;
        const QColor color = rising ? QColor("#55d69a") : QColor("#ed7183");

        painter.setPen(QPen(color, 1.0));
        painter.drawLine(QPointF(x, priceToY(candle.high)),
                         QPointF(x, priceToY(candle.low)));

        const double bodyTop = priceToY(std::max(candle.open, candle.close));
        const double bodyBottom = priceToY(std::min(candle.open, candle.close));
        const QRectF body(x - bodyWidth / 2.0,
                          bodyTop,
                          bodyWidth,
                          std::max(1.5, bodyBottom - bodyTop));
        painter.fillRect(body, color);
        painter.setPen(QPen(color, 1.0));
        painter.drawRect(body);

        if (m_showVolume && volumeRect.height() > 0) {
            const double volumeRatio = candle.volume / maxVolume;
            const QRectF volumeBar(
                x - bodyWidth / 2.0,
                volumeRect.bottom() - volumeRatio * volumeRect.height(),
                bodyWidth,
                volumeRatio * volumeRect.height());
            painter.fillRect(volumeBar,
                             QColor(color.red(), color.green(), color.blue(), 95));
        }
    }

    if (m_hoveredCandle >= m_firstCandle && m_hoveredCandle < lastCandle) {
        const int localIndex = m_hoveredCandle - m_firstCandle;
        const double x = plotRect.left() + (localIndex + 0.5) * candleSlot;
        const double cursorY = std::clamp(
            static_cast<double>(m_hoverPosition.y()),
            priceRect.top(),
            priceRect.bottom());
        const double cursorPrice = scale.maximum -
            (cursorY - priceRect.top()) / priceRect.height() * priceRange;

        painter.setPen(QPen(QColor("#b8d8ed"), 1.0, Qt::DashLine));
        painter.drawLine(QPointF(x, priceRect.top()), QPointF(x, priceRect.bottom()));
        painter.drawLine(QPointF(priceRect.left(), cursorY), QPointF(priceRect.right(), cursorY));

        const QString priceLabel = QString::number(cursorPrice, 'f', 2);
        painter.setBrush(QColor("#263d4d"));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(QRectF(priceRect.right() + 4, cursorY - 11, 58, 22), 4, 4);
        painter.setPen(QColor("#d8e4ef"));
        painter.drawText(QRectF(priceRect.right() + 4, cursorY - 8, 58, 16),
                         Qt::AlignCenter,
                         priceLabel);

        const QString summary = candleSummary(m_hoveredCandle);
        const QSize textSize = QFontMetrics(painter.font()).boundingRect(
            QRect(0, 0, 190, 120), Qt::TextWordWrap, summary).size();
        const double popupWidth = std::max(164, textSize.width() + 22);
        const double popupHeight = textSize.height() + 18;
        const double popupX = m_hoverPosition.x() + 16 + popupWidth > width()
            ? m_hoverPosition.x() - popupWidth - 16
            : m_hoverPosition.x() + 16;
        const double popupY = std::clamp(
            static_cast<double>(m_hoverPosition.y()) - popupHeight - 12,
            8.0,
            std::max(8.0, height() - popupHeight - 8.0));
        const QRectF popupRect(popupX, popupY, popupWidth, popupHeight);

        painter.setBrush(QColor("#1b2732"));
        painter.setPen(QPen(QColor("#557b94"), 1.0));
        painter.drawRoundedRect(popupRect, 6, 6);
        painter.setPen(QColor("#d8e4ef"));
        painter.drawText(popupRect.adjusted(11, 8, -11, -8),
                         Qt::TextWordWrap,
                         summary);
    }

    painter.setPen(QColor("#415467"));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(plotRect);
}

void CandlestickChart::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_lastMouseX = event->position().x();
        m_pressMouseX = m_lastMouseX;
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void CandlestickChart::mouseMoveEvent(QMouseEvent* event)
{
    const int currentX = event->position().x();
    m_hoverPosition = event->position().toPoint();

    if (!m_dragging) {
        const int hovered = candleAtPosition(currentX);
        if (hovered != m_hoveredCandle) {
            m_hoveredCandle = hovered;
            emit candleHovered(m_hoveredCandle);
        }
        update();
        if (m_hoveredCandle >= 0) {
            QToolTip::showText(mapToGlobal(m_hoverPosition),
                               candleSummary(m_hoveredCandle),
                               this);
        }
        event->accept();
        return;
    }

    const int deltaX = currentX - m_lastMouseX;
    const int chartWidth = std::max(1, width() - kLeftMargin - kRightMargin);
    const int candleDelta = qRound(
        -static_cast<double>(deltaX) * m_visibleCandleCount / chartWidth);
    if (candleDelta != 0) {
        m_firstCandle += candleDelta;
        m_lastMouseX = currentX;
        clampView();
        m_hoveredCandle = candleAtPosition(currentX);
        update();
    }
    event->accept();
}

void CandlestickChart::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        const int releasedX = event->position().x();
        const bool wasClick = std::abs(releasedX - m_pressMouseX) <= 3;
        m_dragging = false;
        unsetCursor();

        if (wasClick) {
            const int selected = candleAtPosition(releasedX);
            if (selected >= 0) {
                emit candleSelected(selected);
            }
        }
        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

void CandlestickChart::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        resetView();
        event->accept();
        return;
    }

    QWidget::mouseDoubleClickEvent(event);
}

void CandlestickChart::wheelEvent(QWheelEvent* event)
{
    if (m_candles.isEmpty()) {
        QWidget::wheelEvent(event);
        return;
    }

    const int chartWidth = std::max(1, width() - kLeftMargin - kRightMargin);
    const double cursorRatio = std::clamp(
        (event->position().x() - kLeftMargin) / static_cast<double>(chartWidth),
        0.0,
        1.0);
    const double anchor = m_firstCandle + cursorRatio * m_visibleCandleCount;
    const int steps = event->angleDelta().y() > 0 ? 1 : -1;
    const double zoomFactor = steps > 0 ? 0.78 : 1.28;
    const int candleCount = static_cast<int>(m_candles.size());
    const int minimumVisible = std::min(12, std::max(1, candleCount));
    const int maximumVisible = std::max(minimumVisible, candleCount);
    const int newVisibleCount = std::clamp(
        qRound(m_visibleCandleCount * zoomFactor),
        minimumVisible,
        maximumVisible);

    m_visibleCandleCount = newVisibleCount;
    m_firstCandle = qRound(anchor - cursorRatio * m_visibleCandleCount);
    clampView();
    update();
    event->accept();
}

void CandlestickChart::leaveEvent(QEvent* event)
{
    m_hoveredCandle = -1;
    QToolTip::hideText();
    update();
    QWidget::leaveEvent(event);
}
