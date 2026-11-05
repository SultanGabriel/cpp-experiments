# SXFS Application Context Brief

Updated: 2026-10-16

This document is a working context handoff for the SXFS repository. It describes the current application split, the database direction, the game save lifecycle, the UI foundation, the documentation rules, and the next safe implementation steps.

## 1. Product and repository identity

The repository directory remains:

```text
/mnt/s/Projects/sx-world-sphere
```

The repository is now treated as a small monorepo. The root name must not be changed.

The new game application is called **SX Unnamed Game Thingy** in user-facing text. The existing application is retained as a separate tool and is called **debug-utils** in the project structure. The repository name remains `sx-world-sphere` for continuity.

The applications use Qt 6.12 and C++20. Shared code should remain framework-aware where it already depends on Qt, but application-specific behavior must stay inside its owning app.

## 2. Repository structure

```text
common/
  Shared SQLite wrapper, logging, common domain types, and shared theme assets.

apps/debug-utils/
  The existing globe/debug/world-studio application.
  It works with the Little Navmap database and contains airport browsing,
  world-building, rendering, and diagnostic UI.

apps/game/
  The new SXFS game application.
  It owns the game UI, world/save database orchestration, and future game logic.

_notes/
  Project definitions, development proposals, SQL definitions, ideas, and
  Codex handoff/context notes.

scripts/
  Reserved for project scripts and developer tooling as the repository grows.
```

The two applications should remain independent at the application level. Code belongs in `common` only when it is genuinely reusable and does not contain game-specific behavior.

## 3. Database model

The long-term database split is:

```text
world.db       Static game-world definitions
SaveName.db    Mutable state for one complete playthrough
```

### World database

`world.db` answers:

> What exists in this world?

It may contain imported Little Navmap/MSFS data and derived game definitions:

- airports, runways, parking, regions, and profiles;
- commodities and commodity categories;
- market templates;
- facility types and recipes;
- world metadata and content version information.

The packaged current world database is:

```text
apps/game/data/sx-world.db
```

The world database is treated as immutable by the game at runtime. World generation/editing belongs to debug-utils or a future dedicated content pipeline.

### Save database

A save database represents one complete playthrough and should be copyable as a single file. The default save directory is the platform application-data directory under `saves`; on Windows this is expected to resolve below the application’s local app-data location.

The first schema currently contains:

```text
simulation_day
save_metadata
player_profile
company
company_account
```

The save binds itself to:

- a stable `world_id`;
- a `world_content_version`;
- a game version;
- a world seed;
- the authoritative current simulation day.

Money is stored as integer minor units. The v0.1 starting balance is currently EUR 100,000.00 when the save uses EUR.

## 4. Simulation time

Game logic is intended to use `simulation_day`, not raw wall-clock time. Each simulation day stores useful real-world timestamps such as creation, start, last simulation, completion, status, and trigger.

The player-facing concept should eventually look like:

```text
Day 4 · 23:30
```

The day number is game time; the displayed clock portion is derived from the simulation state and/or the controlled simulation clock. Real-world timestamps are recorded for auditability and resume behavior, but they must not silently become the game’s authoritative time model.

The market direction is intended to use one candle per simulated hour with a configurable maximum history limit of seven days. The market implementation is not part of the current v0.1 schema yet.

## 5. Save creation and loading lifecycle

### Save creation

The creation flow is in:

```text
apps/game/src/ui/screens/save_creation/
```

Player and company creation use separate UI components so they can later be reused inside the game. Company creation is mandatory for a new save, even though the UI components remain separate.

The creation flow currently supports:

- pilot/player information;
- callsign and experience selection;
- company information;
- starting airport selection;
- initial cash;
- save-name entry;
- final review;
- actual save-file creation;
- validation by closing and reopening the created file.

The database write is performed through `SaveRepository::createFromDraft` and is transactional. A failed first migration must not leave a misleading half-created save file.

### Save loading

The loading layer is:

```text
apps/game/src/save/save_session.h
apps/game/src/save/save_session.cpp
```

`SaveSession` owns the lifetime of one opened save and its bound world database. Its `open` process is:

```text
close previous session
open world.db read-only
read and validate world metadata
open the selected save without creating a missing file
validate the save schema
validate world id and world content version
validate the initial save state
update last-played timestamp
load a SaveSummary
keep both database handles alive for the game session
```

`GameWindow` owns the active `std::unique_ptr<SaveSession>`. The destructor is intentionally defined out-of-line because `SaveSession` is forward-declared in the window header; this avoids the incomplete-type error from `std::unique_ptr`.

## 6. Current game UI

The game UI is in:

```text
apps/game/src/ui/
```

The current navigation foundation is:

```text
Main menu
  ├── New game flow
  ├── Load save
  └── Dashboard

Dashboard
  ├── Overview
  ├── Markets
  ├── Operations
  ├── Company
  └── Finance
```

The dashboard areas currently provide the navigation/page foundation and placeholders. They are not yet full market, finance, operations, or company implementations.

The main menu save picker now uses:

