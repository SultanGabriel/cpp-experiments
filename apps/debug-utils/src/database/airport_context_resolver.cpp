#include "airport_context_resolver.h"
#include <cmath>

AirportContext AirportContextResolver::resolve(const sx::msfs24::Msfs24TelemetrySnapshot& telemetry,
                                               const QString& simulatorIdentifier, QString* error) const
{
    AirportContext context;
    if (!m_repository || !std::isfinite(telemetry.latitudeDegrees) || !std::isfinite(telemetry.longitudeDegrees))
        return
            context;
    const QString id = simulatorIdentifier.trimmed().toUpper();
    if (!id.isEmpty())
    {
        const auto candidates = m_repository->findByIdentifiers({id}, error);
        if (candidates.size() == 1)
        {
            context.airport = candidates.first();
            context.method = AirportContext::MatchMethod::ExactIdentifier;
            context.confidence = AirportContext::Confidence::Exact;
            context.resolved = true;
        }
        else if (candidates.size() > 1)
        {
            context.method = AirportContext::MatchMethod::Ambiguous;
            context.confidence = AirportContext::Confidence::Ambiguous;
        }
    }
    if (!context.resolved && context.method != AirportContext::MatchMethod::Ambiguous)
    {
        const auto nearest = m_repository->findNearest(telemetry.latitudeDegrees, telemetry.longitudeDegrees, 75.0,
                                                       error);
        if (nearest.found)
        {
            context.airport = nearest.airport;
            context.distanceNm = nearest.distanceNm;
            context.bearingDegrees = nearest.bearingDegrees;
            context.method = AirportContext::MatchMethod::NearestDatabaseAirport;
            context.confidence = AirportContext::Confidence::GeometryFallback;
            context.resolved = true;
        }
    }
    if (context.resolved && context.distanceNm == 0.0)
    {
        const auto nearest = m_repository->findNearest(telemetry.latitudeDegrees, telemetry.longitudeDegrees, 75.0,
                                                       nullptr);
        if (nearest.found && nearest.airport.id == context.airport.id)
        {
            context.distanceNm = nearest.distanceNm;
            context.bearingDegrees = nearest.bearingDegrees;
        }
    }
    return context;
}
