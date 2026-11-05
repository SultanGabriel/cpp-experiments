# V0.1.0 save creation foundation

Status: Proposed
Target: v0.1.0
Type: Development
Tags: v0.1.0, save-creation, world-binding, migrations, backend, ui

## Contents

- [I. Major TODO register](#i-major-todo-register)
  - [I00 - Save lifecycle](#i00---save-lifecycle)
  - [II00 - World binding and validation](#ii00---world-binding-and-validation)
  - [III00 - Initial player and company state](#iii00---initial-player-and-company-state)
  - [IV00 - Save creation UI](#iv00---save-creation-ui)
  - [V00 - Safe failure and recovery](#v00---safe-failure-and-recovery)
- [II. Scope and release boundary](#ii-scope-and-release-boundary)
- [III. Architecture](#iii-architecture)
- [IV. Logical database contract](#iv-logical-database-contract)
- [V. Save creation flow](#v-save-creation-flow)
- [VI. UI pages](#vi-ui-pages)
- [VII. Project structure](#vii-project-structure)
- [VIII. Completion criteria](#viii-completion-criteria)
- [IX. Explicitly deferred](#ix-explicitly-deferred)

## I. Major TODO register

These are the major outcomes for v0.1.0. They are not small implementation
tickets.

### I00 - Save lifecycle

Create, open, migrate, validate, and safely close one complete SQLite save
file. A save must be a real independent playthrough file, not an in-memory
draft.

### II00 - World binding and validation

Open one immutable world database read-only, verify its metadata, and bind the
new save to its world ID and content version. Required airport references must
be validated before the save is committed.

### III00 - Initial player and company state

Persist the player profile, mandatory company, headquarters or starting
airport, and initial operating cash using one atomic creation transaction.

### IV00 - Save creation UI

Provide a short navigable flow for entering player data, company data, choosing
a starting airport, reviewing the result, and creating the save.

The UI is a client of application services. It must not contain SQL or assemble
the save transaction itself.

### V00 - Safe failure and recovery

Reject invalid input, incompatible worlds, existing save paths, migration
failures, and failed transactions without leaving a misleading partial save.

## II. Scope and release boundary

v0.1.0 proves that the application can create and reopen the foundation of a
playthrough.

The release includes:

- one installed world database;
- one new save file per creation action;
- player and company identity;
- one starting airport reference;
- one operating cash balance;
- schema versioning and migrations;
- save validation and reopen checks;
- a brief save creation UI;
- logging for the major lifecycle stages.

The release does not simulate time yet. A new save may contain an initial
simulation day row so later systems have a stable starting point, but advancing
the day belongs to v0.2.0.

## III. Architecture

### III.1 Database boundaries

world.db is opened read-only through WorldDatabase. It supplies:

- world metadata;
- airport identity and stable IDs;
- the selected starting airport;
- future static content references.

The save file is opened read/write through SaveDatabase. It owns:

- save metadata;
- player and company state;
- initial cash;
- the save schema version;
- the initial simulation-day record.

The two databases are not joined through SQLite foreign keys. Save creation
validates world references through WorldRepository before writing them into the
save.

### III.2 Application service boundary

SaveCreationService is the only component that coordinates the complete
creation operation.

The UI supplies a validated or partially validated NewSaveDraft. The service:

1. validates the draft against the world database;
2. chooses and protects the save path;
3. opens the save database;
4. runs migrations;
5. creates all initial rows inside one transaction;
6. commits;
7. performs a lightweight reopen or integrity check;
8. returns a SaveCreationResult.

Repositories perform SQL mapping. They do not own the workflow. Domain models
do not include QSqlQuery or Qt widget types.

### III.3 Result and error model

The service should return structured outcomes rather than forcing the UI to
parse SQL error strings.

The result should distinguish:

- created;
- invalid draft;
- world unavailable;
- incompatible world;
- save already exists;
- migration failed;
- database open failed;
- transaction failed;
- verification failed.

The UI can then show a useful message and preserve the user's draft where it is
safe to do so.

### III.4 Migration policy

The save database uses ordered migrations and a schema version.

The first migration creates the v0.1.0 tables. Future migrations must:

- be monotonic;
- run inside a transaction where SQLite permits;
- be safe to retry after a failed migration;
- never silently reinterpret existing data;
- record the resulting schema version.

A possible first migration name is:

~~~text
save_0001_initial_foundation
~~~

The canonical v0.1.0 SQL definition is maintained in
Development/0. Definitions/SQL001_SAVE_FOUNDATION.sql. This document defines
the ownership and behavior around that exact schema.

## IV. Logical database contract

### IV.1 save_metadata

One row identifies the save and its compatibility context:

~~~text
id                         fixed at 1
schema_version
save_name
world_id
world_content_version
game_version
created_at_utc
last_played_at_utc
current_simulation_day
world_seed
~~~

current_simulation_day starts at 1. It is a pointer for later simulation logic,
not an implementation of day advancement in this release.

### IV.2 simulation_day

v0.1.0 creates the initial record:

~~~text
day_number                 1
created_at_utc
started_at_utc
last_simulated_at_utc
completed_at_utc           nullable
status                     active
trigger                    save_creation
~~~

v0.2.0 will add the service that advances and completes days.

### IV.3 player_profile

The player is separate from the company so the identity can later survive a
company split or company-management expansion:

~~~text
id
display_name
callsign
experience
created_at_utc
~~~

The first release persists the identity fields required by the creation flow.

### IV.4 company

Company creation is mandatory in v0.1.0:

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

headquarters_airport_id is a stable world reference. The database does not
copy the entire airport row into the save.

### IV.5 company_account

v0.1.0 has one player-facing operating account:

~~~text
company_id
currency_code
balance_minor
updated_on_day
~~~

The initial balance is inserted as integer minor units. No floating-point
balance is used. Multiple accounts, loans, and credit facilities are deferred.

## V. Save creation flow

The backend flow is:

~~~text
NewSaveDraft
    ↓
validate player and company fields
    ↓
validate selected airport against world.db
    ↓
reserve a new save path
    ↓
open or create save.db
    ↓
run migrations
    ↓
begin transaction
    ↓
insert save_metadata
insert simulation_day day 1
insert player_profile
insert company
insert company_account
    ↓
commit
    ↓
verify the save can be reopened
    ↓
return SaveCreationResult
~~~

The save path must not silently overwrite an existing save. If the requested
name already exists, the service returns a conflict and the UI asks for a
different name.

If any insert fails, the transaction rolls back. If post-commit verification
fails, the result is an explicit verification failure and the save is not
presented as playable.

The service should use an idempotency key or creation guard so repeated
activation of the final UI action cannot create two companies in one save.

## VI. UI pages

These pages are intentionally brief. Their job is to provide a reliable
front-end for the backend contract, not to become a full management UI.

### VI.1 Save browser

Shows existing save files and basic metadata:

- save name;
- world;
- company;
- last played time;
- schema or compatibility status.

Actions:

- open;
- create new save;
- refresh;
- show an actionable error for an invalid or incompatible save.

### VI.2 Player profile page

Collects the minimum player identity:

- display name;
- optional portrait or cosmetic fields only if already supported.

It updates the in-memory NewSaveDraft. It does not write the database.

### VI.3 Company page

Collects the mandatory company data:

- company name;
- short name;
- focus or operating style;
- starting cash is displayed as a rule-controlled value, not freely editable
  by the player.

The company component should remain reusable later for company editing and
company administration.

### VI.4 Starting airport page

Uses WorldRepository to search and select an airport.

The first version should show a practical subset:

- ident or ICAO;
- name;
- city;
- country;
- elevation;
- rating or game-fit summary where available.

The page may use SQL pagination. It must not load the entire airport table into
memory.

The selected airport is stored in NewSaveDraft until the final commit.

### VI.5 Review page

Displays the complete draft:

- player;
- company;
- starting airport;
- initial cash;
- selected world and content version;
- save filename.

The page offers back navigation without losing the draft and a final create
action.

### VI.6 Creation progress and result

The creation page or modal reports coarse phases:

~~~text
Validating world
Preparing save
Applying migrations
Creating initial state
Verifying save
Complete
~~~

It should disable duplicate submission, preserve a useful error, and offer a
direct path to open the created save after success.

This progress contract can later become the v0.3.0 market load-period screen
without changing the save service boundary.

## VII. Project structure

The first implementation can introduce the backend boundary without moving
every existing file at once:

~~~text
apps/game/src/
├── backend/
│   ├── database/
│   │   ├── world/
│   │   │   ├── world_database.*
│   │   │   └── world_repository.*
│   │   ├── save/
│   │   │   ├── save_database.*
│   │   │   └── save_migrations.*
│   │   └── repositories/
│   ├── domain/
│   │   ├── player/
│   │   ├── company/
│   │   └── save/
│   └── services/
│       └── save_creation_service.*
├── ui/
│   ├── app/
│   ├── components/
│   └── screens/
│       ├── main_menu/
│       └── save_creation/
└── game_main.cpp
~~~

The existing world and save classes can be moved behind these names in small
steps. The important boundary is that UI code depends on service interfaces
and domain models, not on SQL connections.

For CMake, the preferred v0.1.0 shape is:

~~~text
sx_common
    ↓
sx_game_backend
    ↓
sx_game
~~~

sx_game_backend contains the world/save database boundaries, migrations,
repositories, domain models, and SaveCreationService. sx_game contains startup,
window composition, and the brief UI flow.

## VIII. Completion criteria

v0.1.0 is complete when:

- a valid world database can be opened read-only;
- a new save can be created at a non-conflicting path;
- migrations create the expected schema;
- player, company, starting airport, account, and initial day are persisted;
- the created save closes and reopens successfully;
- a copied save opens as a separate file;
- invalid airport or world references are rejected;
- duplicate save names do not overwrite existing saves;
- failed creation leaves no playable partial state;
- the UI can navigate back and forth without losing the draft;
- the final create action cannot be submitted twice accidentally;
- the application logs the major phases without leaking sensitive data.

## IX. Explicitly deferred

- simulation-day advancement;
- finance history beyond initial cash;
- aircraft ownership and flight state;
- market state, candles, and market loading;
- inventory, cargo, and warehouses;
- facilities and recipes;
- loans and banking;
- flight tracking and mock flight board;
- SimConnect and EFB integration;
- aircraft wear, maintenance, and failures;
- advanced save slots, cloud saves, or multiplayer.