- a transparent scroll area;
- a centered grid;
- a New Game card as the first element;
- one card for every discovered `.db` save;
- disabled cards for unreadable saves;
- selectable valid save cards;
- a Load Selected action;
- centered save heading and refresh control.

The title block is positioned slightly above the visual center so the remaining lower space is available to the save grid. The current card styling is in `apps/game/theme/game.qss` and is intentionally limited to game-specific surfaces and highlights while the shared theme provides the general application styling.

## 7. Shared technical foundations

`common` currently contains:

- `common/database/sqlite_database.*`: shared SQLite/Qt SQL lifecycle wrapper;
- `common/logging/*`: Qt category logging and file logging setup;
- common domain data used by more than one application;
- shared Qt theme resources.

Logging is initialized by the game and writes to the application data directory. Qt’s category output and the file logger currently both exist; future cleanup may decide whether console output should be reduced or formatted consistently.

The database layer must keep connection ownership and query lifetimes clear. In particular, repository objects and `QSqlQuery` instances should be destroyed before the owning database is closed or its connection is removed.

## 8. Development roadmap

The development plan is represented by `DEV010` / `DEV100` documentation. The intended milestones are:

### v0.1.0

- create one complete save;
- open an existing save;
- migrate and validate the save schema;
- safely close a save;
- bind the save to one immutable world database and content version;
- persist player, company, starting airport, and initial cash;
- provide the basic UI flow and loaded dashboard shell.

### v0.2.0

- advance and persist the authoritative simulation day;
- record real-world timestamps for simulation-day processing;
- record company money through financial operations and categorized ledger data;
- own multiple aircraft;
- track aircraft location, hours, and operational state;
- use debug UI/mock controls until simulator integration exists.

### v0.3.0

- maintain lazy airport/commodity market state;
- generate hourly candle history;
- keep the market history limit configurable;
- move goods between aircraft and airport storage;
- establish location-aware inventory;
- consider warehouses as an extension;
- provide an initial market-loading/progress experience if pre-generation is used.

### v0.4.0 and later

- broader operations and contracts;
- richer finance, facilities, production, and warehouses;
- aircraft market and acquisition flows;
- optional wear/failure systems later, not in the initial aircraft implementation;
- EFB and simulator-facing features.

### v0.5.0 target direction

SimConnect integration for MSFS 2024 is a mandatory, highest-priority feature. It should be isolated behind an interface so other simulator/game adapters can be added later. The main desktop application remains the full management interface; the in-simulator EFB remains a compact operational interface.

## 9. Domain direction

The intended main desktop areas are organized around player intent:

```text
Overview     What is happening?
Markets      What can I buy or sell?
Operations   What am I doing?
Company      What do I own and control?
Finance      Where did the money go?
```

Important domain boundaries:

- markets define and simulate local goods markets;
- operations manage flights, jobs, and contracts;
- company owns aircraft, inventory, warehouses, and facilities;
- finance records player money through operation-first ledger data;
- world data defines static content;
- save data stores mutable playthrough state.

The goods market is intended to behave like a physical market with stock-market presentation. Stock, supply, demand, volume, and net buying/selling pressure influence price. Player actions create market executions, inventory changes, and financial operations atomically. Candlestick charts are presentation of market history, not the primary domain model.

## 10. Documentation rules

Important note locations:

```text
_notes/0. Definitions/
  Definitions of memo types, domain boundaries, and priority conventions.

_notes/Ideas/dream/
  Feature and architecture ideation.

_notes/Development/
  Concrete development proposals and decisive SQL definitions.

_notes/codex/
  Codex handoffs, implementation notes, and context briefs.
```

Development documents use `DEV` identifiers such as `DEV010` for v0.1.0. They should have a table of contents, true Roman-numeral chapters, and major TODOs represented with the agreed numbering style. SQL definitions for active development belong under `_notes/Development/0. SQL Definitions`, not under `_notes/0. Definitions`.

`SX`-tagged notes are reserved for the project owner. They may be referenced for context, but they must never be changed, moved, or deleted by implementation work.

Ideas that arise during planning should be captured in the appropriate feature/provisional queue rather than silently turning into architecture or code. The `FXX_TEMP` queue is used for unresolved future ideas and should be discussed before being converted into final feature documents.

## 11. Current implementation state and next work

The latest implementation work is focused on the v0.1 save backend and game shell. The next coding work should confirm the complete save lifecycle:

1. the main menu’s card grid renders correctly;
2. a new save appears as a card after creation;
3. closing and reopening the application lists the save;
4. loading the card opens the dashboard with the persisted summary;
5. a missing, corrupt, or world-version-mismatched save fails without creating a replacement file;
6. the active `SaveSession` remains the single owner of the opened save/world pair.

No market, finance, aircraft, warehouse, SimConnect, or EFB system should be treated as complete merely because the dashboard has an empty module page. Those systems still need their own development proposals, schema work, repositories/services, tests, and UI.

When extending the save schema, update all three together:

```text
runtime migration in SaveDatabase
canonical SQL under _notes/Development/0. SQL Definitions
the relevant development/context documentation
```

Keep migrations forward-only and explicit. Never use the world database as a mutable save-state store, and never make save loading silently create a file for a path selected by the player.
