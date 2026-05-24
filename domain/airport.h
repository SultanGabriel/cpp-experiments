#pragma once
#include <QString>

struct Airport {
    int id = -1;
    QString ident;
    QString name;
    QString city;
    QString country;

    double lat = 0.0;
    double lon = 0.0;
    int altitudeFt = 0;

    int runwayCount = 0;
    int approachCount = 0;
    int longestRunwayLengthFt = 0;
};