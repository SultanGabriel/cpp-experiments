# Database Structure and Approach

## Decision

Use two SQLite databases:

```text
world.db
Sultan_Logistics_01.db
```

`world.db` is game content and world definition. A named save database is the mutable state of one playthrough. This is the definition-versus-state boundary that the rest of the game should follow.

```text
world.db                         save.db
---------                         -------
What can exist?                   What happened?

Airports                         Company money
Airport profiles                  Current market state
Commodities                       Inventory
Recipes                           Facilities
Facility types                    Aircraft cargo
Base-game rules                   Trades and flights
                                  Events and settings
```

The save file is therefore a portable playthrough. Copying a save after it has been closed or checkpointed should copy the complete game state.

## Why this fits the mechanics

The mechanics note describes the airport as the main economic node and reduces most gameplay to inventory movement:

- a market is inventory with prices;
- a warehouse is inventory with storage;
- an aircraft is inventory that can move;
- a facility is inventory plus a recipe;
- a company owns these things and pays for transfers.

That model maps naturally to the two databases. Static definitions and seeded economic characteristics live in `world.db`; quantities, prices, ownership, and history live in the save.

The market should not be a random price table. Its current price is derived from stock, target stock, supply, demand, local modifiers, and later events. The save stores the current state and history needed to resume and display that simulation.

## `world.db`: game definitions

`world.db` may contain imported MSFS/Little Navmap/atools data, but it must not remain tied to the source schema. Importers should normalize source data into our stable game schema.

Initial and planned groups:

```text
world_metadata

airport
runway
parking
region

airport_profile
market_template

commodity
commodity_category

facility_type
recipe
recipe_input
recipe_output

world_region
```

Examples of data that belongs here:

- airport identity, coordinates, runway and parking facts;
- a stable game-world airport ID and region membership;
- commodity definitions, base prices, units, and volatility;
- seeded airport economic characteristics such as market size, industry, agriculture, wealth, and remoteness;
- facility and recipe definitions available in the game.

`airport_profile` is derived from imported data, but it is still world content. It describes the base economic potential of an airport, not the player's current stock there.

The import direction should be:

```text
MSFS / Little Navmap / atools source
              |
              v
       import/normalization step
              |
              v
          world.db
```

The application should consume the canonical `world.db` schema rather than querying the Little Navmap schema throughout the UI.

## Save databases: one complete playthrough

A save database can eventually contain:

```text
save_metadata

company
company_account

market_state
market_history

warehouse
warehouse_inventory

facility
facility_inventory

aircraft
aircraft_cargo

trade
transaction
flight
world_event
player_settings
```

These tables represent mutable state. For example, a commodity's base price belongs to `world.db`, while its current stock and current price at an airport belong to the save.

```text
world.db: commodity
medicine | base_price = 32 | volatility = 0.25

save.db: market_state
EDKA | medicine | stock = 284 | current_price = 36.42
```

The same rule applies to facilities: `facility_type` and recipes are definitions in the world; an owned facility, its level, active recipe, and inventory are save state.

## Stable references and versioning

Save rows must reference stable world identifiers. Prefer stable text IDs or stable game-world UUIDs over row numbers that can change during a world rebuild.

Examples:

```text
commodity_id     = medicine
facility_type_id = food_factory
airport_id       = stable airport game ID
```

Both databases need explicit metadata and migration/version policy.

`world_metadata` should include at least:

```text
schema_version
content_version
source_version
world_id
created_at
```

`save_metadata` should include at least:

```text
schema_version
game_version
world_content_version
save_name
created_at
last_played_at
simulation_time
world_seed
```

The save records which world content it was created against. World updates should either preserve stable IDs and remain compatible or provide an explicit migration path.

## Initialization and lazy simulation

Creating a new game should create a save from the selected world:

```text
world.db + new save request
              |
              v
          save.db
```

The save needs the selected `world_id`, content version, seed, and simulation time. Dynamic markets can be initialized lazily rather than materializing every airport and commodity immediately:

```text
player requests EDKA
        |
        v
market state missing?
        |
        v
generate from world profile + save seed
        |
        v
simulate elapsed time and persist state
```

When a market is requested after several hours, update it for the elapsed time using background supply and consumption, then recalculate price from scarcity. This supports many airports without updating every market every second.

## Application architecture

Database access should sit behind repositories and game services. UI screens should not write directly to SQLite tables.

The intended direction is:

```text
UI
  -> game service / command
  -> repositories
  -> world.db and save.db
```

Likely services are `MarketService`, `InventoryService`, `CompanyService`, `ProductionService`, `FlightService`, `FacilityService`, and `SimulationService`.

Player commands and world simulation should remain separate:

```text
Player commands: Buy, Sell, TransferCargo, BuildFacility
Simulation:      UpdateMarket, RunProduction, ApplyConsumption, ApplyEvent
```

Every important movement should eventually produce an accounting/audit record. A transaction can describe market buys and sells, cargo loads, warehouse transfers, factory input/output, construction, and upgrades. This supports debugging, accounting, recovery, and later charts.

## Current project transition

The current Little Navmap database experiment should become an importer/input source, not the game's long-term runtime schema.

The transition should be incremental:

1. Keep the existing source-data reader available for importing airport, runway, and parking data.
2. Add a world database writer that creates the canonical `world.db` tables.
3. Generate stable airport profiles and base-game definitions into `world.db`.
4. Add a save database creator for a new game.
5. Move market and player logic behind services that receive both world and save repositories.
6. Retire direct Little Navmap queries from gameplay/UI code once the importer is reliable.

The first POC intentionally does not implement all of this architecture. Its exact scope is defined in [V1_DATABASE_POC.md](V1_DATABASE_POC.md).

## Future extension points

This split leaves room for:

- multiple worlds using the same save-capable game;
- multiple saves per world;
- optional world/content mods layered onto base definitions;
- recipes, facilities, aircraft, flights, events, and progression;
- world-content migrations without rewriting save state.

Those are extension points, not requirements for the first POC. The important decision now is to keep definitions out of mutable save state and to make the airport/commodity IDs stable.
