# Finance ledger schema plan

Status: Provisional
Priority: Core
Type: SQL design
Tags: finance, ledger, save-db, schema, migration

This is a planning document, not an applied migration.

## `company_account`

One company has one `operating_cash` account in v0. Keep the table and account
identifier so the save layer has a stable owner for cash transactions and can
support a genuinely useful second account later without redesigning the
ledger. Do not create reserve, aircraft, facility, or credit accounts merely
to make the schema look more complete.

```text
id
company_id
account_code
account_type       -- v0: operating_cash
currency_code
cached_balance_minor
created_at
```

`cached_balance_minor` is a projection. It must be updated in the same database
transaction as its ledger entries and remain reconstructable from the ledger.

Income, expense, and loan-liability values are internal ledger balancing
buckets, not additional rows in `company_account` and not player-managed cash
accounts.

## `financial_operation`

This is the parent record for one meaningful domain event. It is the primary
unit shown in the finance history UI and owns the retry boundary.

```text
id
company_id
simulation_day
simulation_hour       -- optional sub-day position for hourly systems
operation_type       -- trade, flight_completion, maintenance, loan_payment, ...
occurred_at_utc       -- real-world event time; not game time
reference_type       -- optional domain record type
reference_id         -- optional domain record identifier
description
idempotency_key
status               -- posted, reversed, or future status values
reverses_operation_id
created_at
```

`simulation_day` references the save's `simulation_day.day_number`. The
`occurred_at_utc` is an audit and presentation timestamp, not the source of
game time. The UI may convert it to local time and display it with the
simulation day, for example `Day 4 23:30`.

The idempotency key is unique within the company. Creating the parent,
its child transactions, ledger entries, and updated cash projection happens in
one save-database transaction.

For a market operation, `reference_type` is `market_execution` and
`reference_id` identifies the execution that contains the airport, commodity,
side, quantity, executed price, and simulation day. The execution may also
hold the direct foreign key back to this operation for efficient UI queries.

## `ledger_transaction`

```text
id
financial_operation_id
category_id
description
created_at
```

`category_id` is a stable hard-coded application identifier. It is not a
foreign key to world content. The first version uses a fixed two-level
hierarchy and can extend the identifier list later without introducing a
category editor.

One `financial_operation` may own multiple ledger transactions. For example,
a completed flight can produce separate categorized transactions for cargo
revenue, fuel, landing fees, and maintenance.

## `ledger_entry`

```text
id
ledger_transaction_id
company_account_id     -- nullable; set for the company-owned cash side
system_bucket          -- nullable; set for income, expense, or liability side
amount_minor
memo
```

All entries belonging to one `ledger_transaction` must sum to zero. SQLite
cannot enforce that aggregate constraint directly; the finance service must
validate it before commit, and reconciliation tooling should detect drift.

Exactly one of `company_account_id` or `system_bucket` should be set for an
entry. A v0 transaction must include the company's operating cash account on
its company-owned side; the remaining entries use internal system buckets.

The company-owned side of a v0 transaction points to the operating cash
account. The balancing side can use an internal system bucket such as
`trade_income`, `maintenance_expense`, or `loan_liability`; those buckets do
not represent spendable company money.

## Loan boundary

A loan is a separate save-domain contract with principal, interest, schedule,
outstanding balance, and status. Its disbursement and repayments create normal
ledger transactions, but a loan does not create a new company account.

## Storage rules

- Store money as integer minor units, never `REAL` floating-point values.
- Keep operational records such as `trade`, `flight`, `maintenance`, and
  `loan_payment` separate from the financial ledger.
- Use `financial_operation` as the grouping and idempotency boundary for
  related financial effects.
- Keep market state, inventory, and simulation state separate from financial
  accounts. They affect cash only through explicit domain operations.
- Require event-like financial operations to reference
  `simulation_day.day_number`; system timestamps are audit metadata only.
- Link operational records to `financial_operation` through its reference
  fields.
- Post domain state changes and ledger entries in one save-database transaction.
- Add indexes for company/time, account/time, transaction type, and reference.

## Migration note

The current prototype `company_account` balance is not yet a final schema.
When this design is implemented, the migration must preserve the starting
balance as an opening ledger transaction rather than silently discarding it.
