# MSFS 2024 SimConnect integration

Status: Planned
Priority: Mandatory
Importance: Highest
Refinement: Highest
Type: Feature
Tags: simconnect, msfs2024, flight-interface, integration, multi-game

## Purpose

Connect the game to Microsoft Flight Simulator 2024 through SimConnect so
actual flight activity can drive the game's flight system.

This is a mandatory foundation feature. The first implementation targets MSFS
2024, while the game-facing interface should allow other simulators or games to
be integrated later through separate adapters.

## Initial target

The first connector is:

~~~text
MSFS 2024
    ↓
SimConnect adapter
    ↓
game flight interface
    ↓
FlightTracker / FlightService
    ↓
save state, cargo, market, finance
~~~

The game domain should not depend directly on SimConnect types or calls. The
adapter translates simulator data into game-facing events and state.

## Expected integration responsibilities

The initial integration will eventually need to:

- connect and disconnect from MSFS 2024;
- detect the active aircraft and simulator session;
- read aircraft position, airport context, movement, and flight state;
- observe takeoff, landing, and flight progress;
- provide enough information for flight completion;
- handle simulator disconnects and unavailable data explicitly;
- avoid writing incomplete or duplicated flight results.

The exact SimConnect variables, event subscriptions, polling rate, and
reconnection policy remain intentionally unexplored at this stage.

## Multi-game boundary

The game should depend on an interface rather than on SimConnect directly.

~~~text
FlightInterface
├── SimConnectMsfs2024Adapter
├── future simulator adapter
└── future game-specific adapter
~~~

Every adapter should translate into a common representation for:

- connection state;
- aircraft identity;
- position and airport context;
- flight lifecycle;
- simulator time or telemetry;
- completion and interruption events.

Game systems consume the normalized representation. They should not need to know
which simulator supplied it.

## Relationship to the flight system

SimConnect is an external source of flight facts. It does not own the game's
flight rules.

~~~text
SimConnect
  → telemetry and simulator events

FlightTracker
  → validates and tracks the game flight

Game services
  → apply cargo, market, finance, and progression consequences

Save database
  → records the durable result
~~~

The connector must not directly modify company cash, inventory, market state,
or aircraft ownership. Those changes occur through normal game services after
the flight system accepts the relevant event.

## Boundaries

This feature does not initially define:

- a complete SimConnect variable list;
- automatic mid-flight resume;
- crash or aircraft damage behavior;
- multiplayer synchronization;
- support for every simulator;
- a full plugin or mod interface;
- detailed simulator-specific aircraft mapping.

Those can be refined after the basic MSFS 2024 connection and normalized
flight-event path are proven.

## Later expansion

- other Microsoft Flight Simulator versions;
- X-Plane or other simulator adapters;
- richer telemetry and navigation data;
- robust reconnection and resume;
- simulator-specific capability negotiation;
- multiple concurrent simulator sessions;
- adapter testing with recorded telemetry;
- optional external game integrations.

## Design risks

The connector must be treated as an unreliable external boundary. Data may be
missing, delayed, disconnected, or inconsistent with the save state. The game
must be able to reject, pause, or explicitly resolve incomplete flight data
without corrupting the save.

## Open questions

- Which minimum telemetry fields are required to complete a flight?
- How should simulator aircraft map to world aircraft types?
- What is the authoritative signal for takeoff, landing, and completion?
- How should an interrupted connection be presented to the player?
- Which future adapters are worth supporting after SimConnect?

## Weight

~~~text
Gameplay impact:   Very High
Player visibility: Very High
Effort:            High
Risk:              High
Priority:          Mandatory
Importance:        Highest
Refinement:        Highest
~~~
