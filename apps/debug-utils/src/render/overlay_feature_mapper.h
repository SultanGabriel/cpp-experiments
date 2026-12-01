#pragma once

#include <QVector>
#include <QVector3D>

#include "domain/airport.h"
#include "overlay_renderer.h"
#include "overlay_types.h"

namespace OverlayFeatureMapper {




QVector3D geoToSphere(double latDeg, double lonDeg, float radius = 1.012f);

QVector<OverlayFeature> airportsToFeatures(const QVector<Airport>& airports);
QVector<MarkerInstance> airportsToMarkers(const QVector<Airport>& airports);

MarkerInstance featureToMarker(const OverlayFeature& feature);
QVector<MarkerInstance> featuresToMarkers(const QVector<OverlayFeature>& features);

}
