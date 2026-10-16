#pragma once

#include <QString>
#include <QtGlobal>

struct SaveMetadata {
    QString saveName;
    QString worldId;
    QString worldContentVersion;
    QString gameVersion;
    qint64 createdAt = 0;
    qint64 lastPlayedAt = 0;
    qint64 simulationTime = 0;
    qint64 worldSeed = 0;
};

struct SaveCompany {
    qint64 id = 0;
    QString name;
    QString shortName;
    QString focus;
    QString headquartersAirportId;
    double balance = 0.0;
};
