# Transaction history integration

Status: Provisional
Priority: Important
Type: Integration design
Tags: finance, ledger, history, save-db, ui, pagination

## Purpose

Connect the finance ledger to readable, operation-first history without
exposing accounting internals as the primary player experience.

## Write flow

1. A domain service starts a save-database transaction.
2. It creates one `financial_operation` for the player-visible event.
3. It creates one or more categorized `ledger_transaction` children.
4. Each child receives balanced ledger entries.
5. The operating cash projection is updated and the operation commits.

The operation idempotency key is checked before creating any children. A retry
must return the existing operation rather than post another financial result.

## Read flow

The history screen queries `financial_operation` as its top-level row. The
query calculates or reads the operation's net cash impact and returns only the
requested page. Selecting an operation loads its child transactions and
ledger entries separately.

The default view should therefore show:

```text
date | operation | category summary | cash impact | resulting balance
```

The detail view can show the individual effects, for example cargo revenue,
fuel expense, landing fee, and maintenance expense for one flight.

## Query rules

- Filter by company, date, operation type, category, direction, amount, and
  optional domain reference.
- Resolve market references to show airport, commodity, side, quantity, unit
  price, and simulation day in the operation detail.
- Format timestamps from stored UTC into the player's local time beside the
  simulation day, for example `Day 4 23:30`.
- Order deterministically by `occurred_at` and `id`.
- Use SQL pagination; do not load the complete history into memory.
- Keep reversal operations visible and link them to the operation they reverse.
- Use the cached operating cash balance for normal reads, with reconciliation
  available for diagnostics.

## Boundaries

The integration layer prepares operation data for the UI. It does not decide
whether a trade, flight, maintenance action, or loan payment is valid; those
rules belong to the relevant domain service and the finance posting service.

## Open questions

- Whether the first UI page needs a running balance on every operation row.
- Which domain references should be clickable in v0.
- Whether deep history needs keyset pagination after the first implementation.
