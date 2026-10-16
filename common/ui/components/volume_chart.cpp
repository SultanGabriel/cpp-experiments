#include "volume_chart.h"

#include <QDate>
#include <QMouseEvent>
#include <QPainter>
#include <QRandomGenerator>
#include <QTime>
#include <QToolTip>
#include <QWheelEvent>

#include <algorithm>
#include <cmath>

namespace {

constexpr int kLeftMargin = 74;
constexpr int kTopMargin = 32;
constexpr int kRightMargin = 66;
constexpr int kBottomMargin = 46;

struct QuantityScale {
    double minimum = 0.0;
    double maximum = 1.0;
    double step = 0.2;
};

QuantityScale makeNiceQuantityScale(double maximum)
{
    maximum = std::max(1.0, maximum);
    const double roughStep = maximum / 5.0;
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

    return {0.0, std::ceil(maximum / niceStep) * niceStep, niceStep};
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

} // namespace

VolumeChart::VolumeChart(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("volumeChart");
    setMinimumSize(560, 280);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    generateDemoData();
}

void VolumeChart::setPoints(const QVector<VolumePoint>& points)
{
    m_points = points;
    resetView();
}

void VolumeChart::setTitle(const QString& title)
{
    m_title = title;
    update();
}

void VolumeChart::setShowGrid(bool visible)
{
    m_showGrid = visible;
    update();
}

void VolumeChart::resetView()
{
    const int pointCount = static_cast<int>(m_points.size());
    m_visiblePointCount = std::min(48, std::max(1, pointCount));
    m_firstPoint = std::max(0, pointCount - m_visiblePointCount);
    m_hoveredPoint = -1;
    update();
}

void VolumeChart::generateDemoData()
{
    QRandomGenerator generator(0xBADC0DEu);
    QDateTime timestamp(QDate(2025, 1, 6), QTime(9, 30));
    m_points.reserve(140);

    for (int i = 0; i < 140; ++i) {
        const double sessionWave = std::sin(static_cast<double>(i) / 8.0) * 450.0;
        const double eventSpike = i % 23 == 0 ? 2200.0 : 0.0;
        VolumePoint point;
        point.timestamp = timestamp;
        point.quantity = 1800.0 + sessionWave + eventSpike +
                         generator.generateDouble() * 1800.0;
        point.rising = (i % 7 != 3 && i % 11 != 0);
        m_points.push_back(point);
        timestamp = nextMarketTimestamp(timestamp);
    }

    resetView();
}

void VolumeChart::clampView()
{
    const int pointCount = static_cast<int>(m_points.size());
    const int minimumVisible = std::min(12, std::max(1, pointCount));
    const int maximumVisible = std::max(minimumVisible, pointCount);
    m_visiblePointCount = std::clamp(
        m_visiblePointCount, minimumVisible, maximumVisible);
    const int maxFirst = std::max(0, pointCount - m_visiblePointCount);
    m_firstPoint = std::clamp(m_firstPoint, 0, maxFirst);
}

int VolumeChart::pointAtPosition(int x) const
{
    const int chartWidth = width() - kLeftMargin - kRightMargin;
    if (chartWidth <= 0 || x < kLeftMargin || x > width() - kRightMargin) {
        return -1;
    }

    const double pointSlot = chartWidth / static_cast<double>(m_visiblePointCount);
    const int localIndex = static_cast<int>((x - kLeftMargin) / pointSlot);
    const int index = m_firstPoint + localIndex;
    return index >= 0 && index < m_points.size() ? index : -1;
}

QString VolumeChart::pointSummary(int index) const
{
    if (index < 0 || index >= m_points.size()) {
        return {};
    }

    const VolumePoint& point = m_points.at(index);
    const QString time = point.timestamp.isValid()
        ? point.timestamp.toString("dd MMM yyyy  HH:mm")
        : (point.label.isEmpty() ? QString("Point %1").arg(index + 1) : point.label);
    return QString("%1\nQuantity  %2\nDirection %3")
        .arg(time)
        .arg(point.quantity, 0, 'f', 0)
        .arg(point.rising ? "Rising" : "Falling");
}

void VolumeChart::paintEvent(QPaintEvent*)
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
                     "Drag to pan  •  Scroll to zoom  •  Hover for quantity  •  Double-click to reset");

    if (m_points.isEmpty() || plotRect.width() <= 0 || plotRect.height() <= 0) {
        return;
    }

    const int pointCount = static_cast<int>(m_points.size());
    const int lastPoint = std::min(pointCount, m_firstPoint + m_visiblePointCount);
    double maximum = 1.0;
    for (int i = m_firstPoint; i < lastPoint; ++i) {
        maximum = std::max(maximum, m_points.at(i).quantity);
    }

    const QuantityScale scale = makeNiceQuantityScale(maximum);
    const double quantityRange = std::max(1.0, scale.maximum - scale.minimum);
    const auto quantityToY = [&](double quantity) {
        return plotRect.bottom() -
               (quantity - scale.minimum) / quantityRange * plotRect.height();
    };
    const double pointSlot = plotRect.width() / static_cast<double>(m_visiblePointCount);
    const double barWidth = std::max(2.0, pointSlot * 0.64);

    if (m_showGrid) {
        painter.setPen(QColor("#263441"));
        for (double value = scale.minimum;
             value <= scale.maximum + scale.step * 0.5;
             value += scale.step) {
            const double y = quantityToY(value);
            painter.drawLine(QPointF(plotRect.left(), y), QPointF(plotRect.right(), y));
            painter.setPen(QColor("#8ca0b2"));
            painter.drawText(5, y + 4, QString::number(value, 'f', 0));
            painter.setPen(QColor("#263441"));
        }

        const int xTickEvery = std::max(1, m_visiblePointCount / 6);
        for (int index = m_firstPoint; index < lastPoint; ++index) {
            const int localIndex = index - m_firstPoint;
            if (localIndex % xTickEvery != 0) {
                continue;
            }

            const double x = plotRect.left() + (localIndex + 0.5) * pointSlot;
            painter.drawLine(QPointF(x, plotRect.top()), QPointF(x, plotRect.bottom()));
            const VolumePoint& point = m_points.at(index);
            const QString label = point.timestamp.isValid()
                ? point.timestamp.toString("dd MMM\nHH:mm")
                : (point.label.isEmpty() ? QString::number(index + 1) : point.label);
            painter.setPen(QColor("#8ca0b2"));
            painter.drawText(QRectF(x - pointSlot * 1.5,
                                    plotRect.bottom() + 6,
                                    pointSlot * 3.0,
                                    32),
                             Qt::AlignHCenter | Qt::TextWordWrap,
                             label);
            painter.setPen(QColor("#263441"));
        }
    }

    for (int index = m_firstPoint; index < lastPoint; ++index) {
        const VolumePoint& point = m_points.at(index);
        const double localIndex = index - m_firstPoint + 0.5;
        const double x = plotRect.left() + localIndex * pointSlot;
        const double barHeight = (point.quantity / quantityRange) * plotRect.height();
        const QColor color = point.rising ? QColor("#55d69a") : QColor("#ed7183");
        painter.fillRect(QRectF(x - barWidth / 2.0,
                                plotRect.bottom() - barHeight,
                                barWidth,
                                barHeight),
                         QColor(color.red(), color.green(), color.blue(), 190));
    }

    if (m_hoveredPoint >= m_firstPoint && m_hoveredPoint < lastPoint) {
        const int localIndex = m_hoveredPoint - m_firstPoint;
        const double x = plotRect.left() + (localIndex + 0.5) * pointSlot;
        const double cursorY = std::clamp(
            static_cast<double>(m_hoverPosition.y()),
            plotRect.top(),
            plotRect.bottom());
        const double cursorQuantity = scale.maximum -
            (cursorY - plotRect.top()) / plotRect.height() * quantityRange;

        painter.setPen(QPen(QColor("#b8d8ed"), 1.0, Qt::DashLine));
        painter.drawLine(QPointF(x, plotRect.top()), QPointF(x, plotRect.bottom()));
        painter.drawLine(QPointF(plotRect.left(), cursorY), QPointF(plotRect.right(), cursorY));

        painter.setBrush(QColor("#263d4d"));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(QRectF(plotRect.right() + 4, cursorY - 11, 58, 22), 4, 4);
        painter.setPen(QColor("#d8e4ef"));
        painter.drawText(QRectF(plotRect.right() + 4, cursorY - 8, 58, 16),
                         Qt::AlignCenter,
                         QString::number(cursorQuantity, 'f', 0));

        const QString summary = pointSummary(m_hoveredPoint);
        const QSize textSize = QFontMetrics(painter.font()).boundingRect(
            QRect(0, 0, 190, 90), Qt::TextWordWrap, summary).size();
        const double popupWidth = std::max(164, textSize.width() + 22);
        const double popupHeight = textSize.height() + 18;
        const double popupX = m_hoverPosition.x() + 16 + popupWidth > width()
            ? m_hoverPosition.x() - popupWidth - 16
            : m_hoverPosition.x() + 16;
        const double popupY = std::clamp(
            static_cast<double>(m_hoverPosition.y()) - popupHeight - 12,
            8.0,
            std::max(8.0, height() - popupHeight - 8.0));

        painter.setBrush(QColor("#1b2732"));
        painter.setPen(QPen(QColor("#557b94"), 1.0));
        painter.drawRoundedRect(QRectF(popupX, popupY, popupWidth, popupHeight), 6, 6);
        painter.setPen(QColor("#d8e4ef"));
        painter.drawText(QRectF(popupX + 11, popupY + 8,
                                popupWidth - 22, popupHeight - 16),
                         Qt::TextWordWrap,
                         summary);
    }

    painter.setPen(QColor("#415467"));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(plotRect);
}

