#include "earth_renderer.h"

#include <QImage>
#include <QDebug>
#include <QtMath>

EarthRenderer::~EarthRenderer()
{
    // OpenGL resources are cleaned explicitly by GlobeView
    // while the OpenGL context is current.
}

void EarthRenderer::cleanup()
{
    if (m_VAO != 0) {
        glDeleteVertexArrays(1, &m_VAO);
        m_VAO = 0;
    }

    if (m_VBO != 0) {
        glDeleteBuffers(1, &m_VBO);
        m_VBO = 0;
    }

    if (m_EBO != 0) {
        glDeleteBuffers(1, &m_EBO);
        m_EBO = 0;
    }

    delete m_tex;
    m_tex = nullptr;

    delete m_texBump;
    m_texBump = nullptr;

    delete m_texSpec;
    m_texSpec = nullptr;

    delete m_texNight;
    m_texNight = nullptr;

    delete m_shader;
    m_shader = nullptr;
}

void EarthRenderer::initialize()
{
    initializeOpenGLFunctions();

    m_shader = new QOpenGLShaderProgram();
    m_shader->addShaderFromSourceFile(QOpenGLShader::Vertex, "shaders/earth.vert");
    m_shader->addShaderFromSourceFile(QOpenGLShader::Fragment, "shaders/earth_2.frag");

    if (!m_shader->link()) {
        qDebug() << "Earth shader program failed:" << m_shader->log();
    }

    generateSphere(360 * 1.5, 720 * 1.5);
    loadTextures(TEXTURES["10k"]);

    glGenVertexArrays(1, &m_VAO);
    glBindVertexArray(m_VAO);

    glGenBuffers(1, &m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        m_vertices.size() * sizeof(Vertex),
        m_vertices.data(),
        GL_STATIC_DRAW
    );

    glGenBuffers(1, &m_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        m_indices.size() * sizeof(unsigned int),
        m_indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(0)
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void*>(sizeof(float) * 3)
    );
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void EarthRenderer::render(const RenderContext& ctx)
{
    if (!m_shader) {
        return;
    }

    m_shader->bind();

    QMatrix4x4 model = ctx.model;

    float sunRad = qDegreesToRadians(m_sunAngleDeg);

    QVector3D sunDir(
        qCos(sunRad),
        0.18f,
        qSin(sunRad)
    );
    sunDir.normalize();

    m_shader->setUniformValue("projection", ctx.projection);
    m_shader->setUniformValue("view", ctx.view);
    m_shader->setUniformValue("model", model);
    m_shader->setUniformValue("viewPos", ctx.cameraPos);

    m_shader->setUniformValue("bumpIntensity", m_bumpIntensity);

    m_shader->setUniformValue("tex1", 0);
    m_shader->setUniformValue("bumpTex", 1);
    m_shader->setUniformValue("specTex", 2);
    m_shader->setUniformValue("nightTex", 3);

    glActiveTexture(GL_TEXTURE0);
    if (m_tex) m_tex->bind();

    glActiveTexture(GL_TEXTURE1);
    if (m_texBump) m_texBump->bind();

    glActiveTexture(GL_TEXTURE2);
    if (m_texSpec) m_texSpec->bind();

    glActiveTexture(GL_TEXTURE3);
    if (m_texNight) m_texNight->bind();

    m_shader->setUniformValue("lightDir", sunDir);
    m_shader->setUniformValue("nightStrength", m_nightStrength);
    m_shader->setUniformValue("twilightSoftness", m_twilightSoftness);

    glBindVertexArray(m_VAO);
    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(m_indices.size()),
        GL_UNSIGNED_INT,
        nullptr
    );
    glBindVertexArray(0);

    m_shader->release();
}

void EarthRenderer::setSunAngleDegrees(int degrees)
{
    m_sunAngleDeg = static_cast<float>(degrees);
}

void EarthRenderer::setNightStrength(int value)
{
    m_nightStrength = static_cast<float>(value) / 20.0f;
}

void EarthRenderer::setTwilightSoftness(int value)
{
    m_twilightSoftness = std::max(0.01f, static_cast<float>(value) / 200.0f);
}

void EarthRenderer::loadTextures(const EarthTextures& paths)
{
    delete m_tex;
    delete m_texBump;
    delete m_texSpec;
    delete m_texNight;

    m_tex = nullptr;
    m_texBump = nullptr;
    m_texSpec = nullptr;
    m_texNight = nullptr;

    QImage img(paths.color);
    if (!img.isNull()) {
        img = img.convertToFormat(QImage::Format_RGBA8888);
        m_tex = new QOpenGLTexture(img);
        m_tex->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_tex->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage bump(paths.bump);
    if (!bump.isNull()) {
        bump = bump.convertToFormat(QImage::Format_RGBA8888);
        m_texBump = new QOpenGLTexture(bump);
        m_texBump->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_texBump->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage spec(paths.specular);
    if (!spec.isNull()) {
        spec = spec.convertToFormat(QImage::Format_RGBA8888);
        m_texSpec = new QOpenGLTexture(spec);
        m_texSpec->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_texSpec->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage night(paths.night);
    if (!night.isNull()) {
        night = night.convertToFormat(QImage::Format_RGBA8888);
        m_texNight = new QOpenGLTexture(night);
        m_texNight->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        m_texNight->setMagnificationFilter(QOpenGLTexture::Linear);
    }
}

void EarthRenderer::generateSphere(int stacks, int slices)
{
    m_vertices.clear();
    m_indices.clear();

    for (int i = 0; i <= stacks; ++i) {
        float lat = M_PI * float(i) / float(stacks);

        for (int j = 0; j <= slices; ++j) {
            float lon = 2.0f * M_PI * float(j) / float(slices);

            float x = sin(lat) * cos(lon);
            float y = cos(lat);
            float z = sin(lat) * sin(lon);

            float u = 1.0f - float(j) / float(slices);
            float v = float(i) / float(stacks);

            m_vertices.push_back({ x, y, z, u, v });
        }
    }

    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < slices; ++j) {
            int first = i * (slices + 1) + j;
            int second = first + slices + 1;

            m_indices.push_back(first);
            m_indices.push_back(second);
            m_indices.push_back(first + 1);

            m_indices.push_back(second);
            m_indices.push_back(second + 1);
            m_indices.push_back(first + 1);
        }
    }
}