#include "tile_debug_renderer.h"

#include <QtMath>

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kOverlayRadius = 1.025f;
constexpr int kSegmentsPerEdge = 2;

QVector3D pointAtUv(float u, float v)
{
    const float longitude = 2.0f * kPi * (1.0f - u);
    const float polarAngle = kPi * v;

    const float sinPolar = qSin(polarAngle);

    return {
        kOverlayRadius * sinPolar * qCos(longitude),
        kOverlayRadius * qCos(polarAngle),
        kOverlayRadius * sinPolar * qSin(longitude)
    };
}

void appendVertex(
    QVector<TileDebugRenderer::Vertex>& vertices,
    const QVector3D& position,
    const QVector4D& color
)
{
    vertices.push_back({
        position.x(),
        position.y(),
        position.z(),
        color.x(),
        color.y(),
        color.z(),
        color.w()
    });
}

void appendEdge(
    QVector<TileDebugRenderer::Vertex>& vertices,
    float startU,
    float startV,
    float endU,
    float endV,
    const QVector4D& color
)
{
    for (int index = 0; index < kSegmentsPerEdge; ++index) {
        const float t0 =
            static_cast<float>(index) / kSegmentsPerEdge;

        const float t1 =
            static_cast<float>(index + 1) / kSegmentsPerEdge;

        const QVector3D start = pointAtUv(
            startU + (endU - startU) * t0,
            startV + (endV - startV) * t0
        );

        const QVector3D end = pointAtUv(
            startU + (endU - startU) * t1,
            startV + (endV - startV) * t1
        );

        appendVertex(vertices, start, color);
        appendVertex(vertices, end, color);
    }
}

QVector4D colorForLayer(TileLayer layer)
{
    switch (layer) {
    case TileLayer::Regional:
        return { 0.10f, 0.85f, 1.00f, 0.95f };

    case TileLayer::Local:
        return { 1.00f, 0.65f, 0.10f, 1.00f };
    }

    return { 1.00f, 1.00f, 1.00f, 1.00f };
}

} // namespace

TileDebugRenderer::~TileDebugRenderer()
{
    // GlobeView calls cleanup while the OpenGL context is current.
}

void TileDebugRenderer::initialize()
{
    initializeOpenGLFunctions();

    m_shader = new QOpenGLShaderProgram();

    m_shader->addShaderFromSourceFile(
        QOpenGLShader::Vertex,
        "shaders/tile_debug.vert"
    );

    m_shader->addShaderFromSourceFile(
        QOpenGLShader::Fragment,
        "shaders/tile_debug.frag"
    );

    m_shader->link();

    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, x))
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,
        4,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(offsetof(Vertex, r))
    );
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    m_initialized = true;
}

void TileDebugRenderer::cleanup()
{
    if (m_vao != 0) {
        glDeleteVertexArrays(1, &m_vao);
        m_vao = 0;
    }

    if (m_vbo != 0) {
        glDeleteBuffers(1, &m_vbo);
        m_vbo = 0;
    }

    delete m_shader;
    m_shader = nullptr;

    m_initialized = false;
}

void TileDebugRenderer::setVisible(bool visible)
{
    m_visible = visible;
}

void TileDebugRenderer::render(
    const RenderContext& context,
    const QVector<TileRequest>& requests,
    const QVector<TileGrid>& grids
)
{
    if (!m_initialized || !m_visible || requests.isEmpty()) {
        return;
    }

    QVector<Vertex> vertices;
    vertices.reserve(requests.size() * 16);

    for (const TileRequest& request : requests) {
        const TileGrid* grid = findGrid(request.key.layer, grids);
        if (grid == nullptr) {
            continue;
        }

        appendTileOutline(vertices, request.key, *grid);
    }

    if (vertices.isEmpty()) {
        return;
    }

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.constData(),
        GL_DYNAMIC_DRAW
    );

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    m_shader->bind();
    m_shader->setUniformValue("projection", context.projection);
    m_shader->setUniformValue("view", context.view);
    m_shader->setUniformValue("model", context.model);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, vertices.size());
    glBindVertexArray(0);

    m_shader->release();

    glDepthMask(GL_TRUE);
}

const TileGrid* TileDebugRenderer::findGrid(
    TileLayer layer,
    const QVector<TileGrid>& grids
)
{
    for (const TileGrid& grid : grids) {
        if (grid.layer == layer) {
            return &grid;
        }
    }

    return nullptr;
}

void TileDebugRenderer::appendTileOutline(
    QVector<Vertex>& vertices,
    const TileKey& key,
    const TileGrid& grid
)
{
    const float u0 =
        static_cast<float>(key.x) / static_cast<float>(grid.columns);

    const float u1 =
        static_cast<float>(key.x + 1) / static_cast<float>(grid.columns);

    const float v0 =
        static_cast<float>(key.y) / static_cast<float>(grid.rows);

    const float v1 =
        static_cast<float>(key.y + 1) / static_cast<float>(grid.rows);

    const QVector4D color = colorForLayer(key.layer);

    appendEdge(vertices, u0, v0, u1, v0, color);
    appendEdge(vertices, u1, v0, u1, v1, color);
    appendEdge(vertices, u1, v1, u0, v1, color);
    appendEdge(vertices, u0, v1, u0, v0, color);
}
