#pragma once

#include <QString>

struct AirportOption {
    QString ident;
    QString name;
    QString city;
    QString country;
    QString region;
    QString role;
    QString elevation;
    QString longestRunway;
    QString surface;
    int runwayCount = 0;
    bool hasJetFuel = false;
    bool hasCargoParking = false;
};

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
    AirportOption startingAirport;
    PlayerProfile player;
    CompanyProfile company;
};
