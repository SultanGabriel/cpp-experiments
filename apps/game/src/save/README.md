# Save v0

The save database is mutable state for one playthrough. It is separate from
the read-only world database:

```text
world.db  = definitions and static content
save.db   = this player's state
```

The v0.1.0 schema contains only:

```text
simulation_day
save_metadata
player_profile
company
company_account
```

Markets are intentionally not copied into a new save yet. A future market
repository can create `market_state` rows lazily from `world.db` commodity and
market definitions when an airport/commodity becomes relevant.

`SaveRepository::createFromDraft` is the first write boundary. It receives
plain models plus the selected world metadata, writes the complete initial
state in one transaction, and either commits the save or rolls it back.

`SaveDatabase` owns the SQLite connection and performs the small v0.1.0
migration from an empty database to schema version 1. It validates the required
tables and columns before a save is considered usable. The creation flow then
closes and reopens the file and verifies the initial state before reporting
success.

The save creation screen calls `SaveRepository::createFromDraft` and refuses
to overwrite an existing save filename. The initial account stores integer
minor units, and the save records its immutable world ID and content version.

`SaveSession` is the loading boundary. It opens an existing file without
creating one, validates the schema and world binding, updates the real-world
last-played timestamp, loads the persisted summary, and keeps the world/save
connections alive for the active game session. The main menu and post-creation
flow both use this same path.

FIXME {SX-TASK}: Call `SaveRepository::createFromDraft` from the final save
creation screen instead of showing the prototype confirmation message.

FIXME {SX-TASK}: Add a migration runner keyed by SQLite `user_version` before
the save schema grows beyond v0.

FIXME {SX-TASK}: Add a market repository with lazy market-state creation and
transaction/history writes once the first simulation loop exists.
