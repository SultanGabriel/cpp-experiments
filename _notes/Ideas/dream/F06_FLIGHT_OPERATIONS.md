# Flight operations

Status: Provisional
Priority: Core
Type: Feature
Tags: flight, aircraft, simulation, gameplay, tracker

## Purpose

Make flying the central game interaction while keeping the first flight model
small, understandable, and expandable.

The player should be able to start a flight, take off, fly freely, and finish
or restart the attempt. The system should record enough state to support the
save game and later financial, cargo, and progression mechanics without
pretending to model the entire simulator yet.

## Minimal flight model

```text
flight

id
company_id
aircraft_id

departure_airport_id
planned_arrival_airport_id   -- nullable for free flight
actual_arrival_airport_id    -- set when completed

status                       -- planned, in_progress, completed, cancelled, crashed
started_at
completed_at

flight_hours                  -- tracked in v0
restart_of_flight_id         -- nullable; links a new attempt to its predecessor
completion_operation_id      -- nullable until financial effects are posted
```

The active flight record is the source of truth when a save is loaded. The
tracker does not need a second database representation of the same flight.

## v0 restrictions

- The aircraft must belong to the company and be available.
- The flight must start at the aircraft's current airport.
- One aircraft may have only one active flight, while a company may own and
  operate multiple aircraft.
- A cargo flight requires a valid planned arrival airport.
- A free flight may omit a planned arrival, but completion still requires an
  actual valid landing airport.
- Completing a flight updates the aircraft location and flight hours.
- Cargo and financial effects are applied through their own domain services.

These restrictions create a meaningful flight loop without requiring route
planning, flight legality, aircraft damage, or a full dispatch system.

## Free flight, crash, and restart

Free flight is a first-class mode. The player can take off without committing
to a cargo route and later complete the flight at a valid airport.

If the player restarts or the attempt crashes, the original flight remains in
history and a new flight may reference it through `restart_of_flight_id`.
The v0 crash outcome is a flight result only; it does not yet apply aircraft
damage, maintenance, financial punishment, or failure simulation. Those belong
to the deferred aircraft reliability feature in `F03`.

The exact recovery position after a crash or restart remains an open gameplay
decision. The initial implementation may use a safe, explicit reset rather
than pretending to recover a reliable real-world aircraft position.

## Tracker and save loading

`FlightService` or `FlightTracker` owns the state transitions:

```text
start → in_progress → completed
                    ↘ cancelled
                    ↘ crashed → restart
```

The active flight is persisted before the game begins the flight. On loading a
save, the tracker finds active flights and attempts to restore them.

Automatic mid-flight resume and repositioning are intentionally experimental.
If reliable simulator position data is unavailable, the safe fallback is to
show the interrupted flight and let the player restart or resolve it
explicitly.

## Later expansion

This feature is expected to grow into support for:

- simulator-backed position and progress tracking
- dependable mid-flight resume
- route and leg planning
- engine-start cycle tracking through `F03`
- richer cargo manifests
- flight completion costs and revenue
- multiplayer or background flights
- crash consequences and aircraft damage through `F03`

The v0 model should remain compatible with these extensions without requiring
them to be implemented now.

## Boundaries

This feature owns flight lifecycle and tracking. It does not own aircraft
maintenance, wear, failure simulation, market pricing, cargo rules, or ledger
posting. Those systems react to flight events through their own services.

## Open questions

- How should a crashed flight be recovered before the damage system exists?
- Which simulator data is reliable enough for automatic resume?
- Should a free flight require an explicitly selected landing airport in the
  first UI, or may the player choose one at completion?

## Weight

```text
Gameplay impact:   Very High
Player visibility: Very High
Effort:            High
Risk:              High
Priority:          Core
```
