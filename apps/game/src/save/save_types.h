#pragma once

#include <QString>
#include <QtGlobal>

// V0.1.0 uses one controlled starting balance. It is stored as minor units
// in SQLite, so this represents EUR 100,000.00 when the save uses EUR.
constexpr qint64 kDefaultInitialCashMinor = 10'000'000;

struct SaveMetadata {
    int schemaVersion = 0;
    QString saveName;
    QString worldId;
    QString worldContentVersion;
    QString gameVersion;
    qint64 createdAt = 0;
    qint64 lastPlayedAt = 0;
    qint64 currentSimulationDay = 0;
    qint64 worldSeed = 0;
};

struct SavePlayer {
    qint64 id = 0;
    QString displayName;
    QString callsign;
    QString experience;
};

struct SaveCompany {
    qint64 id = 0;
    QString name;
    QString shortName;
    QString focus;
    QString headquartersAirportId;
    QString currencyCode;
    qint64 balanceMinor = 0;
};

struct SaveSummary {
    SaveMetadata metadata;
    SavePlayer player;
    SaveCompany company;
    QString path;
};
