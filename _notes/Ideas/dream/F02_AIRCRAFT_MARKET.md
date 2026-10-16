# Aircraft market

Status: Draft
Priority: Optional
Type: Feature
Tags: aircraft, market, ownership, economy

## Purpose

Offer an optional aircraft ownership loop where the company can discover,
compare, buy, operate, and eventually sell aircraft.

## Intended behavior

- Static aircraft types and specifications come from `world.db`.
- Dynamic listings, asking prices, seller information, ownership, and sale
  history belong to `save.db`.
- Listings show useful operational facts: payload, range, cruise speed,
  operating cost, condition, and availability.
- Buying and selling always creates normal finance transactions.
- Ownership transfer and payment must happen atomically.
- The market can later support used aircraft, availability changes, and NPC
  sellers without changing the core finance boundary.

## Boundaries

Leasing, loans, insurance, financing, regulatory paperwork, and detailed
aircraft configuration are later extensions. The first version should not
become a flight simulator aircraft catalog.

## UI direction

Use a listing table with filters, comparison details, an aircraft preview, and
a clear purchase/sale confirmation. Condition and operating cost should be
visible before a decision is made.

## Dependencies

This depends on company finance, aircraft ownership, and at least a minimal
aircraft state model. It should remain optional and must not block the core
cargo economy.

## Open questions

- Are listings static world content or generated per save?
- Can NPCs buy aircraft, or are they only player-facing listings initially?
- Should used aircraft be cheaper but riskier because of condition?

## Weight

```text
Gameplay impact:   High
Player visibility: High
Effort:            High
Risk:              Medium
Priority:          Optional
```
