#include "globe_camera.h"

#include <QQuaternion>

void GlobeCamera::setAspect(float aspect)
{
    m_aspect = aspect <= 0.0f ? 1.0f : aspect;
}

void GlobeCamera::orbit(float dx, float dy)
{
    float zoomT = (m_distance - m_minDistance)
                / (m_maxDistance - m_minDistance);

    zoomT = std::clamp(zoomT, 0.0f, 1.0f);

    // Non-linear curve:
    // close = VERY slow
    // far   = naturally faster
    float curvedT = zoomT * zoomT;// *zoomT;

    float minSpeed = 0.010f;
    float maxSpeed = 0.50f;

    float orbitSpeed = minSpeed + (maxSpeed - minSpeed) * curvedT;

    m_yaw   += dx * orbitSpeed;
    m_pitch += dy * orbitSpeed;

    m_pitch = std::clamp(m_pitch, -85.0f, 85.0f);
}

void GlobeCamera::horizonDrag(float dx, float dy)
{
    float permission = horizonPermission();

    m_cameraYawOffset -= dx * m_cameraYawOffsetSpeed * permission;
    m_horizonLook     -= dy * m_horizonSpeed * permission;

    m_cameraYawOffset = std::clamp(m_cameraYawOffset, -90.0f, 90.0f);
    m_horizonLook     = std::clamp(m_horizonLook, 0.0f, 1.0f);
}

void GlobeCamera::zoom(float wheelSteps)
{
    float zoomFactor = std::pow(0.90f, wheelSteps);

    m_distance *= zoomFactor;
    m_distance = std::clamp(m_distance, m_minDistance, m_maxDistance);

    float permission = horizonPermission();

    if (permission < 0.05f) {
        m_horizonLook *= 0.85f;
        m_cameraYawOffset *= 0.85f;
    }
}

QVector3D GlobeCamera::position() const
{
    float yawRad = -qDegreesToRadians(m_yaw);
    float pitchRad = qDegreesToRadians(m_pitch);

    float x = m_distance * qCos(pitchRad) * qSin(yawRad);
    float y = m_distance * qSin(pitchRad);
    float z = m_distance * qCos(pitchRad) * qCos(yawRad);

    return m_target + QVector3D(x, y, z);
}

QMatrix4x4 GlobeCamera::viewMatrix() const
{
    QVector3D cameraPos = position();

    QVector3D toCenter = (m_target - cameraPos).normalized();

    QVector3D surfaceUp = -toCenter;
    QVector3D worldUp(0.0f, 1.0f, 0.0f);

    QVector3D cameraRight = QVector3D::crossProduct(toCenter, worldUp);

    if (cameraRight.lengthSquared() < 0.0001f) {
        cameraRight = QVector3D(1.0f, 0.0f, 0.0f);
    }

    cameraRight.normalize();

    QVector3D orbitUp = QVector3D::crossProduct(cameraRight, toCenter).normalized();
    QVector3D horizonDir = QVector3D::crossProduct(surfaceUp, cameraRight).normalized();

    float permission = horizonPermission();

    float horizonBlend = m_horizonLook * permission * 0.92f;

    QVector3D baseViewDir =
        (toCenter * (1.0f - horizonBlend)
       + horizonDir * horizonBlend).normalized();

    QVector3D baseViewUp =
        (orbitUp * (1.0f - horizonBlend)
       + surfaceUp * horizonBlend).normalized();

    float effectiveYaw = m_cameraYawOffset * permission;

    QQuaternion yawRotation =
        QQuaternion::fromAxisAndAngle(baseViewUp, effectiveYaw);

    QVector3D viewDir =
        yawRotation.rotatedVector(baseViewDir).normalized();

    QVector3D viewUp = baseViewUp;

    QMatrix4x4 view;
    view.setToIdentity();
    view.lookAt(cameraPos, cameraPos + viewDir, viewUp);

    return view;
}

QMatrix4x4 GlobeCamera::projectionMatrix() const
{
    QMatrix4x4 projection;
    projection.setToIdentity();
    projection.perspective(45.0f, m_aspect, 0.01f, 100.0f);
    return projection;
}

float GlobeCamera::horizonPermission() const
{
    const float horizonStartDistance = 2.00f;
    const float horizonFullDistance = m_minDistance;

    float t = (horizonStartDistance - m_distance)
            / (horizonStartDistance - horizonFullDistance);

    t = std::clamp(t, 0.0f, 1.0f);

    return t * t * (3.0f - 2.0f * t);
}