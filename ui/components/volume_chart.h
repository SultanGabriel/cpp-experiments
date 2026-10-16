#pragma once

#include <QDateTime>
#include <QPoint>
#include <QString>
#include <QVector>
#include <QWidget>

class QMouseEvent;
class QWheelEvent;

struct VolumePoint {
    QDateTime timestamp;
    double quantity = 0.0;
    bool rising = true;
    QString label;
};

class VolumeChart : public QWidget {
    Q_OBJECT

public:
    explicit VolumeChart(QWidget* parent = nullptr);

    void setPoints(const QVector<VolumePoint>& points);
    void setTitle(const QString& title);
    void setShowGrid(bool visible);
    void resetView();

signals:
    void pointHovered(int index);
    void pointSelected(int index);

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
    int pointAtPosition(int x) const;
    QString pointSummary(int index) const;

private:
    QVector<VolumePoint> m_points;
    QString m_title = "Quantity / volume";
    int m_firstPoint = 0;
    int m_visiblePointCount = 48;
    int m_hoveredPoint = -1;
    int m_lastMouseX = 0;
    int m_pressMouseX = 0;
    QPoint m_hoverPosition;
    bool m_dragging = false;
    bool m_showGrid = true;
};
