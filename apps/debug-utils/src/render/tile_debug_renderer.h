#pragma once

#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QVector>

#include "render_context.h"
#include "tile_types.h"
class TileDebugRenderer : protected QOpenGLFunctions_3_3_Core {
public:
    struct Vertex {
        float x;
        float y;
        float z;
        float r;
        float g;
        float b;
        float a;
    };


    ~TileDebugRenderer();

    void initialize();
    void cleanup();

    void setVisible(bool visible);

    void render(
        const RenderContext& context,
        const QVector<TileRequest>& requests,
        const QVector<TileGrid>& grids
    );

private:


    static const TileGrid* findGrid(
        TileLayer layer,
        const QVector<TileGrid>& grids
    );

    static void appendTileOutline(
        QVector<Vertex>& vertices,
        const TileKey& key,
        const TileGrid& grid
    );

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;

    QOpenGLShaderProgram* m_shader = nullptr;

    bool m_visible = false;
    bool m_initialized = false;
};
