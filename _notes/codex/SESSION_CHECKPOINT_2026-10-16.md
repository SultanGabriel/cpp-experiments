# Session checkpoint

Date: 2026-10-16
Workspace: /mnt/s/Projects/sx-world-sphere

This is a handoff memory dump for the end of the session. No application code,
CMake configuration, or build was changed in this session. The work was focused
on project planning, memo organization, and the v0.1.0 development definition.

## Current repository direction

The repository is now treated as a small monorepo:

~~~text
apps/
├── debug-utils/       existing world/debug utility application
└── game/              new SX Unnamed Game Thingy application

common/                reusable database, logging, theme, UI, and domain code
_notes/                project notes, ideas, definitions, and development plans
scripts/               project scripts and tooling
~~~

The root directory name remains unchanged:
 /mnt/s/Projects/sx-world-sphere/.

The current CMake concept is:

~~~text
root CMakeLists.txt
├── common
├── apps/debug-utils
└── apps/game
~~~

The long-term game direction is to separate game backend logic from UI and
eventually build an sx_game_backend library linked by the game executable.
That backend should own game persistence, domain models, systems, and
application services. UI should consume services and models rather than SQL.

## Notes organization

The canonical memo definitions are now at:

~~~text
_notes/0. Definitions/
├── 00_DOCUMENT_TYPES.md
├── 01_DOMAIN_BOUNDARIES.md
└── 02_PRIORITY_AND_WEIGHT.md
~~~

These root definitions describe memo types and workflow. They are not the
canonical development SQL location.

Development work is organized as:

~~~text
_notes/Development/
├── 0. Definitions/
│   ├── 01_SCHEMA_VERSION.md
│   └── SQL001_SAVE_FOUNDATION.sql
├── DEV010_SAVE_FOUNDATION.md
└── DEV100_SAVE_FOUNDATION.md
~~~

Development SQL and schema-version definitions belong in the Development
definitions folder. The root 0. Definitions folder is for memo/document
definitions.

Development filename rules:

- use DEV010_SAVE_FOUNDATION.md, not DEV010_V0_1_0_SAVE_FOUNDATION.md;
- DEV010 means target v0.1.0;
- DEV100 means target v1.0.0;
- development documents use Roman-numbered chapters;
- major TODO outcomes use I00, II00, III00, and so on;
- canonical development SQL uses names such as SQL001_SAVE_FOUNDATION.sql;
- SQL filenames do not repeat the release version.

SX-tagged content is user-authored. It may be read and referenced, but must
never be changed, reformatted, moved, renamed, or deleted. This includes
explicit SX tags such as #sxfs and SX: sections.

## Development documents

### DEV100

DEV100_SAVE_FOUNDATION.md is the overall v1.0.0 backend roadmap.

Its staged target is:

~~~text
v0.1.0  save lifecycle and initial state
v0.2.0  simulation time, finance, and aircraft backend state
v0.3.0  markets, inventory, warehouse direction, and load preparation
v0.4.0  core flight backend, mocks, recovery, and compatibility
v0.5.0  MSFS 2024 SimConnect integration
v1.0.0  stable integrated backend foundation
~~~

The major TODO register uses:

~~~text
I00    save lifecycle and world binding
II00   initial player and company state
III00  simulation time
IV00   finance and categorized money movement
V00    aircraft backend state
VI00   goods market state
VII00  inventory and warehouse movement
VIII00 flight backend and mock operation
IX00   recovery and compatibility
X00    MSFS 2024 simulator integration
~~~

DEV100 contains the proposed backend layers, logical save schema, save
creation transaction, project structure, CMake direction, version roadmap, and
non-goals.

### DEV010

DEV010_SAVE_FOUNDATION.md is the detailed v0.1.0 development proposal.

Its scope is:

- create, open, migrate, validate, and safely close one save;
- bind the save to one immutable world database and content version;
- persist player profile;
- persist the mandatory company;
- persist the selected starting airport reference;
- persist initial operating cash;
- create the initial simulation-day record;
- provide a small save browser and save-creation flow;
- provide review, progress, result, and failure states;
- make save creation atomic and retry-safe;
- avoid loading the complete airport table into memory;
- keep UI free of SQL and database transaction logic.

