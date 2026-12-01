#pragma once

#include <QMatrix4x4>
#include <QVector3D>
#include <QtMath>

#include <algorithm>
#include <cmath>

class GlobeCamera {
public:
    GlobeCamera() = default;

    void setAspect(float aspect);

    void orbit(float dx, float dy);
    void horizonDrag(float dx, float dy);
    void zoom(float wheelSteps);

    QVector3D position() const;
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projectionMatrix() const;

private:
    float horizonPermission() const;

private:
    float m_yaw = 0.0f;
    float m_pitch = 0.0f;
    float m_distance = 3.0f;

    float m_minDistance = 1.05f;
    float m_maxDistance = 9.0f;

    QVector3D m_target = QVector3D(0.0f, 0.0f, 0.0f);

    float m_horizonLook = 0.0f;
    float m_horizonSpeed = 0.004f;

    float m_cameraYawOffset = 0.0f;
    float m_cameraYawOffsetSpeed = 0.10f;

    float m_aspect = 1.0f;
};