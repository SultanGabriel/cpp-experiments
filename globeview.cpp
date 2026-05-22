#include "globeview.h"

#include <QMouseEvent>
#include <QWheelEvent>
#include <QImage>
#include <QDebug>
#include <QQuaternion>

#include "sx-textures.h"

GlobeView::GlobeView(QWidget* parent)
    : QOpenGLWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setMinimumSize(600,600);
}

GlobeView::~GlobeView() {
    makeCurrent();
    glDeleteVertexArrays(1, &m_VAO);
    glDeleteBuffers(1, &m_VBO);
    glDeleteBuffers(1, &m_EBO);
    delete m_tex;
    delete m_shader;
    doneCurrent();
}
void GlobeView::setSunAngleDegrees(int degrees)
{
    m_sunAngleDeg = float(degrees);
    update();
}

void GlobeView::setNightStrength(int value)
{
    // Slider: 0..100 -> shader strength: 0..5
    m_nightStrength = float(value) / 20.0f;
    update();
}

void GlobeView::setTwilightSoftness(int value)
{
    // Slider: 1..100 -> softness: 0.01..0.50
    m_twilightSoftness = std::max(0.01f, float(value) / 200.0f);
    update();
}
void GlobeView::loadTextures(const EarthTextures& paths) {
    // Eliberează vechile texturi (dacă există)
    delete m_tex;     m_tex = nullptr;
    delete m_texBump; m_texBump = nullptr;
    delete m_texSpec; m_texSpec = nullptr;
    delete m_texNight;m_texNight = nullptr;

    // Color (albedo)
    QImage img(paths.color);
    if (!img.isNull()) {
        img = img.convertToFormat(QImage::Format_RGBA8888);
        m_tex = new QOpenGLTexture(img.mirrored());
        m_tex->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_tex->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Bump
    QImage bump(paths.bump);
    if (!bump.isNull()) {
        bump = bump.convertToFormat(QImage::Format_RGBA8888);
        m_texBump = new QOpenGLTexture(bump.mirrored());
        m_texBump->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_texBump->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Specular
    QImage spec(paths.specular);
    if (!spec.isNull()) {
        spec = spec.convertToFormat(QImage::Format_RGBA8888);
        m_texSpec = new QOpenGLTexture(spec.mirrored());
        m_texSpec->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_texSpec->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Night/lights
    QImage night(paths.night);
    if (!night.isNull()) {
        night = night.convertToFormat(QImage::Format_RGBA8888);
        m_texNight = new QOpenGLTexture(night.mirrored());
        m_texNight->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_texNight->setMagnificationFilter(QOpenGLTexture::Linear);
    }
}

void GlobeView::initializeGL() {
    initializeOpenGLFunctions();

    // Compile shaders
    m_shader = new QOpenGLShaderProgram(this);
	m_shader->addShaderFromSourceFile(QOpenGLShader::Vertex, "shaders/earth.vert");
	m_shader->addShaderFromSourceFile(QOpenGLShader::Fragment, "shaders/earth_2.frag");

    if (!m_shader->link()) 
        qDebug() << "Shader program failed!";

    // Generate sphere
    genSphere(80, 160);

    // Texture
	loadTextures(TEXTURES["10k"]);

	// Set filters dacă vrei:
	//m_tex->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
	//m_tex->setMagnificationFilter(QOpenGLTexture::Linear);

    // Buffers
    glGenVertexArrays(1, &m_VAO);
    glBindVertexArray(m_VAO);

    glGenBuffers(1, &m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(Vertex), m_vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &m_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size()*sizeof(unsigned int), m_indices.data(), GL_STATIC_DRAW);

    // Attribs
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(float)*3));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
}

void GlobeView::resizeGL(int w, int h){
    m_proj.setToIdentity();

    float aspect = h == 0 ? 1.0f : float(w) / float(h);

    // Smaller FOV feels more premium/less distorted.
    // 45 is nicer than 60 for a globe viewer.
    m_proj.perspective(45.0f, aspect, 0.01f, 100.0f);
}

void GlobeView::paintGL() {
    glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

    m_shader->bind();

	QMatrix4x4 model;
	model.setToIdentity();

	// Optional: rotate Earth once to make Europe/Africa visible at startup.
	// Keep this fixed, do NOT connect it to mouse orbit.
	model.rotate(-90.0f, 0.0f, 1.0f, 0.0f);

QVector3D cameraPos = cameraPosition();

// Direction from camera to Earth center.
QVector3D toCenter = (m_target - cameraPos).normalized();

// Local "up" away from Earth surface.
QVector3D surfaceUp = -toCenter;

QVector3D worldUp(0.0f, 1.0f, 0.0f);

// Camera right vector.
QVector3D cameraRight = QVector3D::crossProduct(toCenter, worldUp);
if (cameraRight.lengthSquared() < 0.0001f) {
    cameraRight = QVector3D(1.0f, 0.0f, 0.0f);
}
cameraRight.normalize();

// Stable orbit up.
QVector3D orbitUp = QVector3D::crossProduct(cameraRight, toCenter).normalized();

// Horizon direction: tangent to Earth surface.
QVector3D horizonDir = QVector3D::crossProduct(surfaceUp, cameraRight).normalized();

// How much horizon mode is allowed based on zoom.
float permission = horizonPermission();

// 0 = look to Earth center, 1 = look toward horizon.
float horizonBlend = m_horizonLook * permission * 0.92f;

// Base direction before local yaw.
QVector3D baseViewDir =
    (toCenter * (1.0f - horizonBlend)
   + horizonDir * horizonBlend).normalized();

// Base up vector.
// This becomes the camera's local yaw axis.
QVector3D baseViewUp =
    (orbitUp * (1.0f - horizonBlend)
   + surfaceUp * horizonBlend).normalized();

// Local camera yaw.
// This rotates the look direction around camera's own up axis.
float effectiveYaw = m_cameraYawOffset * permission;

QQuaternion yawRotation =
    QQuaternion::fromAxisAndAngle(baseViewUp, effectiveYaw);

QVector3D viewDir =
    yawRotation.rotatedVector(baseViewDir).normalized();

// Keep up stable.
// For pure yaw, up remains the same.
QVector3D viewUp = baseViewUp;

QMatrix4x4 view;
view.setToIdentity();
view.lookAt(cameraPos, cameraPos + viewDir, viewUp);

	// și setezi “viewPos” uniform la cameraPos!
	m_shader->setUniformValue("projection", m_proj);
	m_shader->setUniformValue("view", view);
	m_shader->setUniformValue("model", model);
	m_shader->setUniformValue("viewPos", cameraPos);

	m_shader->setUniformValue("bumpIntensity", m_bumpIntensity);

    // === TEXTURE & LIGHT UNIFORMS (fix aici):
    m_shader->setUniformValue("tex1", 0); // Albedo/day
    m_shader->setUniformValue("bumpTex", 1);
    m_shader->setUniformValue("specTex", 2);
    m_shader->setUniformValue("nightTex", 3);

    glActiveTexture(GL_TEXTURE0); m_tex->bind();         // Albedo/color
    glActiveTexture(GL_TEXTURE1); m_texBump->bind();     // Bump
    glActiveTexture(GL_TEXTURE2); m_texSpec->bind();     // Specular
    glActiveTexture(GL_TEXTURE3); m_texNight->bind();    // Night

float sunRad = qDegreesToRadians(m_sunAngleDeg);

// Soarele se rotește în jurul globului.
// Y mic pozitiv = lumină ușor de sus, mai cinematic.
QVector3D sunDir(
    qCos(sunRad),
    0.18f,
    qSin(sunRad)
);

sunDir.normalize();

m_shader->setUniformValue("lightDir", sunDir);
m_shader->setUniformValue("nightStrength", m_nightStrength);
m_shader->setUniformValue("twilightSoftness", m_twilightSoftness);

    glBindVertexArray(m_VAO);
    glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    m_shader->release();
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
        // Orbit sensitivity scales slightly with distance.
        // Close = slower, far = faster.
        float orbitSpeed = 0.18f + 0.04f * m_distance;

        m_yaw   += dx * orbitSpeed;
        m_pitch += dy * orbitSpeed;

        // Prevent camera flip at poles.
        m_pitch = std::clamp(m_pitch, -85.0f, 85.0f);

        update();
        return;
    }

	if (m_rightDragging) {
		// Right mouse:
		// X = local camera yaw left/right
		// Y = raise/lower view toward horizon

		m_cameraYawOffset -= dx * m_cameraYawOffsetSpeed;
		m_horizonLook     -= dy * m_horizonSpeed;

		m_cameraYawOffset = std::clamp(m_cameraYawOffset, -90.0f, 90.0f);
		m_horizonLook     = std::clamp(m_horizonLook, 0.0f, 1.0f);

		update();
		return;
	}
}

