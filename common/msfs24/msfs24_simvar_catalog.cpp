#include "msfs24_simvar_catalog.h"

namespace sx::msfs24 {

QVector<Msfs24SimVarDescriptor> msfs24PistonEngineHealthCatalog()
{
    using Source = Msfs24CatalogSource;
    using D = Msfs24SimVarDescriptor;
    QVector<D> rows;
    const auto add = [&rows](const char* id, const char* group, const char* label,
                             const char* simVar, const char* unit, int type,
                             bool damage = false) {
        rows.push_back({QString::fromLatin1(id), QString::fromLatin1(group),
                        QString::fromLatin1(label), QString::fromLatin1(simVar),
                        QString::fromLatin1(unit), type, Source::Official, true, damage});
    };

    add("engine.damage", "Engine 1/Damage and failure", "Engine damage", "GENERAL ENG DAMAGE PERCENT:1", "percent", 0, true);
    add("engine.oil_leaked", "Engine 1/Damage and failure", "Oil leaked", "GENERAL ENG OIL LEAKED PERCENT:1", "percent", 0, true);
    add("engine.general_failed", "Engine 1/Damage and failure", "General engine failed", "GENERAL ENG FAILED:1", "bool", 1, true);
    add("engine.failed", "Engine 1/Damage and failure", "Engine failed", "ENG FAILED:1", "bool", 1, true);
    add("engine.on_fire", "Engine 1/Damage and failure", "Engine on fire", "ENG ON FIRE:1", "bool", 1, true);
    add("engine.fire_detected", "Engine 1/Damage and failure", "Fire detected", "GENERAL ENG FIRE DETECTED:1", "bool", 1, true);

    add("engine.oil_pressure", "Engine 1/Oil", "Oil pressure", "ENG OIL PRESSURE:1", "psf", 0);
    add("engine.oil_temperature", "Engine 1/Oil", "Oil temperature", "ENG OIL TEMPERATURE:1", "rankine", 0);
    add("engine.oil_quantity", "Engine 1/Oil", "Oil quantity", "ENG OIL QUANTITY:1", "percent over 100", 0);

    add("engine.combustion", "Engine 1/Temperature and combustion", "Combustion", "GENERAL ENG COMBUSTION:1", "bool", 1);
    add("engine.cylinder_head_temperature", "Engine 1/Temperature and combustion", "Cylinder head temperature", "ENG CYLINDER HEAD TEMPERATURE:1", "rankine", 0);
    add("engine.exhaust_gas_temperature", "Engine 1/Temperature and combustion", "Exhaust gas temperature", "ENG EXHAUST GAS TEMPERATURE:1", "rankine", 0);
    add("engine.manifold_pressure", "Engine 1/Temperature and combustion", "Manifold pressure", "ENG MANIFOLD PRESSURE:1", "inHg", 0);
    add("engine.rpm", "Engine 1/Temperature and combustion", "RPM", "GENERAL ENG RPM:1", "rpm", 0);
    add("engine.vibration", "Engine 1/Temperature and combustion", "Vibration", "ENG VIBRATION:1", "number", 0);

    add("engine.elapsed_time", "Engine 1/Runtime and fuel", "Elapsed time", "GENERAL ENG ELAPSED TIME:1", "hours", 0);
    add("engine.hobbs_time", "Engine 1/Runtime and fuel", "Hobbs elapsed time", "GENERAL ENG HOBBS ELAPSED TIME:1", "seconds", 0);
    add("engine.fuel_flow", "Engine 1/Runtime and fuel", "Fuel flow", "ENG FUEL FLOW GPH:1", "gallons per hour", 0);
    add("engine.fuel_pressure", "Engine 1/Runtime and fuel", "Fuel pressure", "GENERAL ENG FUEL PRESSURE:1", "psi", 0);

    add("airframe.structural_ice", "Airframe", "Structural ice", "STRUCTURAL ICE PCT", "percent over 100", 0, true);
    add("airframe.pitot_ice", "Airframe", "Pitot ice", "PITOT ICE PCT", "percent over 100", 0, true);
    add("airframe.touchdown_velocity", "Airframe", "Touchdown normal velocity", "PLANE TOUCHDOWN NORMAL VELOCITY", "feet per second", 0);
    add("airframe.touchdown_bank", "Airframe", "Touchdown bank", "PLANE TOUCHDOWN BANK DEGREES", "degrees", 0);

    add("environment.surface_type", "Environment", "Surface type", "SURFACE TYPE", "enum", 1);
    add("environment.surface_condition", "Environment", "Surface condition", "SURFACE CONDITION", "enum", 1);
    add("environment.parking_state", "Environment", "Parking state", "PLANE IN PARKING STATE", "bool", 1);
    add("environment.on_runway", "Environment", "On any runway", "ON ANY RUNWAY", "bool", 1);
    return rows;
}

} // namespace sx::msfs24
