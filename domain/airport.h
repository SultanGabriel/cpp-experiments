#pragma once
#include <QString>

struct Airport {
    int id = -1;
    QString ident;
    QString icao;
    QString iata;
    QString faa;
    QString localCode;
    QString name;
    QString city;
    QString state;
    QString country;
    QString region;

    double lat = 0.0;
    double lon = 0.0;
    int altitudeFt = 0;

    int runwayCount = 0;
    int hardRunwayCount = 0;
    int softRunwayCount = 0;
    int waterRunwayCount = 0;
    int runwayLightCount = 0;
    int runwayEndClosedCount = 0;
    int runwayEndVasiCount = 0;
    int runwayEndAlsCount = 0;
    int runwayEndIlsCount = 0;
    int approachCount = 0;
    int ilsCount = 0;
    int longestRunwayLengthFt = 0;
    int longestRunwayWidthFt = 0;
    double longestRunwayHeading = 0.0;
    QString longestRunwaySurface;

    int parkingGateCount = 0;
    int parkingRampCount = 0;
    int parkingCargoCount = 0;
    int militaryCargoParkingCount = 0;
    int militaryCombatParkingCount = 0;
    int apronCount = 0;
    int taxiPathCount = 0;
    int helipadCount = 0;
    int jetwayCount = 0;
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
    bool isClosed = false;
    bool is3d = false;
    bool isMilitary = false;
    bool isAddon = false;
};
