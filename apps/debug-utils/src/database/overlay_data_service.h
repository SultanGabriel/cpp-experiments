#include <QVector>

#include "airport_repository.h"
#include "../render/overlay_feature_mapper.h"
#include "../render/overlay_renderer.h"

class OverlayDataService {
public:
    explicit OverlayDataService(AirportRepository* airportRepo);

    QVector<MarkerInstance> loadAirportMarkers(int limit = 1000);

private:
    AirportRepository* m_airportRepo = nullptr;
};