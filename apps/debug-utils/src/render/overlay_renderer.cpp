#include "overlay_renderer.h"

#include <QDebug>

OverlayRenderer::~OverlayRenderer()
{
    // Actual OpenGL cleanup must happen while context is current.
}

void OverlayRenderer::initialize()
{
    initializeOpenGLFunctions();

    m_markerShader = new QOpenGLShaderProgram();

    m_markerShader->addShaderFromSourceFile(
        QOpenGLShader::Vertex,
        "shaders/marker.vert"
    );

    m_markerShader->addShaderFromSourceFile(
        QOpenGLShader::Fragment,
        "shaders/marker.frag"
    );

    if (!m_markerShader->link()) {
        qDebug() << "Marker shader failed:" << m_markerShader->log();
    }

    // Shared quad geometry.
    // Triangle strip:
    // bottom-left, bottom-right, top-left, top-right
    float quadVertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
        -1.0f,  1.0f,
         1.0f,  1.0f
    };

    glGenVertexArrays(1, &m_quadVAO);
    glBindVertexArray(m_quadVAO);

    glGenBuffers(1, &m_quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(quadVertices),
        quadVertices,
        GL_STATIC_DRAW
    );

    // location 0: quad vertex position
    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        2 * sizeof(float),
        reinterpret_cast<void*>(0)
    );
    glEnableVertexAttribArray(0);

    // Instance buffer, initially empty.
    glGenBuffers(1, &m_instanceVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_instanceVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        0,
        nullptr,
        GL_DYNAMIC_DRAW
    );

    const GLsizei stride = sizeof(MarkerInstance);

    // location 1: vec3 localPosition
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        stride,
        reinterpret_cast<void*>(offsetof(MarkerInstance, localPosition))
    );
    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1);

    // location 2: float size
    glVertexAttribPointer(
        2,
        1,
        GL_FLOAT,
        GL_FALSE,
        stride,
        reinterpret_cast<void*>(offsetof(MarkerInstance, size))
    );
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1);

    // location 3: vec4 color
    glVertexAttribPointer(
        3,
        4,
        GL_FLOAT,
        GL_FALSE,
        stride,
        reinterpret_cast<void*>(offsetof(MarkerInstance, color))
    );
    glEnableVertexAttribArray(3);
    glVertexAttribDivisor(3, 1);

    glBindVertexArray(0);

    m_initialized = true;
}

void OverlayRenderer::cleanup()
{
    if (m_quadVAO != 0) {
        glDeleteVertexArrays(1, &m_quadVAO);
        m_quadVAO = 0;
    }

    if (m_quadVBO != 0) {
        glDeleteBuffers(1, &m_quadVBO);
        m_quadVBO = 0;
    }

    if (m_instanceVBO != 0) {
        glDeleteBuffers(1, &m_instanceVBO);
        m_instanceVBO = 0;
    }

    delete m_markerShader;
    m_markerShader = nullptr;

    m_initialized = false;
}

void OverlayRenderer::setMarkers(const QVector<MarkerInstance>& markers)
{
    m_markers = markers;
}

void OverlayRenderer::setAirportsVisible(bool visible)
{
    m_airportsVisible = visible;
}

QVector<MarkerInstance> OverlayRenderer::visibleMarkersForFrame(
    const RenderContext& ctx
) const
{
    QVector<MarkerInstance> visible;
    visible.reserve(m_markers.size());

    for (const MarkerInstance& marker : m_markers) {
        QVector4D world4 =
            ctx.model * QVector4D(marker.localPosition, 1.0f);

        QVector3D worldPos = world4.toVector3D();

        QVector3D normal = worldPos.normalized();
        QVector3D toCamera = (ctx.cameraPos - worldPos).normalized();

        float facing = QVector3D::dotProduct(normal, toCamera);

        // Behind Earth, skip.
        if (facing <= 0.0f) {
            continue;
        }

        visible.push_back(marker);
    }

    return visible;
}

void OverlayRenderer::render(const RenderContext& ctx)
{
    if (!m_initialized || !m_markerShader || !m_airportsVisible) {
        return;
    }

    QVector<MarkerInstance> frameMarkers = visibleMarkersForFrame(ctx);

    if (frameMarkers.isEmpty()) {
        return;
    }

    glBindBuffer(GL_ARRAY_BUFFER, m_instanceVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        frameMarkers.size() * sizeof(MarkerInstance),
        frameMarkers.data(),
        GL_DYNAMIC_DRAW
    );

    QMatrix4x4 invView = ctx.view.inverted();

    QVector3D cameraRight(
        invView(0, 0),
        invView(0, 1),
        invView(0, 2)
    );

    QVector3D cameraUp(
        invView(1, 0),
        invView(1, 1),
        invView(1, 2)
    );

    cameraRight.normalize();
    cameraUp.normalize();

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Important:
    // Markers test against Earth depth,
    // but do not write their own depth.
    glDepthMask(GL_FALSE);

    m_markerShader->bind();

    m_markerShader->setUniformValue("projection", ctx.projection);
    m_markerShader->setUniformValue("view", ctx.view);
    m_markerShader->setUniformValue("model", ctx.model);
    m_markerShader->setUniformValue("cameraRight", cameraRight);
    m_markerShader->setUniformValue("cameraUp", cameraUp);

    glBindVertexArray(m_quadVAO);

    glDrawArraysInstanced(
        GL_TRIANGLE_STRIP,
        0,
        4,
        static_cast<GLsizei>(frameMarkers.size())
    );

    glBindVertexArray(0);

    m_markerShader->release();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}