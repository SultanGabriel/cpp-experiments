#pragma once
#include "airport_repository.h"
#include <msfs24/msfs24_types.h>

struct AirportContext {
    enum class MatchMethod { None, ExactIdentifier, IdentifierCandidate, NearestDatabaseAirport, Ambiguous };
    enum class Confidence { None, Exact, Likely, GeometryFallback, Ambiguous };
    Airport airport;
    double distanceNm = 0.0;
    double bearingDegrees = 0.0;
    MatchMethod method = MatchMethod::None;
    Confidence confidence = Confidence::None;
    bool resolved = false;
};

class AirportContextResolver {
public:
    explicit AirportContextResolver(AirportRepository* repository) : m_repository(repository) {}
    AirportContext resolve(const sx::msfs24::Msfs24TelemetrySnapshot& telemetry,
                           const QString& simulatorIdentifier = QString(), QString* error = nullptr) const;
private:
    AirportRepository* m_repository = nullptr;
};
