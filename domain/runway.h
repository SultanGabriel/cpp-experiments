#pragma once
#include <QString>

struct Runway {
    int id = -1;
    int airportId = -1;

    QString primaryName;
    QString secondaryName;
    QString surface;

    double primaryLat = 0.0;
    double primaryLon = 0.0;
    double secondaryLat = 0.0;
    double secondaryLon = 0.0;

    double lengthFt = 0.0;
    double widthFt = 0.0;
};