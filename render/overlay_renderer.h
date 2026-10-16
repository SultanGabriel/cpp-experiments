#pragma once

#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QVector>
#include <QVector3D>
#include <QVector4D>

#include "render_context.h"
#include "overlay_types.h"

class OverlayRenderer : protected QOpenGLFunctions_3_3_Core {
public:
    OverlayRenderer() = default;
    ~OverlayRenderer();

    void initialize();
    void cleanup();

    void setMarkers(const QVector<MarkerInstance>& markers);
    void setAirportsVisible(bool visible);

    void render(const RenderContext& ctx);

private:
    QVector<MarkerInstance> visibleMarkersForFrame(const RenderContext& ctx) const;

private:
    GLuint m_quadVAO = 0;
    GLuint m_quadVBO = 0;
    GLuint m_instanceVBO = 0;

    QOpenGLShaderProgram* m_markerShader = nullptr;

    QVector<MarkerInstance> m_markers;

    bool m_airportsVisible = true;
    bool m_initialized = false;
};