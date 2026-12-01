#pragma once

#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QVector>
#include <QString>

#include <vector>

#include "sx-textures.h"
#include "render_context.h"

class EarthRenderer : protected QOpenGLFunctions_3_3_Core {
public:
    EarthRenderer() = default;
    ~EarthRenderer();

    void initialize();
    void render(const RenderContext& ctx);
    void cleanup();

    void setSunAngleDegrees(int degrees);
    void setNightStrength(int value);
    void setTwilightSoftness(int value);

private:
    void generateSphere(int stacks, int slices);
    void loadTextures(const EarthTextures& paths);

private:
    struct Vertex {
        float x, y, z;
        float u, v;
    };

    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;

    GLuint m_VAO = 0;
    GLuint m_VBO = 0;
    GLuint m_EBO = 0;

    QOpenGLShaderProgram* m_shader = nullptr;

    QOpenGLTexture* m_tex = nullptr;
    QOpenGLTexture* m_texBump = nullptr;
    QOpenGLTexture* m_texSpec = nullptr;
    QOpenGLTexture* m_texNight = nullptr;

    float m_bumpIntensity = 0.03f;

    float m_sunAngleDeg = 0.0f;
    float m_nightStrength = 2.8f;
    float m_twilightSoftness = 0.18f;
};