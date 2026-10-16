# Finance ledger model

Status: Provisional
Priority: Core
Type: Design decision
Tags: finance, ledger, accounting, company, source-of-truth

## Decision

Company money is represented by an append-only ledger. In v0, each company has
one real, player-facing operating cash account. Its balance may be cached for
fast UI reads, but it is a projection that can be reconciled from ledger
entries.

The ledger is intentionally double-entry-shaped without trying to model every
real-world accounting rule. Each financial transaction has two or more signed
entries whose total is zero. The non-cash side may be represented by an
internal system bucket such as income, expense, or loan liability. These are
ledger balancing concepts, not additional company accounts that the player
must manage.

Transactions use a small hard-coded two-level category hierarchy. Categories
are stable application identifiers such as `trade.purchase`,
`aircraft.maintenance`, and `finance.loan_interest`. They are not player-
editable world content.

Every financial operation belongs to a save `simulation_day` and stores a UTC
event timestamp. Market-related operations may also store a simulation hour.
The day number is the source of game time for finance; the timestamp supplies
the real-world time shown alongside it in the UI, such as `Day 4 23:30`.

## Signed entry rule

Entries are expressed from the company system's perspective:

- positive increases the account's represented value;
- negative decreases it;
- the entries of one transaction must sum to zero.

Examples:

```text
Cargo sale for 100:
  operating_cash       +100
  trade_income         -100

Loan disbursement for 1,000:
  operating_cash       +1,000
  loan_liability       -1,000

Loan repayment of 110:
  operating_cash       -110
  loan_liability       +100
  interest_expense     +10
```

The UI presents the operating cash balance directly. Loan debt is represented
by a separate loan contract and its outstanding balance, not by creating a
separate spendable credit account. Gameplay code should not infer debt by
subtracting random transactions from company cash.

Market simulation, inventory, aircraft condition, and facility state are not
financial accounts. They have their own save-state models and only affect the
cash account when a domain operation creates a real payment or revenue event.

## Operation boundary

A domain operation that changes money must perform its state changes and
ledger posting atomically. For example, a cargo purchase must not deduct cash
without also changing inventory and market stock.

Each operation should provide an idempotency key so a retry cannot post the
same financial result twice.

The save layer represents this explicitly as a `financial_operation` parent.
It describes one player-visible domain event, such as a completed flight or a
cargo trade. One operation may contain multiple categorized
`ledger_transaction` records, and each ledger transaction contains the signed
entries needed to balance that effect.

Market operations reference their `market_execution`. Through that reference,
finance history can show the airport market, commodity, buy or sell side,
quantity, executed unit price, total value, and simulation day.

## Ownership and responsibilities

- `FinanceService` validates and posts financial transactions against the
  company's operating cash account.
- Domain services decide what an operation means and provide its references.
- Repositories persist records but do not invent financial rules.
- UI reads account projections and paginated financial operations, opening
  their child transactions and entries for detail.
- Loans, maintenance, trades, and aircraft purchases use the same posting
  path, while loan contracts remain separate from the ledger.
- Background market simulation does not create financial operations. Only a
  player-owned execution or another real company operation changes company
  cash.

## Deliberate limits

The first version uses one currency and one operating account per company. It
does not include reserve accounts, earmarked aircraft or facility accounts,
personal finances, multiple banks, or detailed regulatory accounting. The
internal account/bucket abstraction may expand later only when it creates a
real gameplay decision.

## Follow-up

The schema planning is captured in `SQL00_FINANCE_LEDGER_SCHEMA.md`. The
remaining queue items define the domain operations that will post to this
ledger.
