
#sx #sxfs #ideas
I would build the game around a small number of **stable domain objects**. The important point is that the market is not a set of random prices. It is the result of stock, demand, production, consumption, and transport.

## 1. Core domain model

At minimum, I would have these main objects:

| Object | Purpose |
| --- | --- |
| `Airport` | Economic location |
| `Commodity` | A tradable good |
| `Market` | Market state at one airport |
| `MarketStock` | Stock and price state for one commodity at one airport |
| `Company` | Player company |
| `Warehouse` | Player storage at one airport |
| `Facility` | Factory, mill, refinery, etc. |
| `Recipe` | Input/output definition for a facility |
| `FacilityInventory` | Input and output stock of a facility |
| `Aircraft` | Company aircraft |
| `AircraftCargo` | Current cargo |
| `Transaction` | Every buy, sell, production, or transfer event |
| `Flight` | A validated MSFS transport leg |
| `WorldEvent` | Optional shortage, boom, disaster, etc. |

The important relation is:

```
Airport
 ├─ Market
 │   ├─ Food
 │   ├─ Steel
 │   ├─ Medicine
 │   └─ ...
 │
 ├─ Warehouses
 │
 └─ Facilities
     ├─ Mill
     ├─ Factory
     └─ Refinery
```

The airport is the main economic node.

---

# 2. Database structure

I would keep the database simple at first.

## `airports`

```
id
icao
name
latitude
longitude
region
size_class
economic_seed
```

We do not need to save every generated property.

The `economic_seed` can produce stable base characteristics.

For example:

```
EDKA
seed = 839142
```

The seed can determine:

```
local demand bias
industry bias
agriculture bias
wealth
base market size
```

This helps us avoid a huge static data set.

---

## `commodities`

```
id
name
category
base_price
mass_unit
volume_per_unit
volatility
consumption_class
```

Example:

```
medicine
Medicine
high_value
28.00
kg
0.0025 m³/kg
0.35
medical
```

A commodity definition should be mostly static.

---

# 3. The important table: `market_stock`

This is where most of the economy lives.

```
airport_id
commodity_id

quantity
target_quantity

base_price
current_price

background_supply_rate
background_consumption_rate

local_supply_modifier
local_demand_modifier

last_updated
```

Example:

```
airport: EDKA
commodity: medicine

quantity:              180 kg
target_quantity:       600 kg

base_price:            28 €/kg
current_price:         36 €/kg

background_supply:     15 kg/hour
background_consumption: 22 kg/hour
```

That alone gives us a usable market.

---

# 4. Do not calculate the price randomly

The price should come from **scarcity**.

A simple first model:

```
stock_ratio =
quantity / target_quantity
```

Then:

```
stock_ratio = 1.0
→ normal price

stock_ratio = 0.5
→ expensive

stock_ratio = 2.0
→ cheap
```

Conceptually:

```
current_price =
base_price
× scarcity_factor
× local_modifier
× event_modifier
```

For example:

```
Base medicine price      €28

Low stock modifier       × 1.22
Remote airport modifier  × 1.10

Result                    €37.58
```

You do not need a realistic market formula.

You need a formula which is:

```
stable
predictable
hard to exploit
easy to tune
```

---

# 5. Buy and sell prices must be different

Each market should have a spread.

For example:

```
market value = €20.00

player buys = €21.00
player sells = €19.00
```

This prevents:

```
buy
sell
buy
sell
```

from creating money.

The spread can also depend on market size.

Large cargo hub:

```
spread 3%
```

Tiny rural airport:

```
spread 10%
```

That gives larger airports a natural advantage for trading.

---

# 6. Market depth matters

This is one of the most important parts.

Do not let the player buy:

```
10 kg
```

and:

```
50,000 kg
```

at the same price.

When the player buys, stock decreases.

That should increase the effective price.

Example:

```
Medicine stock: 500 kg

first 100 kg:
€28/kg

next 100 kg:
€29/kg

next 100 kg:
€31/kg
```

Internally, we can calculate this in chunks or with an average price function.

That prevents large aircraft from destroying the balance.

It also makes small aircraft useful.

---

# 7. The market simulation itself can be very simple

Every market update:

```
quantity += background_supply
quantity -= background_consumption
quantity += player/factory production
quantity -= player/factory consumption
```

Then recalculate price.

Something like:

```
updateMarket(airport, dt)
{
    for commodity in airport.market:
        stock += supplyRate * dt;
        stock -= consumptionRate * dt;

        stock = max(stock, 0);

        price = calculatePrice(stock);
}
```

