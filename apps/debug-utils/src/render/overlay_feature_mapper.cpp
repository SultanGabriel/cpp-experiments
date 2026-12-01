#include "overlay_feature_mapper.h"

#include <QtMath>
#include <cmath>
#include <algorithm>

namespace OverlayFeatureMapper {

QVector3D geoToSphere(double latDeg, double lonDeg, float radius)
{
    float lat = qDegreesToRadians(float(latDeg));
    float lon = qDegreesToRadians(float(-lonDeg + 180.0)); // earth is flipped u = 1 - j / slices


	float x = radius * cos(lat) * cos(lon);
	float y = radius * sin(lat);
	float z = radius * cos(lat) * sin(lon);

    return QVector3D(x, y, z);
}

QVector<OverlayFeature> airportsToFeatures(const QVector<Airport>& airports)
{
    QVector<OverlayFeature> features;
    features.reserve(airports.size());

    for (const Airport& airport : airports) {
        OverlayFeature feature;

        feature.type = OverlayFeatureType::Airport;
        feature.id = QString::number(airport.id);
        feature.ident = airport.ident;
        feature.name = airport.name;
        feature.lat = airport.lat;
        feature.lon = airport.lon;

        float runwayFactor = std::clamp(
            float(airport.longestRunwayLengthFt) / 14000.0f,
            0.25f,
            1.0f
        );

        feature.importance = runwayFactor;
        feature.metadata["city"] = airport.city;
        feature.metadata["country"] = airport.country;
        feature.metadata["longestRunwayLengthFt"] = airport.longestRunwayLengthFt;

        features.push_back(feature);
    }

    return features;
}

MarkerInstance featureToMarker(const OverlayFeature& feature)
{
    MarkerInstance marker;

    marker.localPosition = geoToSphere(feature.lat, feature.lon);
    marker.importance = feature.importance;
    marker.label = feature.ident;

    switch (feature.type) {
    case OverlayFeatureType::Airport:
        marker.symbol = OverlaySymbolType::AirportCircle;
        marker.color = QVector4D(1.0f, 0.72f, 0.20f, 0.95f);
        marker.size = 0.010f + feature.importance * 0.010f;
        break;

    case OverlayFeatureType::Waypoint:
    case OverlayFeatureType::Fix:
        marker.symbol = OverlaySymbolType::FixDiamond;
        marker.color = QVector4D(0.25f, 0.85f, 1.0f, 0.90f);
        marker.size = 0.008f;
        break;

    case OverlayFeatureType::VOR:
        marker.symbol = OverlaySymbolType::VorHexagon;
        marker.color = QVector4D(0.45f, 0.65f, 1.0f, 0.95f);
        marker.size = 0.011f;
        break;

    case OverlayFeatureType::NDB:
        marker.symbol = OverlaySymbolType::NdbCircleCross;
        marker.color = QVector4D(0.75f, 0.55f, 1.0f, 0.95f);
        marker.size = 0.010f;
        break;

    default:
        marker.symbol = OverlaySymbolType::UserPin;
        marker.color = QVector4D(1.0f, 1.0f, 1.0f, 0.9f);
        marker.size = 0.009f;
        break;
    }

    return marker;
}
QVector<MarkerInstance> featuresToMarkers(const QVector<OverlayFeature>& features)
{
    QVector<MarkerInstance> markers;
    markers.reserve(features.size());

    for (const OverlayFeature& feature : features) {
        markers.push_back(featureToMarker(feature));
    }

    return markers;
}

QVector<MarkerInstance> airportsToMarkers(const QVector<Airport>& airports)
{
    return featuresToMarkers(airportsToFeatures(airports));
}

}
