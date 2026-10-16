# Goods market simulation

Status: Provisional
Priority: Core
Type: Feature
Tags: goods-market, market-simulation, commodities, candles, volume, sxfs

## Purpose

Make local goods markets one of the main game mechanics. The player studies
changing markets, moves goods between locations, and makes decisions from
price, stock, demand, and volume information.

The system should feel like a small stock market from the player's perspective,
while remaining a physical goods simulation underneath. The player buys,
transports, stores, produces, and sells real commodities rather than trading
abstract financial instruments.

~~~text
airport + commodity
        ↓
   goods market
        ↓
price, stock, supply, demand, volume, history
        ↓
buying, selling, cargo movement, production, events
~~~

## Time model

The authoritative time model is defined in `D01_SIMULATION_TIME_MODEL.md`.
Markets use simulation days for all gameplay decisions. System UTC timestamps
record when saves, days, orders, executions, and market operations were created
or processed. The UI may show both values together, such as `Day 4 23:30`.

A new save starts on day 1. Each new game session may advance exactly one
controlled day, regardless of how long the player was away. The first daily
step processes day 1, records its execution, and advances the active simulation
to day 2.

The goods market runs at hourly resolution inside each simulated day. A daily
step therefore processes 24 hourly market periods with the current build
configuration.

## Build-time market configuration

These values are build-time configuration, not player settings:

~~~text
SX_MARKET_CANDLE_INTERVAL_HOURS = 1
SX_MARKET_HISTORY_DAYS           = 7
~~~

The initial configuration produces up to 168 hourly candles per market. The
values may change between builds for testing or balancing, but saves should
not let players change them at runtime.

### save_metadata additions

~~~text
simulation_day
last_day_executed_at_utc
~~~

### simulation_day

~~~text
day_number
created_at_utc
started_at_utc
completed_at_utc
trigger
status                   -- active, processing, completed, failed
~~~

Daily progression, the simulation_day row, and updated save metadata must
commit atomically so a crash cannot execute one day twice or advance the clock
without recording it.

## World database

The world database defines what a market is like. It does not contain current
player-world prices or stock.

### commodity

~~~text
id
name
base_price_minor
unit_name
~~~

### market_template

~~~text
id
commodity_id
default_target_stock
default_supply_per_day
default_consumption_per_day
normal_volume_quantity
volatility
spread_bps
liquidity_factor
~~~

### airport_profile

~~~text
airport_id
market_size
industrial_score
agricultural_score
remoteness
logistics_score
~~~

These values provide initial conditions and modifiers for a local market.

## Save database

### market_state

One row represents one airport and commodity market.

~~~text
airport_id
commodity_id

current_price_minor
stock_quantity
target_stock_quantity

supply_per_day
consumption_per_day
normal_volume_quantity
liquidity_quantity

last_simulated_day
last_simulated_hour
price_seed
created_at
updated_at
~~~

Primary key:

~~~text
(airport_id, commodity_id)
~~~

This is the current market projection, not a history table. A quote is derived
from current_price_minor and the configured spread:

~~~text
bid = current price - spread
ask = current price + spread
~~~

### market_candle

V0 uses one candle per simulated market hour. The existing candlestick and
volume chart components can use the simulation day and hour on the horizontal
axis.

~~~text
airport_id
commodity_id
day_number
simulation_hour

open_price_minor
high_price_minor
low_price_minor
close_price_minor

volume_quantity
player_buy_volume
player_sell_volume
background_volume
trade_count
~~~

Primary key:

~~~text
(airport_id, commodity_id, day_number, simulation_hour)
~~~

volume_quantity measures activity. The separate buy and sell fields show
direction without confusing total activity with price movement.

### market_order

This records the player's request. V0 executes market orders immediately;
the table leaves room for limit orders later.

~~~text
id
company_id
airport_id
commodity_id
side                     -- buy or sell
order_type               -- market in v0, limit later
requested_quantity
requested_limit_minor    -- nullable
status                   -- executed, partial, rejected, cancelled
simulation_day
simulation_hour
submitted_at_utc
~~~

### market_execution

This records the actual result. One order can have multiple executions later.

~~~text
id
market_order_id
executed_quantity
executed_unit_price_minor
gross_value_minor
simulation_day
simulation_hour
executed_at_utc
financial_operation_id
~~~

### inventory

Goods remain location-aware.

~~~text
company_id
airport_id
commodity_id
quantity
average_cost_minor
~~~

Goods bought at one airport remain there until a flight or other logistics
operation moves them.

## Price movement

The core distinction is:

~~~text
volume measures activity
net flow determines direction
~~~

For example:

~~~text
600 units bought
400 units sold
----------------
200 units net buying pressure
~~~

This should generally push price upward. Equal buying and selling can produce
high volume with little directional movement.

A simple pressure model can use:

~~~text
stock_pressure =
    (target_stock - current_stock) / target_stock

net_demand =
    background_consumption
  + player_buy_quantity
  - background_supply
  - player_sell_quantity

flow_pressure = net_demand / liquidity_quantity

market_pressure =
    stock_pressure
  + flow_pressure
  + local_supply_demand_modifier
~~~

