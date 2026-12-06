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
    add("engine.fuel_flow_pph", "Engine 1/Runtime and fuel", "Fuel flow mass", "ENG FUEL FLOW PPH:1", "pounds per hour", 0);
    add("engine.fuel_pressure", "Engine 1/Runtime and fuel", "Fuel pressure", "GENERAL ENG FUEL PRESSURE:1", "psi", 0);
    add("engine.fuel_pump_on", "Engine 1/Runtime and fuel", "Fuel pump on", "GENERAL ENG FUEL PUMP ON:1", "bool", 1);
    add("engine.fuel_pump_switch", "Engine 1/Runtime and fuel", "Fuel pump switch", "GENERAL ENG FUEL PUMP SWITCH:1", "bool", 1);
    add("engine.fuel_valve", "Engine 1/Runtime and fuel", "Fuel valve", "GENERAL ENG FUEL VALVE:1", "number", 0);
    add("engine.mixture", "Engine 1/Runtime and fuel", "Mixture lever position", "GENERAL ENG MIXTURE LEVER POSITION:1", "percent", 0);
    add("engine.percent_max_rpm", "Engine 1/Runtime and fuel", "Percent max RPM", "GENERAL ENG PCT MAX RPM:1", "percent", 0);
    add("engine.max_reached_rpm", "Engine 1/Runtime and fuel", "Max reached RPM", "GENERAL ENG MAX REACHED RPM:1", "rpm", 0);

    add("fuel.total_quantity", "Fuel system", "Total quantity", "FUEL TOTAL QUANTITY", "gallons", 0);
    add("fuel.total_weight", "Fuel system", "Total quantity weight", "FUEL TOTAL QUANTITY WEIGHT", "pounds", 0);
    add("fuel.left_quantity", "Fuel system", "Left quantity", "FUEL LEFT QUANTITY", "gallons", 0);
    add("fuel.right_quantity", "Fuel system", "Right quantity", "FUEL RIGHT QUANTITY", "gallons", 0);
    add("fuel.selected_quantity", "Fuel system", "Selected quantity", "FUEL SELECTED QUANTITY", "gallons", 0);
    add("fuel.tank_selector", "Fuel system", "Tank selector", "FUEL TANK SELECTOR", "enum", 2);
    add("fuel.cross_feed", "Fuel system", "Cross feed", "FUEL CROSS FEED", "bool", 1);
    add("fuel.unusable_total", "Fuel system", "Unusable total", "UNUSABLE FUEL TOTAL QUANTITY", "gallons", 0);
    add("fuel.weight_per_gallon", "Fuel system", "Weight per gallon", "FUEL WEIGHT PER GALLON", "pounds", 0);

    add("electrical.master_battery", "Electrical system", "Master battery", "ELECTRICAL MASTER BATTERY", "bool", 1);
    add("electrical.master_alternator", "Electrical system", "Master alternator", "ELECTRICAL MASTER ALTERNATOR", "bool", 1);
    add("electrical.battery_voltage", "Electrical system", "Battery voltage", "ELECTRICAL BATTERY VOLTAGE", "volts", 0);
    add("electrical.battery_load", "Electrical system", "Battery load", "ELECTRICAL BATTERY LOAD", "amperes", 0);
    add("electrical.main_bus_voltage", "Electrical system", "Main bus voltage", "ELECTRICAL MAIN BUS VOLTAGE", "volts", 0);
    add("electrical.genalt_bus_voltage", "Electrical system", "Gen/alt bus voltage", "ELECTRICAL GENALT BUS VOLTAGE", "volts", 0);
    add("electrical.avionics_bus_voltage", "Electrical system", "Avionics bus voltage", "ELECTRICAL AVIONICS BUS VOLTAGE", "volts", 0);
    add("electrical.generator_active", "Electrical system", "Generator active", "GENERAL ENG GENERATOR ACTIVE:1", "bool", 1);
    add("electrical.generator_switch", "Electrical system", "Generator switch", "GENERAL ENG GENERATOR SWITCH:1", "bool", 1);
    add("electrical.avionics_master", "Electrical system", "Avionics master", "AVIONICS MASTER SWITCH:1", "bool", 1);

    add("airframe.structural_ice", "Airframe", "Structural ice", "STRUCTURAL ICE PCT", "percent over 100", 0, true);
    add("airframe.pitot_ice", "Airframe", "Pitot ice", "PITOT ICE PCT", "percent over 100", 0, true);
    add("airframe.touchdown_velocity", "Airframe", "Touchdown normal velocity", "PLANE TOUCHDOWN NORMAL VELOCITY", "feet per second", 0);
    add("airframe.touchdown_bank", "Airframe", "Touchdown bank", "PLANE TOUCHDOWN BANK DEGREES", "degrees", 0);
    add("stress.g_force", "Landing stress", "G force", "G FORCE", "G force", 0);
    add("stress.stall_warning", "Landing stress", "Stall warning", "STALL WARNING", "bool", 1);
    add("stress.overspeed_warning", "Landing stress", "Overspeed warning", "OVERSPEED WARNING", "bool", 1);
    add("stress.airspeed_indicated", "Landing stress", "Indicated airspeed", "AIRSPEED INDICATED", "knots", 0);
    add("stress.airspeed_barber", "Landing stress", "Airspeed barber pole", "AIRSPEED BARBER POLE", "knots", 0);
    add("stress.altitude_agl", "Landing stress", "Altitude above ground", "PLANE ALT ABOVE GROUND", "feet", 0);
    add("stress.vertical_speed", "Landing stress", "Vertical speed", "VERTICAL SPEED", "feet per minute", 0);
    add("stress.touchdown_pitch", "Landing stress", "Touchdown pitch", "PLANE TOUCHDOWN PITCH DEGREES", "degrees", 0);
    add("stress.touchdown_heading", "Landing stress", "Touchdown heading", "PLANE TOUCHDOWN HEADING DEGREES TRUE", "degrees", 0);

    add("icing.structural", "Icing and environment", "Structural ice", "STRUCTURAL ICE PCT", "percent over 100", 0, true);
    add("icing.pitot", "Icing and environment", "Pitot ice", "PITOT ICE PCT", "percent over 100", 0, true);
    add("icing.pitot_heat", "Icing and environment", "Pitot heat", "PITOT HEAT", "bool", 1);
    add("icing.pitot_heat_switch", "Icing and environment", "Pitot heat switch", "PITOT HEAT SWITCH:1", "bool", 1);
    add("icing.carb_heat_available", "Icing and environment", "Carb heat available", "CARB HEAT AVAILABLE", "bool", 1);
    add("icing.ambient_temperature", "Icing and environment", "Ambient temperature", "AMBIENT TEMPERATURE", "celsius", 0);
    add("icing.total_air_temperature", "Icing and environment", "Total air temperature", "TOTAL AIR TEMPERATURE", "celsius", 0);
    add("icing.wind_velocity", "Icing and environment", "Ambient wind velocity", "AMBIENT WIND VELOCITY", "knots", 0);
    add("icing.ambient_pressure", "Icing and environment", "Ambient pressure", "AMBIENT PRESSURE", "inHg", 0);
    add("icing.in_cloud", "Icing and environment", "Ambient in cloud", "AMBIENT IN CLOUD", "bool", 1);

    add("brakes.left", "Brake and parking", "Left brake", "BRAKE LEFT POSITION", "position", 0);
    add("brakes.right", "Brake and parking", "Right brake", "BRAKE RIGHT POSITION", "position", 0);
    add("brakes.parking", "Brake and parking", "Parking brake", "BRAKE PARKING POSITION", "position", 0);
    add("brakes.gear_left", "Brake and parking", "Left gear", "GEAR LEFT POSITION", "position", 0);
    add("brakes.gear_right", "Brake and parking", "Right gear", "GEAR RIGHT POSITION", "position", 0);
    add("brakes.gear_center", "Brake and parking", "Center gear", "GEAR CENTER POSITION", "position", 0);
    add("brakes.on_runway", "Brake and parking", "On any runway", "ON ANY RUNWAY", "bool", 1);
    add("brakes.parking_state", "Brake and parking", "Parking state", "PLANE IN PARKING STATE", "bool", 1);

    add("environment.surface_type", "Environment", "Surface type", "SURFACE TYPE", "enum", 2);
    add("environment.surface_condition", "Environment", "Surface condition", "SURFACE CONDITION", "enum", 2);
    add("environment.parking_state", "Environment", "Parking state", "PLANE IN PARKING STATE", "bool", 1);
    add("environment.on_runway", "Environment", "On any runway", "ON ANY RUNWAY", "bool", 1);
    return rows;
}

} // namespace sx::msfs24
