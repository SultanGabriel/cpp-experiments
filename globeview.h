#pragma once

//#define _USE_MATH_DEFINES
#include <QtMath>

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QMatrix4x4>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QPoint>

#include <cmath>
#include <algorithm>

#include "sx-textures.h"

class GlobeView : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core {
    Q_OBJECT

public:
    GlobeView(QWidget* parent = nullptr);
    ~GlobeView();

    void setSunAngleDegrees(int degrees);
    void setNightStrength(int value);
    void setTwilightSoftness(int value);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    void loadTextures(const EarthTextures& paths);

private:
    void genSphere(int stacks, int slices);
	QVector3D cameraPosition() const;

	float m_horizonLook = 0.0f;      // 0 = look at Earth center, 1 = look toward horizon
	float m_horizonSpeed = 0.004f;   // mouse sensitivity for horizon look

	float m_cameraYawOffset = 0.0f;        // degrees, local camera yaw
	float m_cameraYawOffsetSpeed = 0.20f;  // degrees per pixel

	float horizonPermission() const;

	float m_yaw = 0.0f;          // left/right orbit angle
	float m_pitch = 0.0f;        // up/down orbit angle
	float m_distance = 3.0f;     // camera distance from target

	float m_minDistance = 1.0f; // close zoom, just above Earth surface
	float m_maxDistance = 12.0f;

	QVector3D m_target = QVector3D(0.0f, 0.0f, 0.0f);

	QPoint m_lastMouse;
	bool m_leftDragging = false;
	bool m_rightDragging = false;

    QMatrix4x4 m_proj;
    QOpenGLShaderProgram* m_shader = nullptr;
	QOpenGLTexture* m_tex = nullptr;
	QOpenGLTexture* m_texBump = nullptr;
	QOpenGLTexture* m_texSpec = nullptr;
	QOpenGLTexture* m_texNight = nullptr;


float m_bumpIntensity = 0.1f; // sau ce vrei tu ca default


    GLuint m_VAO = 0, m_VBO = 0, m_EBO = 0;

    struct Vertex { float x, y, z, u, v; };
    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;


	float m_sunAngleDeg = 0.0f;
float m_nightStrength = 2.8f;
float m_twilightSoftness = 0.18f;

};
