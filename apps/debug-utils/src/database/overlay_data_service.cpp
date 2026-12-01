#include "overlay_data_service.h"

OverlayDataService::OverlayDataService(
    AirportRepository* airportRepo
)
    : m_airportRepo(airportRepo)
{
}

QVector<MarkerInstance> OverlayDataService::loadAirportMarkers(int limit)
{
    QVector<Airport> airports = m_airportRepo->majorAirports(limit);
    return OverlayFeatureMapper::airportsToMarkers(airports);
}