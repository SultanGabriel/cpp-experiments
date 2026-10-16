# Transaction history

Status: Draft
Priority: Important
Type: Feature
Tags: finance, ledger, history, ui

## Purpose

Make the company’s financial activity understandable instead of reducing it to
a changing balance.

## Intended behavior

- Show all company financial operations in reverse chronological order.
- Support SQL-backed pagination rather than loading the complete history.
- Filter by date, category, direction, amount range, and related operation.
- Show parent and child category labels while filtering by stable category IDs.
- Display a concise operation row with simulation day, real-world local time,
  description, amount, and
  resulting balance.
- Treat `financial_operation` as the user-facing history row. It represents a
  meaningful domain event such as a trade, flight completion, maintenance
  action, aircraft purchase, or loan payment.
- Open a detail view showing the child categorized transactions and internal
  ledger entries for the selected operation.
- Show references such as a trade, flight, aircraft, airport, commodity, or
  maintenance event from the operation detail.
- For market operations, show whether the player bought or sold, the airport
  market, commodity, quantity, executed unit price, total value, and simulation
  day.
- Keep reversals and corrections visible as new entries.

## Boundaries

This is the presentation and query feature around the finance ledger. It does
not define how money is created or spent; that belongs to `F00`.

## UI direction

Use a professional table with summary cards above it and a detail panel or
 modal for the selected operation. Empty, filtered, and failed-query states should
be explicit.

## Open questions

- Should the history show a running balance for every row or only on details?
- Which references should be clickable in the first version?
- Do players need export functionality?
- Should the first version use offset pagination or keyset pagination for deep
  history?

## Weight

```text
Gameplay impact:   Medium
Player visibility: High
Effort:            Medium
Risk:              Low
Priority:          Important
```