void VolumeChart::mousePressEvent(QMouseEvent* event)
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

void VolumeChart::mouseMoveEvent(QMouseEvent* event)
{
    const int currentX = event->position().x();
    m_hoverPosition = event->position().toPoint();

    if (!m_dragging) {
        const int hovered = pointAtPosition(currentX);
        if (hovered != m_hoveredPoint) {
            m_hoveredPoint = hovered;
            emit pointHovered(m_hoveredPoint);
        }
        update();
        if (m_hoveredPoint >= 0) {
            QToolTip::showText(mapToGlobal(m_hoverPosition),
                               pointSummary(m_hoveredPoint),
                               this);
        }
        event->accept();
        return;
    }

    const int deltaX = currentX - m_lastMouseX;
    const int chartWidth = std::max(1, width() - kLeftMargin - kRightMargin);
    const int pointDelta = qRound(
        -static_cast<double>(deltaX) * m_visiblePointCount / chartWidth);
    if (pointDelta != 0) {
        m_firstPoint += pointDelta;
        m_lastMouseX = currentX;
        clampView();
        m_hoveredPoint = pointAtPosition(currentX);
        update();
    }
    event->accept();
}

void VolumeChart::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        const bool wasClick = std::abs(event->position().x() - m_pressMouseX) <= 3;
        m_dragging = false;
        unsetCursor();
        if (wasClick) {
            const int selected = pointAtPosition(event->position().x());
            if (selected >= 0) {
                emit pointSelected(selected);
            }
        }
        event->accept();
        return;
    }
    QWidget::mouseReleaseEvent(event);
}

