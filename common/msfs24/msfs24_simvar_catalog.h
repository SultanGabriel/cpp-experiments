#pragma once

#include "msfs24_types.h"

namespace sx::msfs24 {

// Code-defined, official generic SimVar coverage for the first piston-engine
// health catalog. Aircraft-specific LVars/HVars belong in separately versioned
// profiles with explicit official, observed, or community provenance.
QVector<Msfs24SimVarDescriptor> msfs24PistonEngineHealthCatalog();

} // namespace sx::msfs24
