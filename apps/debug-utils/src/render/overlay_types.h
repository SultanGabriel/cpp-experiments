#pragma once

#include <QString>
#include <QVector3D>
#include <QVector4D>
#include <QVariantMap>

enum class OverlayFeatureType {
    Airport,
    Waypoint,
    Fix,
    VOR,
    NDB,
    UserPoint,
    FlightPlanPoint
};

enum class OverlaySymbolType {
    AirportCircle,
    WaypointTriangle,
    FixDiamond,
    VorHexagon,
    NdbCircleCross,
    UserPin
};

struct OverlayFeature {
    OverlayFeatureType type = OverlayFeatureType::UserPoint;

    QString id;
    QString ident;
    QString name;

    double lat = 0.0;
    double lon = 0.0;

    float importance = 0.5f;
    QVariantMap metadata;
};

struct MarkerInstance {
    QVector3D localPosition;
    QVector4D color;

    float size = 0.01f;
    float importance = 0.5f;

    OverlaySymbolType symbol = OverlaySymbolType::AirportCircle;

    // CPU/UI only. Do not upload this to GPU later.
    QString label;
};
