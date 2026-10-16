# Save v0

The save database is mutable state for one playthrough. It is separate from
the read-only world database:

```text
world.db  = definitions and static content
save.db   = this player's state
```

The v0 schema contains only:

```text
save_metadata
company
company_account
```

Markets are intentionally not copied into a new save yet. A future market
repository can create `market_state` rows lazily from `world.db` commodity and
market definitions when an airport/commodity becomes relevant.

`SaveRepository::createFromDraft` is the first write boundary. It receives
plain models plus the selected world metadata, writes everything in one
transaction, and either commits the complete save or rolls it back.

FIXME {SX-TASK}: Call `SaveRepository::createFromDraft` from the final save
creation screen instead of showing the prototype confirmation message.

FIXME {SX-TASK}: Add a migration runner keyed by SQLite `user_version` before
the save schema grows beyond v0.

FIXME {SX-TASK}: Add a market repository with lazy market-state creation and
transaction/history writes once the first simulation loop exists.
