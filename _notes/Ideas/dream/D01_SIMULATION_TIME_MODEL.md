# Simulation time model

Status: Provisional
Priority: Core
Type: Design decision
Tags: simulation, save-db, time, daily-tick, markets

## Decision

The game uses save-owned simulated days as its authoritative time source.

Game logic must use simulation day numbers. System time is only metadata for
diagnostics, auditing, save listing, and showing the real-world time at which
an event occurred.

A save starts on day 1. A new game session may advance the simulation by one
controlled day. Time spent away from the game does not automatically create
many offline days.

## simulation_day

Each save has one row for each created game day.

~~~text
simulation_day
- day_number              -- primary key
- created_at_utc
- started_at_utc
- completed_at_utc
- trigger
- status                  -- active, processing, completed, failed
~~~

The current active day is also referenced by save metadata for fast loading.
The table remains the historical record of how the save's days were created and
executed.

The first save creates day 1. Once that day's processing commits, the next day
is created. Daily progression and the corresponding row updates must happen in
one save-database transaction.

## Domain record rule

History-bearing and event-like records should carry simulation_day as a
foreign key to simulation_day.day_number.

Examples include:

- financial operations;
- flights;
- market orders and executions;
- market candles;
- trades, contracts, and world events.

Systems may use a sub-day simulation hour where their mechanics need it. The
hour is derived from the simulation day and is not a second global clock. The
goods market uses this for hourly candles; global save progression remains
day-based.

Current projections do not need to duplicate a complete event timestamp. They
store their latest simulated day where lazy catch-up is required, such as
market_state.last_simulated_day.

## System timestamps

Use UTC system timestamps only for:

- when a save or day row was created;
- when a daily step started or completed;
- when a domain event, order, execution, or financial operation occurred;
- audit and diagnostic logs;
- ordering events created during the same simulation day when needed.

System time must not determine prices, supply, demand, flight outcomes, or other
gameplay results.

The UI may combine the two dimensions into a display such as:

~~~text
Day 4 23:30
~~~

Here, Day 4 comes from simulation_day and 23:30 comes from the event's UTC
timestamp converted to the player's local timezone. The stored UTC value
remains authoritative for audit; the local display is presentation only.

## Session progression

The session coordinator must ensure that a new session cannot execute the same
simulation day twice. The daily step, its status, all affected domain changes,
and the creation of the next active day commit atomically.

If processing fails, the transaction rolls back and the day remains retryable.

## Expansion

This model can later support explicit player-confirmed day advancement, several
simulation steps per session, or controlled offline progression without
changing the meaning of historical simulation days.
