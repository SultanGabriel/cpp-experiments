#pragma once

#include <QString>
#include <QVector>
#include <QtGlobal>

// These are data-transfer models, not widgets. They describe what the world
// database gives the game and can therefore be used by UI, gameplay, and
// save-generation code without making those systems know about SQL.
struct WorldMetadata {
    QString worldId;
    int schemaVersion = 0;
    QString contentVersion;
    QString sourceVersion;
    qint64 createdAt = 0;
};

struct WorldAirport {
    // Stable game/world identity.
    QString id;
    QString ident;
    QString icao;
    QString iata;

    // Human-facing identity and location.
    QString name;
    QString city;
    QString country;
    QString region;
    double latitude = 0.0;
    double longitude = 0.0;
    int altitudeFt = 0;

    // Useful infrastructure facts already derived by the world builder.
    int runwayCount = 0;
    int longestRunwayLengthFt = 0;
    QString longestRunwaySurface;
    int parkingGateCount = 0;
    int parkingCargoCount = 0;
    int communicationCount = 0;
    bool hasJetFuel = false;
    bool hasCargoParking = false;
    bool isMilitary = false;
    bool isAddon = false;

    // Game-facing profile data. This comes from airport_profile, not airport.
    QString airportRole;
    QString airportClass;
    int gameFitScore = 0;
    QString gameFitBand;
};

struct AirportQuery {
    QString searchText;
    bool includeClosed = false;
    int limit = 50;
    int offset = 0;
};

struct AirportPage {
    QVector<WorldAirport> airports;
    int totalCount = 0;

    bool hasPreviousPage() const { return queryOffset > 0; }
    bool hasNextPage() const { return queryOffset + airports.size() < totalCount; }

    // Kept with the result so a view can calculate the next page without
    // maintaining a second pagination state object.
    int queryOffset = 0;
};
