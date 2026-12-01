#pragma once

#include <QMatrix4x4>
#include <QVector3D>

struct RenderContext {
    QMatrix4x4 projection;
    QMatrix4x4 view;
    QMatrix4x4 model;
    QVector3D cameraPos;
};