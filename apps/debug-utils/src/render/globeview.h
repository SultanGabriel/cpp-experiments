#pragma once

//#define _USE_MATH_DEFINES
#include <QtMath>

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QMatrix4x4>
//#include <QOpenGLShaderProgram>
//#include <QOpenGLTexture>
#include <QPoint>

#include <cmath>
#include <algorithm>

#include "globe_camera.h"
#include "earth_renderer.h"
#include "overlay_renderer.h"
//#include "sx-textures.h"
#include "tile_selector.h"
#include "tile_debug_renderer.h"


class GlobeView : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT

public:
    GlobeView(QWidget* parent = nullptr);
    ~GlobeView();


    void setSunAngleDegrees(int degrees);
    void setNightStrength(int value);
    void setTwilightSoftness(int value);

    void setAirportMarkers(const QVector<MarkerInstance>& markers);
    void setAirportsVisible(bool visible);
    void setTileDebugVisible(bool visible);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    GlobeCamera m_camera;
    EarthRenderer m_earth;
    OverlayRenderer m_overlay;

    QPoint m_lastMouse;
    bool m_leftDragging = false;
    bool m_rightDragging = false;

    QVector3D cameraPosition() const;


    TileDebugRenderer m_tileDebug;
    TileSelector m_tileSelector;
    QVector<TileRequest> m_tileRequests;
};
