# Database schema version registry

Status: Normative
Type: Definition
Tags: database, schema-version, migrations, world-db, save-db

This registry records the database versions that the game understands. It is
updated whenever a canonical SQL definition or migration changes.

## Save database

~~~text
Database: save.db
Current schema version: 1
Development target: v0.1.0
PRAGMA user_version: 1
Canonical SQL: SQL001_SAVE_FOUNDATION.sql
Initial migration: save_0001_initial_foundation
~~~

Version 1 contains the v0.1.0 save foundation: save metadata, the initial
simulation-day record, player profile, mandatory company, starting airport
reference, and one operating cash account.

## World database

The game does not migrate world content as part of save migrations. The world
database owns and reports its own schema and content versions through
world_metadata.

When a save is created or opened, the game records or validates:

- world_id;
- world_metadata.schema_version;
- world_metadata.content_version;
- world_metadata.source_version.

The save database must never silently accept incompatible world content.

## Versioning rules

- schema versions are monotonic integers;
- save migrations are ordered and repeatable;
- PRAGMA user_version is the save database schema version;
- content versions are separate from schema versions;
- changing a table, constraint, index, or required meaning requires a schema
  version decision;
- the canonical SQL and migration implementation must describe the same
  resulting schema.



