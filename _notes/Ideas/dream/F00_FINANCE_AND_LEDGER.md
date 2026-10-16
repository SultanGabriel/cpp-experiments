# Finance and ledger

Status: Draft
Priority: Core
Type: Feature
Tags: finance, ledger, company, economy

## Purpose

Give the company a trustworthy financial system for income, expenses, assets,
trades, maintenance, and future services.

## Intended behavior

- The company owns one operating cash account in v0.
- Every money movement creates an immutable ledger transaction.
- Transactions use a small hard-coded two-level category hierarchy, such as
  `trade.purchase`, `aircraft.maintenance`, and `finance.loan_interest`.
- Transactions have a category, simulation day, UTC event timestamp, amount,
  description, and references to the operation that caused them.
- The current balance can be cached for fast display, but the ledger remains
  the source of truth.
- Finance code must support reversals or refunds without editing old history.
- The first version can use one currency and one company account.
- Categories are stable application identifiers, not player-editable content.

## Boundaries

This feature does not include personal player finances, taxes, loans, payroll,
multiple currencies, or accounting automation yet.

The goods market, aircraft market, maintenance system, and future banking
system should create normal financial operations rather than modifying
balances directly. A market operation references its execution so the finance
UI can show where and how the transaction happened. Background market
simulation does not create money movements. Loan contracts are covered
separately by `F04`.

## UI direction

The finance screen should show the current balance, recent activity, income
and expense summaries, and a paginated transaction history with filters and a
detail view.

## Open questions

- Which transaction categories are visible to players versus internal?
- Which market execution details should be shown directly in the finance row
  versus its detail view?

## Weight

```text
Gameplay impact:   High
Player visibility: High
Effort:            Medium
Risk:              Medium
Priority:          Core
```
