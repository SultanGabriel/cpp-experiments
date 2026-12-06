#include "msfs24_telemetry.h"

#include <cmath>

namespace sx::msfs24 {

bool isValidTelemetry(const Msfs24TelemetrySnapshot& snapshot, QString* reason)
{
    const auto invalid = [reason](const QString& message) {
        if (reason) {
            *reason = message;
        }
        return false;
    };

    if (!std::isfinite(snapshot.latitudeDegrees) ||
        snapshot.latitudeDegrees < -90.0 || snapshot.latitudeDegrees > 90.0) {
        return invalid(QStringLiteral("Latitude is outside [-90, 90] degrees."));
    }
    if (!std::isfinite(snapshot.longitudeDegrees) ||
        snapshot.longitudeDegrees < -180.0 || snapshot.longitudeDegrees > 180.0) {
        return invalid(QStringLiteral("Longitude is outside [-180, 180] degrees."));
    }
    if (!std::isfinite(snapshot.altitudeFeet) ||
        !std::isfinite(snapshot.trueHeadingDegrees) ||
        !std::isfinite(snapshot.groundSpeedKnots) ||
        !std::isfinite(snapshot.trueAirspeedKnots)) {
        return invalid(QStringLiteral("Telemetry contains a non-finite numeric value."));
    }
    if (snapshot.trueHeadingDegrees < 0.0 || snapshot.trueHeadingDegrees >= 360.0 ||
        snapshot.groundSpeedKnots < 0.0 || snapshot.trueAirspeedKnots < 0.0) {
        return invalid(QStringLiteral("Heading or speed is outside its valid range."));
    }
    if (reason) {
        reason->clear();
    }
    return true;
}

} // namespace sx::msfs24