That is enough for V1.

---

# 8. Do not run every airport every second

This would be wasteful.

Instead use **lazy simulation**.

Suppose:

```
EDKA last updated:
12:00

current time:
18:00
```

When EDKA is requested:

```
elapsed = 6 hours
```

Then simulate six hours in one calculation.

```
stock += rate × 6
```

This means you can support thousands of airports without a permanent simulation loop.

For more complex systems, you can later process them in larger simulation ticks.

---

# 9. Background economy

The world must work without the player.

For each market:

```
background_supply_rate
background_consumption_rate
```

Example:

```
EDKA Food

NPC supply:
120 kg/h

Local consumption:
135 kg/h
```

So normally it slowly moves toward shortage.

But there should also be equilibrium pressure.

Otherwise everything eventually becomes:

```
stock = 0
```

or:

```
stock = infinity
```

One way is to make background supply react slowly to price.

For example:

```
high price
→ background supply increases

low price
→ background supply decreases
```

This creates a soft equilibrium.

The player can still disturb it.

---

# 10. Player facilities integrate directly into the market

This is where our Transport Fever idea enters.

Suppose the player builds:

```
Steel Factory
```

Recipe:

```
100 Iron Ore
40 Coal
↓
80 Steel
```

The factory does not need its own separate economic universe.

It simply has inventory.

```
facility_inventory

facility_id
commodity_id
quantity
```

Example:

```
Iron Ore    1400 kg
Coal         600 kg
Steel        320 kg
```

The production engine processes it.

---

# 11. Recipe structure

I would use three tables.

```
recipes
recipe_inputs
recipe_outputs
```

For example:

```
recipe:
steel_basic

duration:
1 hour
```

Inputs:

```
iron_ore   100
coal        40
```

Outputs:

```
steel       80
```

Then a facility points to one active recipe.

---

# 12. Facility state

Something like:

```
facilities

id
company_id
airport_id
facility_type
level
active_recipe_id
last_updated
status
```

Then:

```
facility_inventory
```

holds the stock.

Production can also use lazy time simulation.

Example:

```
last updated:
12:00

current:
18:00

recipe cycle:
1 hour

possible cycles:
6
```

But actual cycles are limited by input stock and output storage.

---

# 13. Facilities should affect the local market

This is important.

Suppose your factory needs:

```
500 kg steel/hour
```

Then local steel demand should increase.

There are two ways to do this.

### Direct market integration

The factory automatically buys from the local market.

Simple.

```
market steel
↓
factory
```

### Manual logistics

The factory only consumes its own inventory.

The player must:

```
buy steel
↓
store it
↓
transfer it to factory
```

I would use a hybrid.

Player-owned factories should normally use their own inventory.

But they can have an optional:

```
Auto-buy from local market
```

setting later.

That gives control without too much work.

---

# 14. Warehouses

A warehouse is simpler than a factory.

```
warehouses

id
company_id
airport_id
capacity_mass
capacity_volume
level
```

Then:

```
warehouse_inventory

warehouse_id
commodity_id
quantity
average_cost
```

`average_cost` is useful.

If the player buys:

```
100 kg @ €10
100 kg @ €14
```

the inventory becomes:

```
200 kg
average cost = €12
```

This lets us calculate real profit later.

---

# 15. Aircraft cargo

Aircraft cargo should use the same commodity system.

```
aircraft_cargo

aircraft_id
commodity_id
quantity
average_cost
origin_airport
loaded_at
```

Then moving goods is just inventory transfer:

```
Market
↓
Aircraft

Aircraft
↓
Warehouse

Warehouse
↓
Factory

Factory
↓
Warehouse

Warehouse
↓
Aircraft

Aircraft
↓
Market
```

This is a very clean model.

---

# 16. Treat every movement as a transaction

Do not only change numbers.

Write a transaction.

```
transactions

id
timestamp
company_id
type

source_type
source_id

destination_type
destination_id

commodity_id
quantity
unit_price
total_value
```

Types could be:

```
market_buy
market_sell
warehouse_transfer
factory_input
factory_output
cargo_load
cargo_unload
construction
facility_upgrade
```

This gives us:

- accounting
- debugging
- audit history
- profit calculation
- charts
- save recovery

It is worth doing from the start.

---

# 17. Use a service layer, not database logic everywhere

I would have logic like:

