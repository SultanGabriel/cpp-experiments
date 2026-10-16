# V1 Database POC

## Goal

Build the smallest useful vertical slice of the logistics game using two SQLite databases:

```text
world.db
Sultan_Logistics_01.db
```

The POC should prove that a player can start a save, inspect a market at an airport, trade a commodity, see inventory and money change, and reopen or copy the save without losing state.

The POC is deliberately limited to airports, commodities, market state, inventory, trades, and candle history. Facilities, recipes, aircraft, flights, and events remain planned extensions.

## World database: `world.db`

The first world contains:

- `world_metadata`;
- 20–50 imported or fixture airports;
- three commodities;
- one generated economic profile for each airport/commodity pair.

### Tables

```sql
CREATE TABLE world_metadata (
    id INTEGER PRIMARY KEY CHECK (id = 1),
    world_id TEXT NOT NULL,
    schema_version INTEGER NOT NULL,
    content_version TEXT NOT NULL,
    source_version TEXT,
    created_at INTEGER NOT NULL
);

CREATE TABLE airport (
    id TEXT PRIMARY KEY,
    ident TEXT NOT NULL,
    name TEXT,
    lat REAL NOT NULL,
    lon REAL NOT NULL
);

CREATE TABLE airport_profile (
    airport_id TEXT PRIMARY KEY,
    market_size REAL NOT NULL,
    cargo_score REAL NOT NULL,
    profile_seed INTEGER NOT NULL
);

CREATE TABLE commodity (
    id TEXT PRIMARY KEY,
    name TEXT NOT NULL,
    base_price REAL NOT NULL,
    volatility REAL NOT NULL
);

CREATE TABLE market_profile (
    airport_id TEXT NOT NULL,
    commodity_id TEXT NOT NULL,
    target_stock REAL NOT NULL,
    supply_rate REAL NOT NULL,
    demand_rate REAL NOT NULL,
    spread REAL NOT NULL,
    PRIMARY KEY (airport_id, commodity_id)
);
```

The POC may use fixture airports if the importer is not ready, but the runtime shape must match the canonical world schema. `market_profile` contains the static/generated rates used to initialize a save market; it does not contain the player's current stock or price.

Example commodities:

```text
food
machine_parts
medicine
```

## Save database: `Sultan_Logistics_01.db`

The save contains the mutable state for one playthrough.

### Tables

```sql
CREATE TABLE save_metadata (
    id INTEGER PRIMARY KEY CHECK (id = 1),
    save_name TEXT NOT NULL,
    world_id TEXT NOT NULL,
    world_seed INTEGER NOT NULL,
    simulation_time INTEGER NOT NULL
);

CREATE TABLE company (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    balance REAL NOT NULL
);

CREATE TABLE market_state (
    airport_id TEXT NOT NULL,
    commodity_id TEXT NOT NULL,
    stock REAL NOT NULL,
    target_stock REAL NOT NULL,
    supply_rate REAL NOT NULL,
    demand_rate REAL NOT NULL,
    current_price REAL NOT NULL,
    last_updated INTEGER NOT NULL,
    PRIMARY KEY (airport_id, commodity_id)
);

CREATE TABLE market_candle (
    airport_id TEXT NOT NULL,
    commodity_id TEXT NOT NULL,
    timestamp INTEGER NOT NULL,
    open REAL NOT NULL,
    high REAL NOT NULL,
    low REAL NOT NULL,
    close REAL NOT NULL,
    PRIMARY KEY (airport_id, commodity_id, timestamp)
);

CREATE TABLE inventory (
    company_id INTEGER NOT NULL,
    airport_id TEXT NOT NULL,
    commodity_id TEXT NOT NULL,
    quantity REAL NOT NULL,
    average_cost REAL NOT NULL,
    PRIMARY KEY (company_id, airport_id, commodity_id)
);

CREATE TABLE trade (
    id INTEGER PRIMARY KEY,
    timestamp INTEGER NOT NULL,
    company_id INTEGER NOT NULL,
    airport_id TEXT NOT NULL,
    commodity_id TEXT NOT NULL,
    side TEXT NOT NULL,
    quantity REAL NOT NULL,
    unit_price REAL NOT NULL,
    total_price REAL NOT NULL
);
```

The builder currently extends `airport_profile` with the normalized capability flags, role/class, component scores, `game_fit_score`, `game_fit_band`, and `game_fit_version` described in the airport profile memos. The POC market flow only needs `market_size`, `cargo_score`, and `profile_seed`; the remaining fields are available for authoring and later gameplay systems.

The two databases are separate, so the POC should validate referenced IDs in application/service code. Foreign keys can be added later if both databases are attached to the same SQLite connection, but that should not be a requirement for the initial implementation.

## POC behavior

### Create a save

1. Open `world.db` read-only.
2. Create `Sultan_Logistics_01.db`.
3. Insert one `save_metadata` row and one starting `company` row.
4. Store the selected `world_id`, a deterministic `world_seed`, and initial simulation time.

### Open a market

1. Resolve the airport and commodity in `world.db`.
2. Look for `(airport_id, commodity_id)` in `market_state`.
3. If missing, generate it from `airport_profile`, `commodity`, and `market_profile` and insert it into the save.
4. Simulate elapsed time since `last_updated` using supply and demand rates.
5. Calculate price from scarcity, for example:

```text
stock_ratio = stock / target_stock
price = base_price * scarcity_factor(stock_ratio)
```

6. Apply the buy/sell spread and persist the updated market state.

### Buy and sell

The trade operation must be a single service-level transaction:

```text
validate IDs and quantity
validate market stock or company balance
calculate effective price
change market stock
change company balance
change inventory quantity and average cost
insert trade row
update market candle
commit
```

The first POC can use a simple depth rule, but a large purchase should not receive exactly the same price as a tiny purchase. The market should also have a spread so an immediate buy/sell loop cannot create money.

### Candle history

Each completed market update or trade may update the current time bucket in `market_candle`. The POC only needs enough history for the reusable chart component to display open, high, low, and close values. Volume is not required in this first schema; it can be added when trade aggregation is introduced.

## Acceptance criteria

The v1 POC is complete when it can:

- create a new save against a selected `world.db`;
- list airports and commodities from the world database;
- lazily create a market state for an airport/commodity pair;
- advance market state based on elapsed simulation time;
- show a scarcity-based current price and buy/sell spread;
- buy and sell while updating company balance, market stock, inventory, and `trade`;
- persist candlestick history;
- close and reopen the save with the same state;
- copy the closed save database and open the copy as an independent save.

## Explicitly out of scope for v1

Do not add these tables or systems to the first POC unless the basic loop requires them:

```text
runway / parking import beyond what is needed for airport identity
warehouse
facility
facility_inventory
recipe / recipe_input / recipe_output
aircraft / aircraft_cargo
flight validation
world events
company ledger
multi-company play
world mods
```

Those belong to the larger architecture and can be added without changing the central rule: world definitions stay in `world.db`, while player state and history stay in the save database.
