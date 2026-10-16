#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

#include "../domain/airport.h"
#include "airport_repository.h"

struct WorldCommodityDefinition {
    QString id;
    QString name;
    double basePrice = 0.0;
    double volatility = 0.0;
    double targetStock = 0.0;
};

QVector<WorldCommodityDefinition> defaultWorldCommodities();

struct WorldBuildOptions {
    QString sourcePath;
    QString outputPath;
    QString worldId = "msfs24-world";
    QString contentVersion = "0.1.0";
    int airportLimit = 500000;
    AirportQuery airportQuery;
    QVector<WorldCommodityDefinition> commodities;
    bool useSelectedAirports = false;
    QVector<int> selectedAirportIds;
};

struct WorldBuildResult {
    bool success = false;
    int airportCount = 0;
    int marketProfileCount = 0;
    QString outputPath;
    QString error;
    QStringList messages;
};

struct WorldProfileQuery {
    QString text;
    QString role;
    QString airportClass;
    int minGameFitScore = 0;
    int pageSize = 100;
    int page = 0;
    QString sortKey = "ident";
    bool sortDescending = false;
};

struct WorldAirportProfile {
    QString airportId;
    int sourceAirportId = -1;
    QString ident;
    QString icao;
    QString iata;
    QString name;
    QString city;
    QString state;
    QString country;
    QString region;
    double lat = 0.0;
    double lon = 0.0;
    int altitudeFt = 0;
    bool isClosed = false;
    int runwayCount = 0;
    int hardRunwayCount = 0;
    int softRunwayCount = 0;
    int waterRunwayCount = 0;
    int runwayLightCount = 0;
    int runwayEndClosedCount = 0;
    int runwayEndVasiCount = 0;
    int runwayEndAlsCount = 0;
    int longestRunwayLengthFt = 0;
    int longestRunwayWidthFt = 0;
    QString longestRunwaySurface;
    int approachCount = 0;
    int ilsCount = 0;
    int parkingCargoCount = 0;
    int parkingGateCount = 0;
    int jetwayCount = 0;
    int helipadCount = 0;
    int apronCount = 0;
    int taxiPathCount = 0;
    int startCount = 0;
    int communicationCount = 0;
    int lnmRating = 0;
    bool hasAvgas = false;
    bool hasJetFuel = false;
    bool hasTowerObject = false;
    bool hasAtis = false;
    bool hasAwos = false;
    bool hasAsos = false;
    bool hasUnicom = false;
    bool isMilitary = false;
    bool isAddon = false;
    bool is3d = false;

    QString role;
    QString airportClass;
    bool hasHardRunway = false;
    bool hasInstrumentApproach = false;
    bool hasPrecisionApproach = false;
    bool hasVerticalGuidance = false;
    double marketSize = 0.0;
    double cargoScore = 0.0;
    double infrastructureScore = 0.0;
    double instrumentScore = 0.0;
    double accessScore = 0.0;
    double remoteScore = 0.0;
    double logisticsScore = 0.0;
    double flightCapabilityScore = 0.0;
    double distinctivenessScore = 0.0;
    double dataCompletenessScore = 0.0;
    int gameFitScore = 0;
    QString gameFitBand;
    int gameFitVersion = 0;
    qint64 profileSeed = 0;
};

struct WorldProfilePage {
    QVector<WorldAirportProfile> profiles;
    int totalCount = 0;
};

class WorldBuilderService {
public:
    AirportPage queryAirports(const QString& sourcePath,
                              const AirportQuery& query,
                              QString* error = nullptr) const;
    QVector<Airport> queryAirportsByIdentifiers(const QString& sourcePath,
                                                const QStringList& identifiers,
                                                QString* error = nullptr) const;
    QStringList queryAirportLocations(const QString& sourcePath,
                                      QString* error = nullptr) const;
    WorldProfilePage queryWorldProfiles(const QString& worldPath,
                                        const WorldProfileQuery& query,
                                        QString* error = nullptr) const;
    bool updateWorldProfile(const QString& worldPath,
                            const WorldAirportProfile& profile,
                            QString* error = nullptr) const;

    WorldBuildResult build(const WorldBuildOptions& options) const;
};