```
MarketService
InventoryService
ProductionService
CompanyService
FlightService
FacilityService
SimulationService
```

Example:

```
MarketService.Buy(...)
```

does:

```
validate airport
validate player location
validate market stock
validate company money
validate aircraft capacity

calculate effective price

remove market stock
add aircraft cargo
remove company cash

write transaction

recalculate market
```

The EFB never touches tables directly.

---

# 18. Separate command logic from simulation logic

There are two classes of actions.

### Player commands

```
BuyCommodity
SellCommodity
TransferCargo
BuildFacility
SelectRecipe
UpgradeWarehouse
```

### World simulation

```
UpdateMarket
RunProduction
ApplyConsumption
ApplyBackgroundSupply
ExpireEvent
```

Keep these separate.

This will make the system much easier to reason about.

---

# 19. World initialization

When a player starts a new world:

```
create company
generate airport economic profiles
create initial market state
create initial commodity stocks
create background supply/consumption rates
set world time
```

But I would not generate all airports at once.

Generate them when first needed.

Example:

```
player visits EDKA
↓
EDKA does not exist in DB
↓
generate from seed
↓
save EDKA
```

This scales much better.

---

# 20. Market generation

Each airport gets a profile.

Example:

```
economic_profile

market_size
wealth
industry
agriculture
tourism
remoteness
logistics
```

Then commodity behavior derives from it.

Example:

```
high agriculture
→ grain supply ↑
→ food raw material supply ↑

high wealth
→ luxury demand ↑
→ electronics demand ↑

high industry
→ steel demand ↑
→ machinery supply ↑
```

This means markets feel different without manually defining each airport.

---

# 21. Airport size can affect market capacity

Small airfield:

```
target medicine stock: 100 kg
target steel stock: 300 kg
```

Major airport:

```
medicine: 20,000 kg
steel: 100,000 kg
```

So a 737 cannot exploit a tiny airfield in the same way as a Caravan.

This naturally keeps aircraft classes useful.

---

# 22. Events can be a modifier layer

Do not make events a separate economic system.

An event can simply change existing values.

Example:

```
event:
Regional Hospital Shortage

airport:
EDKA

commodity:
medicine

demand_modifier:
2.2

duration:
12 hours
```

The market engine then already knows what to do.

No special mission code is needed.

---

# 23. Company money

Do not store only:

```
company.balance
```

Also keep an accounting ledger.

Something like:

```
company_ledger

company_id
timestamp
category
amount
reference_id
```

Examples:

```
cargo_purchase    -€4,200
cargo_sale        +€6,100
factory_build     -€80,000
warehouse_upgrade -€20,000
```

Then finance screens become easy later.

---

# 24. Game loop

At a high level:

```
MSFS state changes
       │
       ▼
FlightService
       │
       ▼
player reaches airport
       │
       ▼
SimulationService
       │
       ├─ update local market
       ├─ update facilities
       └─ update events
       │
       ▼
EFB requests state
       │
       ▼
Game services
       │
       ▼
DTO / JSON
       │
       ▼
EFB UI
```

Trading:

```
EFB Buy
   │
   ▼
GameHost
   │
   ▼
MarketService
   │
   ├─ validate
   ├─ calculate price
   ├─ transfer stock
   ├─ charge company
   └─ record transaction
```

---

# 25. I would keep V1 database roughly this size

```
airports
commodities

markets
market_stock

companies
company_ledger

warehouses
warehouse_inventory

facilities
facility_inventory

recipes
recipe_inputs
recipe_outputs

aircraft
aircraft_cargo

flights
transactions

world_state
world_events
```

That is enough for the complete core game we have discussed.

It is not too large, but it does not paint us into a corner.

---

# The central architecture

The most important relation is this:

```
                  WORLD SIMULATION
                         │
            ┌────────────┼────────────┐
            │            │            │
         Supply      Consumption   Production
            │            │            │
            └────────────┼────────────┘
                         ▼
                       MARKET
                         │
                price + inventory
                         │
           ┌─────────────┼─────────────┐
           │             │             │
        Aircraft      Warehouse     Factory
           │             │             │
           └─────────────┼─────────────┘
                         │
                       PLAYER
```

I would design almost everything around **inventory movement**.

That is the useful simplification:

> A market is inventory with prices.
> A warehouse is inventory with storage.
> An aircraft is inventory that can move.
> A factory is inventory plus a recipe.
> A company owns these things and pays for transfers.

Once that model is correct, most of the game becomes much easier to implement.
