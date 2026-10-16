#pragma once

#include "world/world_types.h"

#include <QString>

struct PlayerProfile {
    QString name;
    QString callsign;
    QString experience;
};

struct CompanyProfile {
    QString name;
    QString shortName;
    QString focus;
    QString headquartersAirport;
};

struct NewSaveDraft {
    QString saveName;
    QString worldId = "default-world";
    WorldAirport startingAirport;
    PlayerProfile player;
    CompanyProfile company;
};
