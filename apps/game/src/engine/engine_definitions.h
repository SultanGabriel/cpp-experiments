//
// Created by sulta on 17/10/2026.
//

#ifndef SX_WORLD_SPHERE_WORKSPACE_ENGINE_DEFINITIONS_H
#define SX_WORLD_SPHERE_WORKSPACE_ENGINE_DEFINITIONS_H
#include <cstdint>
//
// using SimulationDay = std::uint32_t;
// using SimulationHour = std::uint8_t;
//
// struct SimulationTime
// {
//     SimulationDay day;
//     SimulationHour hour;
// };

// ============================================================================
// Simulation definitions
// ============================================================================
//
// NOTE:
// These probably belong in engine_definitions.h later.
//
// Keeping them here temporarily can help you understand what the engine owns.
// Move them once the design settles.
//
// The GameEngine owns simulation time.
// A module may READ the current time, but modules must not independently
// advance the global simulation clock.
//


// ---------------------------------------------------------------------------
// SimulationDay
// ---------------------------------------------------------------------------
//
// A strong type around the simulation day number.
//
// Why not just use `int`?
//
// Because:
//
//     simulateHour(day);
//
// would otherwise compile if day and hour were both plain integers.
//
// A wrapper type lets the compiler help catch that kind of mistake.
//
// Convention:
//
//     Day 1 = first playable simulation day
//     Day 2 = second simulation day
//     ...
//
struct SimulationDay
{
    std::uint32_t value = 1;

    // C++20 comparison generation.
    //
    // This automatically gives you ==, !=, <, <=, >, >= where appropriate.
    //
    // You do NOT need to understand/use this immediately if it distracts you.
    auto operator<=>(const SimulationDay&) const = default;
};


// ---------------------------------------------------------------------------
// SimulationHour
// ---------------------------------------------------------------------------
//
// Hour within one simulation day.
//
// Convention:
//
//     0  = 00:00 - 00:59
//     ...
//     23 = 23:00 - 23:59
//
// Valid range is therefore 0..23.
//
// GameEngine should ultimately guarantee this invariant rather than allowing
// arbitrary callers to put hour 97 into the simulation.
//
struct SimulationHour
{
    std::uint8_t value = 0;

    auto operator<=>(const SimulationHour&) const = default;
};


// ---------------------------------------------------------------------------
// SimulationTime
// ---------------------------------------------------------------------------
//
// Convenience structure representing the current position in simulated time.
//
// GameEngine can internally own one of these instead of keeping separate
// currentDay_ and currentHour_ members.
//
// BOTH approaches are valid.
//
// Option A:
//
//     SimulationDay currentDay_;
//     SimulationHour currentHour_;
//
// Option B:
//
//     SimulationTime simulationTime_;
//
// I would eventually prefer B because day + hour conceptually form one state.
//
struct SimulationTime
{
    SimulationDay day{};
    SimulationHour hour{};
};


// ---------------------------------------------------------------------------
// Simulation constants
// ---------------------------------------------------------------------------
//
// Keep obvious rules named instead of sprinkling literal `24` throughout the
// engine.
//
// constexpr means this is known at compile time.
//
inline constexpr std::uint8_t SX_SIMULATION_HOURS_PER_DAY = 24;


// ---------------------------------------------------------------------------
// Simulation phases - MAYBE LATER
// ---------------------------------------------------------------------------
//
// Do NOT implement this just because it looks architectural.
//
// You will probably need ordered phases once modules such as:
//
//     world events
//     facilities / production
//     goods markets
//     banking
//     maintenance
//
// all participate in one simulation hour.
//
// At that point explicit phases prevent simulation results from accidentally
// depending on module registration order.
//
// Example FUTURE direction:
//
// enum class sxSimulationPhase
// {
//     Begin,
//     World,
//     Production,
//     Market,
//     Finance,
//     Operations,
//     End
// };
//
// For Finance alone, you do not need this yet.


// ============================================================================
// GameEngine state
// ============================================================================
//
// This describes the lifecycle STATE OF THE ENGINE ITSELF.
//
// It is NOT simulation time.
//
// Example transitions:
//
//     Empty
//       |
//       v
//     Initializing
//       |
//       +------ failure ------> Failed
//       |
//       v
//     Ready
//       |
//       v
//     Simulating
//       |
//       v
//     Ready
//
// and finally:
//
//     Ready -> ShuttingDown -> Empty
//
// Try to ensure transitions happen deliberately.
// Do not let random functions assign arbitrary states.
//
enum class sxEngineStateEnum
{
    Empty,
    Initializing,
    Ready,
    Simulating,
    ShuttingDown,
    Failed
};


struct SimulationContext
{
    SimulationTime simulationTime{};

    std::uint64_t worldSeed{};
};
#endif //SX_WORLD_SPHERE_WORKSPACE_ENGINE_DEFINITIONS_H