The v0.1 UI is deliberately brief:

~~~text
Save browser
Player profile
Company creation
Starting airport selector
Review
Creation progress/result
~~~

The v0.1 UI is only a client of SaveCreationService. It does not write rows
directly.

## Canonical v0.1.0 SQL definition

The normative save schema is:

_notes/Development/0. Definitions/SQL001_SAVE_FOUNDATION.sql

The registry is:

_notes/Development/0. Definitions/01_SCHEMA_VERSION.md

The defined save schema version is:

~~~text
save.db
schema version: 1
PRAGMA user_version: 1
canonical SQL: SQL001_SAVE_FOUNDATION.sql
migration: save_0001_initial_foundation
target: DEV010 / v0.1.0
~~~

The initial schema contains:

- simulation_day;
- save_metadata;
- player_profile;
- company;
- company_account.

The save schema uses:

- integer UTC epoch timestamps;
- integer minor currency units;
- stable world references without cross-database SQLite foreign keys;
- constraints for required identities and statuses;
- one player-facing operating account in v0.1.0;
- one initial active simulation day, without day advancement yet.

World database schema/content versions remain owned by world.db and
world_metadata. Save creation records and validates world_id,
world_metadata.schema_version, content_version, and source_version.

## Backend architecture decision

The intended layering is:

~~~text
UI
↓
application services
↓
game systems and domain models
↓
repositories
↓
save/world database boundaries
↓
common SQLite infrastructure
~~~

Common database code should only own SQLite mechanics:

- connection lifecycle;
- read-only/read-write opening;
- pragmas;
- transactions;
- errors;
- migration primitives.

Game persistence owns world/save repositories. Systems own game rules.
Services coordinate multi-system transactions.

Planned game backend areas:

~~~text
simulation/
finance/
market/
inventory/
flight/
aircraft/
~~~

Planned application services include:

~~~text
SaveCreationService
SimulationService
MarketInteractionService
CargoService
FlightService
SimulatorFlightService
~~~

The first implementation can use one sx_game_backend static library rather than
splitting every system into separate CMake libraries.

## Major domain decisions

### World and save

world.db is static game content:

- airports and infrastructure;
- commodities;
- airport profiles;
- market templates;
- aircraft types and specifications;
- facilities, recipes, and future definitions.

A save file represents one complete playthrough:

- player and company;
- cash and financial history;
- aircraft;
- flights;
- inventory and cargo;
- market state and history;
- events and settings later.

The save references stable world IDs and does not copy the entire world
database.

### Simulation time

The authoritative game clock is simulation_day.

Systems use game day numbers rather than wall-clock time for gameplay logic.
UTC timestamps are persisted for audit and display.

The intended UI can show values such as:

~~~text
Day 4 23:30
~~~

The day number is simulated time. The 23:30 portion comes from the persisted
real-world UTC event timestamp converted for display.

The initial save creates day 1. Day advancement belongs to v0.2.0 and should
record created, started, last-simulated, completed, status, and trigger data.

### Finance

The v0 company has one player-facing operating cash account.

Finance uses:

~~~text
financial_operation
    └── ledger_transaction
            └── ledger_entry
~~~

The parent operation is what the player sees. Child transactions provide
categorization. Internal ledger entries preserve consistency without building a
full accounting product.

Money is stored in integer minor units.

Market operations should reference the market execution that caused them, so
the UI can show:

~~~text
Bought at EDKA
Sold at EDDK
~~~

Financial operations carry simulation day and actual UTC event time.

### Aircraft and flights

Multiple owned aircraft are supported in the backend model from v0.2.0.

Initial aircraft state includes:

- company;
- world aircraft type;
- registration;
- location airport;
- operational status;
- acquisition day;
- total flight hours.

Damage, maintenance, failures, wear, downtime, and engine cycles are deferred
to the later aircraft-wear feature.

Flight state is separate from simulator integration. The game should support
mocked flight events and a debug board before SimConnect is implemented.

### Goods market

The goods market is a main game mechanic, not merely a trade screen.

Markets are physical airport/commodity markets presented with stock-market-like
charts:

