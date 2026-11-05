# V1.0.0 save foundation

Status: Planned
Target: v1.0.0
Type: Development
Tags: v1, save-database, backend, architecture, persistence, game-systems

## Contents

- [I. Major TODO register](#i-major-todo-register)
  - [I00 - Save lifecycle and world binding](#i00-save-lifecycle-and-world-binding)
  - [II00 - Initial player and company state](#ii00-initial-player-and-company-state)
  - [III00 - Simulation time](#iii00-simulation-time)
  - [IV00 - Finance and categorized money movement](#iv00-finance-and-categorized-money-movement)
  - [V00 - Aircraft backend state](#v00-aircraft-backend-state)
  - [VI00 - Goods market state](#vi00-goods-market-state)
  - [VII00 - Inventory and warehouse movement](#vii00-inventory-and-warehouse-movement)
  - [VIII00 - Flight backend and mock operation](#viii00-flight-backend-and-mock-operation)
  - [IX00 - Recovery and compatibility](#ix00-recovery-and-compatibility)
  - [X00 - MSFS 2024 simulator integration](#x00-msfs-2024-simulator-integration)
- [II. Architectural direction](#ii-architectural-direction)
- [III. Backend layers](#iii-backend-layers)
- [IV. V1 save database](#iv-v1-save-database)
  - [IV.1 Save and simulation](#iv1-save-and-simulation)
  - [IV.2 Player and company](#iv2-player-and-company)
  - [IV.3 Finance](#iv3-finance)
  - [IV.4 Aircraft and flight](#iv4-aircraft-and-flight)
  - [IV.5 Inventory and cargo](#iv5-inventory-and-cargo)
  - [IV.6 Goods market](#iv6-goods-market)
- [V. Save creation transaction](#v-save-creation-transaction)
- [VI. Proposed project structure](#vi-proposed-project-structure)
- [VII. CMake direction](#vii-cmake-direction)
- [VIII. Version roadmap](#viii-version-roadmap)
  - [VIII.1 - v0.1.0](#viii1---v010---save-lifecycle-and-initial-state)
  - [VIII.2 - v0.2.0](#viii2---v020---simulation-finance-and-aircraft-backend)
  - [VIII.3 - v0.3.0](#viii3---v030---market-inventory-and-load-period-preparation)
  - [VIII.4 - v0.4.0](#viii4---v040---core-gameplay-backend-hardening)
  - [VIII.5 - v0.5.0](#viii5---v050---msfs-2024-simconnect-integration)
  - [VIII.6 - v1.0.0](#viii6---v100---stable-integrated-backend-foundation)
- [IX. Non-goals for this development slice](#ix-non-goals-for-this-development-slice)

## I. Major TODO register

The following major outcomes define the v1.0.0 target. The Roman identifiers
are intentionally coarse and are not small implementation tickets.

### I00 - Save lifecycle and world binding

v0.1.0 must create, open, migrate, validate, and safely close a complete save
file bound to one immutable world database and content version.

### II00 - Initial player and company state

v0.1.0 must persist the player, company, starting airport, and initial cash,
and make a copied save reopen as an independent playthrough.

### III00 - Simulation time

v0.2.0 must advance the authoritative simulation day and persist the relevant
real-world UTC timestamps.

### IV00 - Finance and categorized money movement

v0.2.0 must record company money through financial operations and categorized
ledger data without turning the game into accounting software.

### V00 - Aircraft backend state

v0.2.0 must support multiple owned aircraft with location, hours, and
operational state. Debug or mock inputs are sufficient before simulator
integration.

### VI00 - Goods market state

v0.3.0 must maintain lazy airport-and-commodity market state with hourly
candles and configured history retention.

### VII00 - Inventory and warehouse movement

v0.3.0 must move goods between aircraft and airport storage using
location-aware inventory and establish the warehouse direction.

### VIII00 - Flight backend and mock operation

v0.4.0 must track the basic flight lifecycle through controlled mock events and
connect relevant cargo, aircraft-hour, finance, and operation records.

### IX00 - Recovery and compatibility

v0.4.0 must harden migrations, interrupted transactions, duplicate commands,
missing world references, and save-copy compatibility.

### X00 - MSFS 2024 simulator integration

v0.5.0 must provide the normalized flight boundary and connect the MSFS 2024
SimConnect adapter without allowing simulator types into the game domain.

The v1.0.0 target is complete when these major outcomes work together as one
recoverable save backend. This is the backend foundation for save creation and
gameplay. It deliberately does not define UI screens, EFB layout, detailed
aircraft damage, facilities, recipes, loans, or a complete mission system.

## II. Architectural direction

The game uses two SQLite databases with different ownership:

~~~text
world.db                         save file
---------                         ---------
static game content               one complete playthrough
airport definitions               player and company state
airport profiles                  aircraft and flights
commodities and market templates  inventory and cargo movement
facility and recipe definitions   market state and history
world metadata                    finance and transactions
~~~

world.db is opened read-only. A save stores stable references to world
content, but does not copy all airports, commodities, or profiles into the
save. The save records world_id and world_content_version so compatibility
can be checked when it is opened.

There are no cross-database SQLite foreign keys. Repositories and services
validate referenced world IDs through the read-only world connection before
writing save state.

## III. Backend layers

### III.1 Common database layer

common/database/ owns generic SQLite mechanics only:

- connection lifecycle and read-only/read-write opening;
- SQLite pragmas, transactions, and error propagation;
- migration-runner primitives;
- optional backup or integrity-check helpers later.

It must not know about companies, markets, flights, or game tables.

### III.2 Game persistence layer

apps/game/src/backend/database/ owns game-specific database boundaries:

- world/ opens the installed world database and provides world repositories;
- save/ opens a save file and runs save migrations;
- migrations/ contains ordered save schema migrations;
- repositories/ maps SQL rows to domain data and writes durable records.

Repositories are persistence adapters. They should not decide game rules or
calculate market prices.

### III.3 Game domain and systems

apps/game/src/backend/domain/ contains SQL-free models and value types.

apps/game/src/backend/systems/ contains rules grouped by responsibility:

~~~text
simulation/   authoritative day advancement and hourly market periods
finance/      financial operations and ledger balancing
market/       quotes, execution, stock, pressure, and candles
inventory/    containers, cargo transfer, quantity, and average cost
flight/       flight lifecycle and accepted simulator events
aircraft/     ownership, location, hours, and operational status
~~~

Systems use repositories through services. They do not expose QSqlQuery to
the UI or make widgets responsible for persistence.

### III.4 Application services

apps/game/src/backend/services/ coordinates multi-system use cases:

- SaveCreationService creates the initial save atomically;
- SimulationService advances a controlled game day;
- MarketInteractionService performs a buy or sell operation;
- CargoService moves goods between valid containers;
- FlightService starts and completes game flights;
- SimulatorFlightService accepts normalized adapter events.

These services are the transaction boundaries for player actions. A service
may call several repositories and systems, but the resulting save mutation is
committed as one database transaction.

## IV. V1 save database

The following is the starting logical schema. It is a development contract,
not yet the final SQL migration. A later SQL00 memo should turn it into
ordered migrations, indexes, constraints, and exact SQLite types.

### IV.1 Save and simulation

save_metadata has one row:

~~~text
id                         fixed at 1
schema_version             save migration version
save_name
world_id
world_content_version
game_version
created_at_utc
last_played_at_utc
current_simulation_day     pointer to the current game day
world_seed
~~~

simulation_day records the authoritative game clock:

~~~text
day_number                 primary key, starting at 1
created_at_utc
started_at_utc
last_simulated_at_utc
completed_at_utc
status                     active, processing, completed, failed
trigger                    save_creation, session_start, manual, system
~~~

All game logic uses day_number. UTC timestamps are audit and presentation
data. A UI can display Day 4 23:30 by combining the simulation day with the
relevant persisted UTC event timestamp converted to the user's local timezone.

### IV.2 Player and company

player_profile stores the player identity independently from the company so
the profile can later be reused when company ownership or company creation is
expanded. The v0.1.0 creation flow persists the display name, callsign, and
experience label.

~~~text
id
display_name
callsign
experience
created_at_utc
~~~

company stores the v1 operating company:

~~~text
id
owner_player_id
name
short_name
focus
headquarters_airport_id
created_on_day
status
~~~

V1 may create one company, but the key is not hard-coded to the player. This
leaves room for multiple companies or company membership later.

company_account stores the one player-facing operating cash balance:

~~~text
company_id                 primary key in v1
currency_code
balance_minor
updated_on_day
~~~

Money is stored as integer minor units, never floating-point REAL values.
Loans, credit facilities, and multiple user-facing accounts are outside this
foundation slice.

### IV.3 Finance

financial_operation is the parent event visible to the player:

~~~text
id
company_id
simulation_day
simulation_hour            optional sub-day context
operation_type
occurred_at_utc
source_type
source_id
description
idempotency_key
status
reverses_operation_id
~~~

source_type/source_id links an operation to its domain event. For market
activity, the source is a market execution, which gives the UI the airport,
commodity, side, quantity, unit price, and total value for “bought at” and
“sold at” displays.

ledger_transaction groups categorized financial effects under one operation.
ledger_entry stores signed minor-unit entries against hard-coded internal
account codes such as operating cash, market purchases, market sales, flight
costs, and system balancing buckets.

The player sees operations and categories; the internal balancing entries keep
the model consistent without turning the game into accounting software.

### IV.4 Aircraft and flight

aircraft supports multiple owned aircraft from the beginning:

~~~text
id
company_id
world_aircraft_type_id
registration
location_airport_id
status
acquired_on_day
total_flight_hours
~~~

No damage, maintenance, failure, or engine-cycle fields are required for this
slice. Those belong to the later aircraft wear feature.

flight is the durable game flight record:

~~~text
id
company_id
aircraft_id
departure_airport_id
destination_airport_id
status                     planned, in_progress, completed, cancelled, crashed
started_on_day
completed_on_day
started_at_utc
completed_at_utc
flight_hours
restart_of_flight_id
completion_operation_id
source_interface
external_session_id
~~~

flight_event may record normalized external events and idempotency data:

~~~text
id
flight_id
event_type
external_event_id
occurred_at_utc
simulation_day
airport_id
payload_json
~~~

The event table is for integration traceability, not a second flight state
machine. FlightService remains authoritative for accepting events and changing
durable flight status.

### IV.5 Inventory and cargo

Use one conceptual inventory model while keeping warehouse and aircraft cargo
as distinct containers.

inventory_container:

~~~text
id
company_id
container_type             warehouse or aircraft
airport_id
aircraft_id                nullable for warehouses
created_on_day
~~~

inventory_item:

~~~text
container_id
commodity_id
quantity
average_cost_minor
updated_on_day
~~~

cargo_transfer records movement between containers:

~~~text
id
company_id
from_container_id
to_container_id
commodity_id
quantity
simulation_day
occurred_at_utc
financial_operation_id     nullable
~~~

The service layer enforces company ownership, compatible locations, and that
aircraft cargo is not manipulated while a flight is active.

### IV.6 Goods market

Market state is lazy and location-aware. The save does not contain a row for
every possible market until it is needed.

market_state is keyed by (airport_id, commodity_id) and stores current price,
stock, target stock, supply and consumption rates, liquidity, last simulated
day/hour, and a stable market seed.

market_candle stores one candle per simulation hour. The build-time defaults
are one hourly candle and seven days of retained history, or 168 candles per
market. These are build configuration, not user settings.

market_order records the player request. market_execution records what actually
executed. An execution carries the airport, commodity, side, quantity, unit
price, total, simulation day/hour, and parent financial operation reference.

Buy and sell operations update market state, inventory, execution history,
candle volume, and finance atomically. Background market simulation updates
market state and candles but creates no player financial operation.

## V. Save creation transaction

SaveCreationService should create a valid save in one transaction:

~~~text
open or create save file
→ run migrations
→ validate world identity and selected starting airport
→ insert save_metadata
→ insert simulation_day 1
→ insert player_profile
→ insert company
→ insert company_account with initial balance
→ insert initial aircraft or starter ownership, if v1 rules require it
→ create initial inventory containers
→ commit
~~~

If any step fails, the save must not look partially created on the next open.
The service should be retry-safe through an idempotency guard rather than
relying on the UI to prevent duplicate clicks.

## VI. Proposed project structure

The current application can grow into this structure incrementally:

~~~text
common/
├── database/
│   ├── sqlite_database.*
│   └── migration_runner.*
├── domain/                 only truly cross-application types
├── logging/
└── ui/                     reusable UI components

apps/game/
├── CMakeLists.txt
├── data/                    deployed world content
├── theme/
└── src/
    ├── app/                 application composition and startup
    ├── backend/
    │   ├── database/
    │   │   ├── world/
    │   │   ├── save/
    │   │   └── migrations/
    │   ├── domain/
    │   │   ├── player/
    │   │   ├── company/
    │   │   ├── aircraft/
    │   │   ├── flight/
    │   │   ├── inventory/
    │   │   ├── market/
    │   │   └── finance/
    │   ├── repositories/
    │   ├── services/
    │   └── systems/
    │       ├── simulation/
    │       ├── finance/
    │       ├── market/
    │       ├── inventory/
    │       ├── flight/
    │       └── aircraft/
    ├── simulator/
    │   ├── flight_interface.*
    │   └── simconnect_msfs2024_adapter.*
    └── ui/                  future presentation layer
        ├── app/
        ├── components/
        └── screens/
~~~

For the first implementation, the backend can be one sx_game_backend CMake
static library linked by the game executable. The directories provide module
boundaries without prematurely splitting every system into a separate library.
If another application later needs a module, it can be promoted into common
or its own library based on actual reuse.

## VII. CMake direction

The root CMakeLists.txt remains the workspace orchestrator. It should keep
owning Qt discovery, shared compiler settings, build options, and
add_subdirectory calls.

common/CMakeLists.txt builds reusable infrastructure. It should not contain
game save schema or game rules.

apps/game/CMakeLists.txt should eventually define sx_game_backend as a static
library and sx_game as the executable with app composition and UI. Both link
to sx_common; the backend links to Qt Core/Sql and the UI target additionally
links to Qt Gui/Widgets.

## VIII. Version roadmap

This memo is named DEV100 because it describes the desired v1.0.0 backend
state. The intermediate releases are implementation checkpoints, not separate
product directions:

- DEV010 / v0.1.0 — save lifecycle and initial save state;
- DEV020 / v0.2.0 — simulation time, finance, and aircraft backend state;
- DEV030 / v0.3.0 — market, inventory, warehouse direction, and load-period
  preparation;
- DEV040 / v0.4.0 — remaining core gameplay backend, flight tracking with
  mocked inputs, recovery, and compatibility hardening;
- DEV050 / v0.5.0 — MSFS 2024 SimConnect integration behind the normalized
  flight interface;
- DEV100 / v1.0.0 — stable integrated backend foundation.

The release numbers describe capability state. They do not require the
repository to contain a separate development memo for every checkpoint.

### VIII.1 - v0.1.0 - save lifecycle and initial state

Detailed proposal: DEV010_SAVE_FOUNDATION.md.

This release must:

- create, open, migrate, validate, and safely close one complete save file;
- bind a save to one immutable world database and world content version;
- create and persist the player, company, starting airport, and initial cash;
- make a copied save file reopen as an independent playthrough;
- reject incompatible world content or invalid required references clearly.

The save schema and migration runner are the main deliverables. No market
simulation, finance history, aircraft simulation, or SimConnect connection is
required yet.

### VIII.2 - v0.2.0 - simulation, finance, and aircraft backend

This release must:

- advance the authoritative simulation day;
- persist the real-world UTC timestamps for day creation, processing, and
  completion;
- record company money through financial operations and categorized ledger
  data;
- support multiple owned aircraft with location, hours, and operational state;
- provide service and repository logic for aircraft state changes;
- expose debug or mock inputs so aircraft and flight-adjacent state can be
  exercised before simulator integration.

The aircraft and finance systems must be real backend logic. SimConnect is not
part of this release; the debug board or mock adapter is the controlled input
for development and testing.

### VIII.3 - v0.3.0 - market, inventory, and load-period preparation

This release must:

- maintain lazy airport-and-commodity market state;
- generate one candle per simulation hour and retain the configured seven-day
  history;
- move goods between aircraft and airport storage with location-aware
  inventory;
- establish the warehouse model or a clear warehouse-ready container model;
- support a bounded market initialization/load period when a new save or
  session needs to prepare market data;
- expose load phases and progress so a loading screen can present the process
  cleanly.

Lazy simulation remains the normal long-term behavior. A load period may
pre-generate a bounded set of market rows or hourly history at the beginning of
a game, but it must not require loading every possible market into memory.

### VIII.4 - v0.4.0 - core gameplay backend hardening

This release is for the remaining backend foundation before live simulator
integration:

- track the basic flight lifecycle through start, progress, completion,
  cancellation, crash, and restart using controlled mock events;
- connect flight completion to cargo, aircraft hours, finance, and operation
  records where applicable;
- finish atomic transaction boundaries and idempotent player operations;
- handle save recovery, migration failures, duplicate commands, and missing
  world references;
- provide a useful debug board for exercising simulation, aircraft, flight,
  market, and finance state;
- validate save-copy behavior and compatibility across supported schema
  versions.

### VIII.5 - v0.5.0 - MSFS 2024 SimConnect integration

This release introduces the mandatory external simulator boundary:

- implement the normalized flight interface;
- connect the MSFS 2024 SimConnect adapter;
- translate simulator telemetry and lifecycle events into game-facing events;
- validate takeoff, landing, progress, interruption, and completion;
- prevent duplicated or incomplete simulator events from corrupting the save;
- keep SimConnect types and calls outside the game domain and systems.

Other simulator or game adapters remain later extensions of the same boundary.

### VIII.6 - v1.0.0 - stable integrated backend foundation

The v1.0.0 state is reached when the previous releases work together as one
recoverable save backend: a player can create and reopen a save, advance the
simulation, operate a company, own aircraft, move goods, interact with
markets, track flights, and use the first simulator interface without
duplicating game rules across clients.

## IX. Non-goals for this development slice

- UI and save-creation screens;
- facilities and recipes;
- bank and loan contracts;
- aircraft wear, maintenance, or failures;
- advanced contracts and passenger jobs;
- multiplayer;
- world database authoring or importer redesign;
- a generic plugin system;
- user-configurable simulation or candle rates.

The goal is a boring, inspectable, recoverable save backend that later UI and
gameplay modules can safely use.