void VolumeChart::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        resetView();
        event->accept();
        return;
    }
    QWidget::mouseDoubleClickEvent(event);
}

void VolumeChart::wheelEvent(QWheelEvent* event)
{
    if (m_points.isEmpty()) {
        QWidget::wheelEvent(event);
        return;
    }

    const int chartWidth = std::max(1, width() - kLeftMargin - kRightMargin);
    const double cursorRatio = std::clamp(
        (event->position().x() - kLeftMargin) / static_cast<double>(chartWidth),
        0.0,
        1.0);
    const double anchor = m_firstPoint + cursorRatio * m_visiblePointCount;
    const double zoomFactor = event->angleDelta().y() > 0 ? 0.78 : 1.28;
    const int pointCount = static_cast<int>(m_points.size());
    const int minimumVisible = std::min(12, std::max(1, pointCount));
    const int maximumVisible = std::max(minimumVisible, pointCount);
    m_visiblePointCount = std::clamp(
        qRound(m_visiblePointCount * zoomFactor),
        minimumVisible,
        maximumVisible);
    m_firstPoint = qRound(anchor - cursorRatio * m_visiblePointCount);
    clampView();
    update();
    event->accept();
}

void VolumeChart::leaveEvent(QEvent* event)
{
    m_hoveredPoint = -1;
    QToolTip::hideText();
    update();
    QWidget::leaveEvent(event);
}
