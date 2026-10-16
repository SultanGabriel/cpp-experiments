# Domain boundaries

Status: Reference
Priority: Foundation
Type: Definition
Tags: architecture, world, save, domain

## World data

`world.db` describes what can exist in the game world:

- airport and infrastructure definitions
- commodity definitions
- aircraft types and static specifications
- market templates and base values
- facility and recipe definitions

## Save data

`save.db` describes what happened in one playthrough:

- player and company state
- accounts and financial history
- owned aircraft and their condition
- market state and listings
- trades, flights, maintenance, and events

## Player and company

The player is the person operating the company. The company owns the money,
assets, aircraft, warehouses, and facilities. A player may be recorded as the
actor behind an operation, but personal finances are out of scope until they
become a real game feature.

## Finance

Financial history is append-only. A displayed company balance may be a cached
projection, but it must be possible to reconstruct it from the ledger.

The v0 company has one operating cash account. Loans are separate contracts,
and market, inventory, aircraft, and facility state are not financial
accounts; they change company cash only through explicit domain operations.
