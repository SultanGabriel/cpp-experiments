# Database layer

This is the active database boundary for the application.

```text
apps/debug-utils/src/database/
├── lnm_database.*          read-only Little Navmap adapter
├── airport_repository.*    source/canonical airport queries
├── overlay_data_service.*  airport data for the current renderer
└── world_builder_service.* LNM-to-world.db authoring service

The shared Qt SQLite connection/transaction bridge lives in
`common/database/sqlite_database.*`.
```

The world builder is intentionally separate from gameplay. It reads the LNM source database as an input, then creates a new canonical `world.db`. Runtime code should later open `world.db` as world content and keep mutable playthrough state in a separate save database.

The old `apps/debug-utils/src/db/` directory currently contains only the unused runway/navigation experiments. Those can move into this boundary when their repositories are brought into the canonical import pipeline.
