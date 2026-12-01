#include "sx-textures.h"

QStringList sx_texture_resolutions = { "1k", "2k", "4k", "10k" };
QMap<QString, EarthTextures> TEXTURES = {
    {"1k", {"textures/1k/earthmap1k.jpg", "textures/1k/earthbump1k.jpg", "textures/1k/earthspec1k.jpg", "textures/1k/earthlights1k.jpg"}},
    {"2k", {"textures/2k/8081_earthmap2k.jpg", "textures/2k/8081_earthbump2k.jpg", "textures/2k/8081_earthspec2k.jpg", "textures/2k/8081_earthlights2k.jpg"}},
    {"4k", {"textures/4k/8081_earthmap4k.jpg", "textures/4k/8081_earthbump4k.jpg", "textures/4k/8081_earthspec4k.jpg", "textures/4k/8081_earthlights4k.jpg"}},
    {"10k", {"textures/10k/8081_earthmap10k.jpg", "textures/10k/8081_earthbump10k.jpg", "textures/10k/8081_earthspec10k.jpg", "textures/10k/8081_earthlights10k.jpg"}},
};
