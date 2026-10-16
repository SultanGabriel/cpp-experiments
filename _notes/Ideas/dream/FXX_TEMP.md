# Temporary idea inbox

Status: Active
Priority: Medium
Type: Project management inbox
Tags: planning, pending, discussion, project-management

This file holds concepts that have surfaced but are not yet ready to become
permanent feature, design, or schema memos. Work through the list from top to
bottom. Each item must be promoted, resolved, or explicitly discarded before
the inbox is considered clear.

## 2. Company account model — Resolved

Status: Resolved

The first playable version uses one company-owned `operating_cash` account.
The account abstraction remains useful internally for ownership, cached
balances, reconciliation, and future extension, but the player does not
manage reserve, aircraft, facility, or credit accounts.

Loans remain separate contracts. Their disbursement, principal repayments, and
interest payments create categorized ledger transactions, while the loan's
outstanding balance remains part of the loan contract rather than another cash
account.

Market state, inventory, and simulation state are separate domain models. They
only affect the cash account when a domain operation creates a real payment or
revenue event.

**Destination:** `D00` and `SQL00`.

**Decision:** One operating cash account is enough for the first playable save;
keep the internal model extensible without exposing artificial accounts.

<!--
The original queue wording is retained below as historical context.

Define whether v0 has one company operating account or already supports
separate cash, reserve, and credit accounts. The company owns the accounts;
the player does not have personal finances yet.

**Likely destination:** `D00` and `SQL00`.

**Open question:** Is one account enough for the first playable save?
-->

## 3. Transaction history integration — Resolved

Status: Resolved

Financial history is operation-first. A `financial_operation` parent represents
one player-visible event and owns the idempotency boundary. It may contain
multiple categorized `ledger_transaction` children, each with balanced ledger
entries.

The UI paginates and filters parent operations using SQL. Details reveal the
child categories and internal ledger entries, while reversals remain visible as
new operations. This keeps the player-facing history readable without losing
technical auditability.

**Destination:** `F01`, `F01_I00`, and `SQL00`.

**Decision:** Build the parent `financial_operation` table in v0 rather than
grouping records only through a loose operation identifier.

<!--
The original queue wording is retained below as historical context.

Connect ledger entries to trades, flights, maintenance, aircraft purchases, and
loan payments so the finance UI can explain why money changed.

**Likely destination:** `F01_I00`.

**Open question:** What references should be clickable in the first finance
screen?
-->

## 4. Aircraft state boundary

The first save supports multiple owned aircraft. The minimum state is
ownership, aircraft type, registration, location, status, acquisition data,
and flight hours. Cargo remains separate, and flight history is represented by
the `flight` model in `F06`.

Flight cycles are not required in v0. Engine-start cycle tracking may become a
meaningful wear input later and belongs with the deferred damage and failure
feature in `F03`.

**Likely destination:** `D00` and `SQL00`.

**Open question:** What exact aircraft type data and crash/restart recovery
rules are required by the first flight loop?

## 5. Loan and financing integration

Decide when financing is offered and which purchases may use it. The current
direction is one lender, fixed-rate products, clear payment schedules, and no
opaque or catastrophic default behavior.

The main game scope is general working capital. Aircraft do not need to be
financed by loans in the first version; leasing or contract-job systems may be
better fits for aircraft acquisition later.

**Likely destination:** `F04_I00`.

**Open question:** What borrowing limits, repayment timing, and overdue
behavior make working-capital loans useful without turning them into an
unlimited-money exploit?

## 6. Project feature-switch policy

Keep the distinction clear between planning memos (`F00`) and runtime feature
flags. If optional gameplay is implemented behind a runtime switch later,
define that separately instead of overloading the memo naming scheme.

**Likely destination:** `D00`.

**Open question:** Do we need runtime switches before the first playable game,
or are build-time and save-version gates sufficient?

## 7. Goods market interaction

Buying and selling are interaction layers on top of the goods market rather
than the primary mechanic. Each market interaction must coordinate:

```text
update market stock
update company inventory
update company cash
write market order and execution
write financial operation and ledger transaction
```

The operation must not leave only one of these states changed if a later step
fails.

The market-first design is captured in `F08_GOODS_MARKET.md`.

**Likely destination:** `F08` and a future `F08_I00`.

**Open question:** Which order and execution behavior is needed for the first
playable market without building a full order book?

## 8. Flight completion operation

Define flight completion as the point where the game validates and applies the
transport result:

```text
record flight
transfer cargo
charge fuel and airport costs
update aircraft hours
write related ledger entries
```

Aircraft wear, maintenance, and failure consequences are explicitly deferred
to `F03`.

