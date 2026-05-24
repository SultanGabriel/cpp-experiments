#pragma once
#include <QString>

enum class NavFeatureType {
    Airport,
    Waypoint,
    Vor,
    Ndb,
    Ils
};

struct NavFeature {
    int id = -1;
    QString ident;
    QString name;
    QString typeLabel;
    NavFeatureType type;

    double lat = 0.0;
    double lon = 0.0;
    int altitudeFt = 0;
};