- current price;
- stock;
- target stock;
- supply and consumption;
- liquidity;
- volume;
- net buy/sell pressure;
- hourly candles.

The market uses one candle per simulation hour and retains a build-configured
maximum of seven days, or 168 hourly candles.

The save should lazily create market state when needed. A bounded initial load
period may pre-generate selected market data and expose progress to a future
loading screen. It must not require loading all markets into memory.

### Inventory and warehouses

Aircraft cargo and airport storage are different containers but should use one
conceptual inventory model.

The intended model uses:

~~~text
inventory_container
inventory_item
cargo_transfer
~~~

Warehouse support is part of the v0.3 direction and may begin with airport
storage containers before a more visible warehouse system is built.

### Simulator integration and EFB

SimConnect is a mandatory later feature.

F12 records the MSFS 2024 SimConnect integration and the simulator-independent
flight interface. The game domain must not depend on SimConnect types.

The planned boundary is:

~~~text
MSFS 2024
↓
SimConnect adapter
↓
normalized flight interface
↓
FlightTracker / FlightService
↓
save, cargo, market, finance
~~~

F13 records the separate MSFS EFB product surface. The EFB is an operational
cockpit companion for home, local/nearby markets, cargo, flight context, and
basic company status. It is not a duplicate of the desktop management app.

## Existing memo landscape

Important existing idea/design notes include:

~~~text
D00_FINANCE_LEDGER_MODEL.md
D01_SIMULATION_TIME_MODEL.md
F00_FINANCE_AND_LEDGER.md
F01_TRANSACTION_HISTORY.md
F01_I00_TRANSACTION_HISTORY.md
F02_AIRCRAFT_MARKET.md
F03_AIRCRAFT_WEAR_AND_FAILURE.md
F04_BANKING_AND_LOANS.md
F06_FLIGHT_OPERATIONS.md
F08_GOODS_MARKET.md
F12_SIMCONNECT_FLIGHT_INTERFACE.md
F13_MSFS_EFB_INTEGRATION.md
FXX_TEMP.md
SQL00_FINANCE_LEDGER_SCHEMA.md
~~~

GameMechanicsIdea.md is user-authored reference material and must not be
changed.

The SX-tagged EFB source note is also reserved and must not be changed.

## Current implementation state

The current game code still has the earlier application-specific structure:

~~~text
apps/game/src/world/
apps/game/src/save/
apps/game/src/models/
apps/game/src/ui/
~~~

Existing relevant classes include:

~~~text
WorldDatabase
WorldRepository
SaveDatabase
SaveRepository
NewSaveDraft
SaveMetadata
SaveCompany
SqliteDatabase in common/database
~~~

The intended backend structure in DEV010/DEV100 has not yet been implemented as
a full apps/game/src/backend tree.

The current SaveDatabase schema implementation is still the earlier small
schema and is not yet aligned with the canonical SQL001 definition. In
particular, the existing code uses older save_metadata fields and a floating
balance field. The next implementation phase must reconcile the code with
SQL001 and the schema registry rather than silently maintaining two schemas.

No migration runner has been implemented for the final v0.1.0 definition yet.

## Recommended next session

The next work should begin with v0.1.0 backend implementation, not broader
feature expansion:

1. compare current SaveDatabase/SaveRepository against SQL001;
2. introduce the migration runner and save_0001_initial_foundation;
3. update save models for simulation_day and integer minor-unit cash;
4. add structured SaveCreationResult errors;
5. implement SaveCreationService;
6. keep the existing UI flow as a client of the service;
7. add reopen, duplicate-path, rollback, and world-version tests;
8. only then refine the brief save-creation UI.

Do not implement markets, aircraft, finance history, or SimConnect during the
first v0.1 implementation slice.

## Session handoff rules

- Talk through architectural changes before broad refactors.
- Keep code changes scoped to the agreed development slice.
- Do not modify SX-tagged user-authored notes.
- Do not build or run the application unless explicitly requested.
- Keep canonical development SQL accurate with the implementation.
- Update schema version documentation whenever the save schema changes.
- Preserve the separation between world definitions and save state.
- Prefer SQL pagination and lazy loading for large world tables.
- Avoid adding broad custom styling when the task is backend architecture.