**Likely destination:** `F06` and `F06_I00`.

**Open question:** Which flight facts are supplied by the simulator/debug
tool, and which consequences are owned by the game save layer?

## 9. Maintenance operation

Define maintenance as a coordinated service that changes aircraft condition
and finances together:

```text
reduce company balance
improve aircraft condition
record downtime
write maintenance expense
```

**Likely destination:** `F07` and `F07_I00`.

**Open question:** What is the smallest maintenance action that is meaningful
before detailed aircraft systems exist?

## 10. Application layer boundaries

Keep database repositories, domain services, and UI responsibilities distinct:

```text
repositories  → database reads and writes
services      → domain decisions and coordinated operations
ledger        → authoritative money movements
UI            → displays state and sends commands
```

**Likely destination:** `D00` and the relevant `I00` documents.

**Open question:** Which service boundaries should exist in v0, and which can
remain inside the save/game application until the domain stabilizes?

## 11. Goods market simulation and tuning

The market should not be a collection of random prices. The provisional market
model is now captured in `F08_GOODS_MARKET.md`: price derives from stock,
target stock, supply, consumption, local modifiers, daily volume, and bounded
noise. The game uses discrete simulated days and lazily catches markets up to
the current save day.

Market depth and a buy/sell spread should make large purchases increasingly
expensive and prevent instant money generation through repeated trading.

**Likely destination:** `F08` and a future `F08_I00`.

**Open question:** What is the smallest scarcity formula that still makes
different airport markets feel meaningfully different?

## 12. Background economy and lazy simulation

Markets should continue existing without the player, but we should not update
every airport continuously. Store a last-simulated game day and simulate
missing game days when a market, facility, or event is requested. The global
save clock advances by one controlled day per new session rather than by wall
clock elapsed time.

**Likely destination:** `D01` and `F08_I00`.

**Open question:** Which save-state objects need lazy catch-up, and what is the
maximum elapsed interval that can be calculated safely in one step?

## 13. Facilities and recipe production

Facilities should use the same commodity and inventory system as the player.
Recipes define inputs, outputs, and duration. Production is limited by input
stock and output capacity, and should also support lazy time simulation.

A future hybrid mode may allow manual logistics by default with optional
auto-buy from the local market.

**Likely destination:** `F09` and `F09_I00`.

**Open question:** Which facility and recipe are enough to prove the loop
without building the entire production economy?

## 14. Warehouses and unified inventory movement

Warehouses, aircraft cargo, markets, and facilities should use one conceptual
inventory model. Cargo movement should be a transfer between locations rather
than a separate implementation for every pair.

Mass, volume, capacity, quantity, origin, and average cost should be available
where they are relevant.

**Likely destination:** `D02`, `F10`, and `SQL00`.

**Open question:** Which locations are valid inventory containers in v0, and
how should average cost change when batches are combined?

## 15. Airport economic profiles

Airport capability and economic profiles should derive local market behavior:
market size, wealth, industry, agriculture, tourism, remoteness, and logistics
capacity. Stable seeds can generate consistent behavior without storing every
derived value in the world database.

**Likely destination:** `F08_I00` and `D01`.

**Open question:** Which profile values should be stored from the world builder
and which should remain generated from a stable seed?

## 16. World events as modifiers

Events should modify existing market and simulation values instead of becoming
a second economic system. A shortage can increase medicine demand at an
airport for a duration; the normal market engine then responds.

**Likely destination:** `F11` and `F11_I00`.

**Open question:** Which event types provide meaningful gameplay before a full
mission or narrative system exists?

## 17. MSFS 2024 SimConnect integration

The game must connect to MSFS 2024 through SimConnect. This is a mandatory,
highest-importance integration feature. The first connector should sit behind
an interface so other simulators and games can be supported later through
separate adapters.

The feature is recorded in `F12_SIMCONNECT_FLIGHT_INTERFACE.md`. Detailed
telemetry mapping, reconnection, resume, and adapter capabilities remain open
for later refinement.

**Likely destination:** `F12` and a future `F12_I00`.

**Open question:** What minimum simulator data is required to accept a flight
completion safely?

## 18. MSFS EFB operational interface

The EFB is a separate client surface for operating the company from inside
MSFS. It should expose home, local and nearby markets, aircraft cargo,
warehouse access, current flight context, destination preview, and basic
company status without duplicating the desktop management application.

It depends on the normalized simulator boundary from F12 but should consume
normal game services rather than call SimConnect or mutate save state directly.

**Likely destination:** `F13` and a future `F13_I00`.

**Open question:** What is the smallest useful EFB command set for the first
playable version: market actions, cargo transfer, flight context, or all three?
