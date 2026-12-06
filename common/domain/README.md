# Shared aviation-shaped types

## Purpose

These small structs support current world-data and Little Navmap import flows.

## Ownership

The types are currently compiled through `sx_common`, but their semantic
ownership remains with the world-data consumers. They are not a universal
aviation model.

## Dependencies

They depend on Qt Core (`QString`) and have no database or UI behavior.

## Public types

`Airport`, `Runway`, `NavFeature`, and `NavFeatureType` are the current public
records.

## Units and coordinate conventions

Latitude and longitude are decimal degrees. Altitudes, runway dimensions, and
airport elevations are feet. Headings are degrees. No type performs unit
conversion or coordinate normalization.

## Schema/data-source coupling

Field names and coverage mirror the current Little Navmap/import schema,
including operational counts and ratings. Treat additions as source-contract
changes, not automatically portable domain abstractions.

## Current consumers

Debug-utils world building, airport overlays, repositories, and the game world
database consume these records today.

## Rules for adding a type

Add a type here only when at least two current consumers need the same
source-shaped record. Keep simulator telemetry in `common/msfs24` and game
rules in `apps/game`; do not add persistence, market, contract, or UI behavior.