void GlobeView::wheelEvent(QWheelEvent* event)
{
    float wheelSteps = event->angleDelta().y() / 120.0f;

    // Exponential zoom feels much better than linear zoom.
    // Zoom in means distance gets multiplied down.
    float zoomFactor = std::pow(0.88f, wheelSteps);

    m_distance *= zoomFactor;
    m_distance = std::clamp(m_distance, m_minDistance, m_maxDistance);

	float permission = horizonPermission();

	if (permission < 0.05f) {
		m_horizonLook *= 0.85f;
		m_cameraYawOffset *= 0.85f;
	}

    update();
}

void GlobeView::genSphere(int stacks, int slices) {
    m_vertices.clear(); m_indices.clear();
    for(int i=0;i<=stacks;++i){
        float lat = M_PI*float(i)/stacks;
        for(int j=0;j<=slices;++j){
            float lon = 2*M_PI*float(j)/slices;
            float x=sin(lat)*cos(lon);
            float y=cos(lat);
            float z=sin(lat)*sin(lon);
            float u=float(j)/slices, v=1.f-float(i)/stacks;
            m_vertices.push_back({x, y, z, u, v});
        }
    }
    for(int i=0;i<stacks;++i)
        for(int j=0;j<slices;++j){
            int first=i*(slices+1)+j, second=first+slices+1;
            m_indices.push_back(first);
            m_indices.push_back(second);
            m_indices.push_back(first+1);
            m_indices.push_back(second);
            m_indices.push_back(second+1);
            m_indices.push_back(first+1);
        }
}

QVector3D GlobeView::cameraPosition() const
{
    float yawRad = -qDegreesToRadians(m_yaw);
    float pitchRad = qDegreesToRadians(m_pitch);

    float x = m_distance * qCos(pitchRad) * qSin(yawRad);
    float y = m_distance * qSin(pitchRad);
    float z = m_distance * qCos(pitchRad) * qCos(yawRad);

    return m_target + QVector3D(x, y, z);
}

float GlobeView::horizonPermission() const
{
    // Above this distance, almost no horizon-look is allowed.
    // This keeps zoomed-out satellite view stable.
    const float horizonStartDistance = 2.00f;

    // At minimum zoom distance, full horizon-look is allowed.
    const float horizonFullDistance = m_minDistance;

    float t = (horizonStartDistance - m_distance)
            / (horizonStartDistance - horizonFullDistance);

    t = std::clamp(t, 0.0f, 1.0f);

    // Smoothstep: smoother than linear.
    return t * t * (3.0f - 2.0f * t);
}