The next price can then be calculated as:

~~~text
next_price = current_price
           × exp(price_sensitivity × market_pressure + bounded_noise)
~~~

The formula is intentionally tunable. The required behavior is more important
than the exact mathematics:

- low stock makes buying more expensive;
- high stock makes selling less profitable;
- buying reduces market stock;
- selling increases market stock;
- net buying pressure raises price;
- net selling pressure lowers price;
- high volume without directional imbalance does not automatically create a
  trend;
- daily price movement is bounded so one order cannot destroy the market.

Immediate execution impact and persistent market movement are separate:

~~~text
execution price = current quote + spread + order-size impact
market movement  = stock change + net flow + daily simulation
~~~

A large order can therefore receive a worse price without permanently moving
the whole market by an unrealistic amount.

Money is stored as integer minor units. Price calculations may use decimal
math internally and round only when values are persisted.

## Hourly market simulation

The daily step should be deterministic from save state, world definitions,
market seed, day number, and hourly market position.

For each market and each missing hourly bucket:

~~~text
1. Read the previous market state.
2. Apply hourly supply and consumption.
3. Generate bounded background activity.
4. Apply airport and commodity modifiers.
5. Calculate stock and flow pressure.
6. Calculate the hour's open, high, low, and close.
7. Store the hourly candle and volume.
8. Update market_state's last simulated day and hour.
~~~

Markets should be simulated lazily. The global save clock can advance by one
day without loading every market into memory. When a market is opened, its last
simulated day and hour are caught up to the current save day and missing hourly
candles are generated.

After each market update, candles older than the configured history window are
deleted. At the initial one-hour and seven-day settings, this retains at most
168 candles per market.

Background production and consumption change physical stock. Background volume
represents simulated market activity and is kept distinct from player orders
so the chart remains active without creating fake player transactions.

## Buying process

~~~text
1. Advance the save session by its permitted daily step if required.
2. Catch the selected market up to the current simulation day.
3. Validate commodity, airport, stock, and quantity.
4. Calculate the ask price and order-size impact.
5. Validate company cash.
6. Create market_order.
7. Create market_execution.
8. Reduce market stock.
9. Add goods to location-aware inventory.
10. Update the current hour's candle and market state.
11. Create financial_operation and categorized ledger entries.
12. Commit all changes atomically.
~~~

The purchase category is trade.purchase, but the market operation is the
larger gameplay concept.

## Selling process

~~~text
1. Catch the selected market up to the current simulation day.
2. Validate company inventory at that airport.
3. Calculate the bid price and order-size impact.
4. Create market_order.
5. Create market_execution.
6. Remove goods from inventory.
7. Increase market stock.
8. Update the current hour's candle and market state.
9. Create financial_operation and categorized ledger entries.
10. Commit all changes atomically.
~~~

The sale category is trade.sale. The player cannot sell goods they do not
possess at that location.

## Financial integration

Player-owned money changes create a financial_operation. Background market
simulation does not create financial ledger entries.

Every market execution stores its airport and commodity through its order and
links to the resulting financial_operation. Finance history can therefore
show the market context directly: buy or sell side, quantity, unit price, total
value, airport, commodity, and simulation day.

Example purchase:

~~~text
financial_operation
  type: market_purchase
  reference: market_execution 1842
  description: Purchased medicine at EDKA
  simulation_day: 4

ledger transaction
  category: trade.purchase
  operating_cash: -1,200
  system bucket: +1,200
~~~

Example sale:

~~~text
financial_operation
  type: market_sale
  reference: market_execution 1843
  description: Sold medicine at LOWW
  simulation_day: 7

ledger transaction
  category: trade.sale
  operating_cash: +1,480
  system bucket: -1,480
~~~

Market state, inventory, order execution, and financial effects must commit in
one save-database transaction. A failed trade must not leave only the cash,
inventory, or market stock changed.

## Player loop

~~~text
observe a market
→ study hourly candles and volume
→ identify scarcity or oversupply
→ buy goods
→ transport them
→ sell at another market
→ influence both markets through stock and volume
→ reinvest into larger opportunities
~~~

The market is the mechanic. Buying and selling are interaction layers on top
of the simulation.

## Later expansion

- shorter or longer chart timeframes;
- limit orders and order books;
- partial fills and deeper liquidity;
- production facilities and recipes;
- world events that modify supply or demand;
- contracts and guaranteed delivery demand;
- market speculation tools and alerts;
- richer freight and warehouse logistics;
- multiplayer or background market participants.

## Boundaries

This feature owns market state, price formation, hourly market simulation,
market history, and player market interaction. It does not own flight tracking,
long-distance cargo movement, production, finance rules, or world event rules.
Those systems provide inputs or react to market events through their own
services.

## Open questions

- Which commodities and airport market templates prove the loop first?
- Should a daily step occur automatically on session start or require an
  explicit player confirmation?
- How much stock and volume should be visible to the player?
- Which price movement cap feels believable without becoming frustrating?
- Should background volume be fully deterministic for debugging and replays?

## Weight

~~~text
Gameplay impact:   Very High
Player visibility: Very High
Effort:            High
Risk:              High
Priority:          Core
~~~
