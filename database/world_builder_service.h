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

    WorldBuildResult build(const WorldBuildOptions& options) const;
};
