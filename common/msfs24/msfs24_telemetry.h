#pragma once

#include "msfs24_types.h"

#include <QString>

namespace sx::msfs24 {

bool isValidTelemetry(const Msfs24TelemetrySnapshot& snapshot,
                      QString* reason = nullptr);

} // namespace sx::msfs24
