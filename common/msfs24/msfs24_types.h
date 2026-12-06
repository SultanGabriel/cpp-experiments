#pragma once

#include <QString>
#include <QVariant>
#include <QVector>

namespace sx::msfs24 {

// Transport state only; it has no game-flight or contract semantics.
enum class Msfs24ConnectionState {
    Disconnected,
    Connecting,
    Connected,
    Failed,
};

// Read-only simulator facts. Coordinates are decimal degrees; altitude and
// speeds are feet and knots; heading is true degrees.
struct Msfs24TelemetrySnapshot {
    double latitudeDegrees = 0.0;
    double longitudeDegrees = 0.0;
    double altitudeFeet = 0.0;
    double trueHeadingDegrees = 0.0;
    double groundSpeedKnots = 0.0;
    double trueAirspeedKnots = 0.0;
    bool onGround = false;
    bool parkingBrakeSet = false;
    bool engineRunning = false;
    bool paused = false;
    QString aircraftTitle;
};

struct Msfs24AircraftIdentity {
    QString title;
    QString loadedAircraftPath;
    qint64 updatedAtMs = 0;
};

enum class Msfs24CatalogSource {
    Official,
    Observed,
    Community,
};

enum class Msfs24VariableStatus {
    Untested,
    Available,
    Unavailable,
    RequestFailed,
    Stale,
};

struct Msfs24SimVarDescriptor {
    QString id;
    QString groupPath;
    QString label;
    QString simVarName;
    QString unitName;
    // Kept SDK-independent in the public catalog model. The connection maps
    // 0 to SIMCONNECT_DATATYPE_FLOAT64 and 1 to SIMCONNECT_DATATYPE_INT32.
    int dataType = 0;
    Msfs24CatalogSource source = Msfs24CatalogSource::Official;
    bool indexed = false;
    bool damageRelated = false;
};

struct Msfs24SimVarValue {
    Msfs24SimVarDescriptor descriptor;
    QVariant value;
    Msfs24VariableStatus status = Msfs24VariableStatus::Untested;
    qint64 updatedAtMs = 0;
};

} // namespace sx::msfs24
