#include "globeview.h"

#include <QMouseEvent>
#include <QWheelEvent>
#include <QImage>
#include <QDebug>
#include <QQuaternion>
#include <QSizePolicy>

#include "sx-textures.h"

GlobeView::GlobeView(QWidget* parent)
    : QOpenGLWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    // Keep the globe usable when the surrounding debug docks are open. The
    // workspace can reduce it to the compact 200x200 diagnostic footprint.
    setMinimumSize(200, 200);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

GlobeView::~GlobeView() {
    makeCurrent();
    m_overlay.cleanup();
    m_earth.cleanup();
    doneCurrent();
}

void GlobeView::setSunAngleDegrees(int degrees)
{
    m_earth.setSunAngleDegrees(degrees);
    update();
}

void GlobeView::setNightStrength(int value)
{
    m_earth.setNightStrength(value);
    update();
}

void GlobeView::setTwilightSoftness(int value)
{
    m_earth.setTwilightSoftness(value);
    update();
}

void GlobeView::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);

    m_earth.initialize();
    m_overlay.initialize();
}

void GlobeView::resizeGL(int w, int h)
{
    float aspect = h == 0 ? 1.0f : float(w) / float(h);
    m_camera.setAspect(aspect);
}

void GlobeView::paintGL() {
    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    QMatrix4x4 model;
    model.setToIdentity();

    // Keep this for now if your Earth alignment depends on it.
    //model.rotate(-90.0f, 0.0f, 1.0f, 0.0f);

    RenderContext ctx;
    ctx.projection = m_camera.projectionMatrix();
    ctx.view = m_camera.viewMatrix();
    ctx.model = model;
    ctx.cameraPos = m_camera.position();

    m_earth.render(ctx);
    m_overlay.render(ctx);
}

void GlobeView::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        m_leftDragging = false;
    }

    if (event->button() == Qt::RightButton) {
        m_rightDragging = false;
    }
}
void GlobeView::mousePressEvent(QMouseEvent* event)
{
    m_lastMouse = event->pos();

    if (event->button() == Qt::LeftButton) {
        m_leftDragging = true;
    }

    if (event->button() == Qt::RightButton) {
        m_rightDragging = true;
    }
}
void GlobeView::mouseMoveEvent(QMouseEvent* event)
{
    QPoint delta = event->pos() - m_lastMouse;
    m_lastMouse = event->pos();

    float dx = float(delta.x());
    float dy = float(delta.y());

if (m_leftDragging) {
    m_camera.orbit(dx, dy);
    update();
    return;
}


if (m_rightDragging) {
    m_camera.horizonDrag(dx, dy);
    update();
    return;
}
}

void GlobeView::wheelEvent(QWheelEvent* event)
{
    float wheelSteps = event->angleDelta().y() / 120.0f;

    m_camera.zoom(wheelSteps);

    update();
}

void GlobeView::setAirportMarkers(const QVector<MarkerInstance>& markers)
{
    m_overlay.setMarkers(markers);
    update();
}

void GlobeView::setAirportsVisible(bool visible)
{
    m_overlay.setAirportsVisible(visible);
    update();
}
