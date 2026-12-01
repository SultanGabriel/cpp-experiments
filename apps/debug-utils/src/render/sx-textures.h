#pragma once
#include <QMap>
#include <QStringList>

struct EarthTextures {
    QString color;
    QString bump;
    QString specular;
    QString night;
};

extern QMap<QString, EarthTextures> TEXTURES;
extern QStringList sx_texture_resolutions;
