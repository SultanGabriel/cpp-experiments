# Memo 00: Airport Capability Layer

## Intent

Expand the airport data imported from Little Navmap into a compact, game-facing capability layer.

This is not a second copy of the Little Navmap schema. The purpose is to preserve useful facts about the world and derive a small set of stable values that future gameplay can use without understanding every source table.

The result should make airports feel meaningfully different while keeping `world.db` understandable, portable, and easy to migrate.

## Simplification rule

Keep three kinds of information:

1. Identity and location facts that identify the airport.
2. Small capability summaries that are useful for gameplay or UI.
3. Derived profile values that describe the airport's role and potential.

Defer detailed navigation geometry, individual procedures, every radio frequency, and source-specific records until a real feature needs them.

The import flow is:

```text
Little Navmap source
        |
        v
  normalization/import
        |
        v
world.db airport data + airport_profile
```

The game should consume the normalized `world.db` representation, not query the Little Navmap schema during normal gameplay.

## Recommended world representation

### `airport`: canonical identity and compact facts

Keep one canonical row per game airport with:

```text
id                       stable game airport ID
source_airport_id        original LNM airport_id for traceability
ident                    source ident
icao / iata / faa        available codes
name / city / state      display identity when available
country / region         source geographic values
lat / lon / altitude_ft  location

is_closed
is_military
is_addon
lnm_rating
has_avgas
has_jetfuel
has_tower_object
has_atis / has_awos / has_asos / has_unicom
communication_count

runway_count
hard_runway_count
soft_runway_count
water_runway_count
longest_runway_length_ft
longest_runway_width_ft
longest_runway_heading_deg
longest_runway_surface
runway_light_count
runway_end_closed_count
runway_end_vasi_count
runway_end_als_count
runway_end_ils_count

parking_gate_count
parking_ramp_count
parking_cargo_count
jetway_count
helipad_count
apron_count
taxi_path_count
approach_count
ils_count
start_count
military_cargo_parking_count
military_combat_parking_count
is_3d
```

Most of these values already exist as denormalized fields in the LNM `airport` table. Keeping the aggregates here gives the game fast filtering and avoids loading child tables for ordinary airport screens.

### `airport_profile`: game-facing interpretation

Add only values that are derived from the source facts or from deterministic world-generation rules:

```text
airport_id
airport_role             hub, regional, cargo, GA, military, remote, helicopter
airport_class            small, medium, large, major
market_size
cargo_score
infrastructure_score
instrument_score
access_score
remote_score
largest_aircraft_class
has_hard_runway
has_instrument_approach
has_ils
profile_seed
```

These fields are the useful abstraction for gameplay. For example, a cargo contract can ask for a minimum `cargo_score`, while an aircraft restriction can use `largest_aircraft_class`. Gameplay does not need to know how many taxiway segments Little Navmap counted to make that decision.

## How to simplify each source area

### Runways

For the first useful layer, keep the longest-runway facts and aggregate counts on `airport`. Add a separate `runway` table only when the game needs runway-specific behavior such as choosing a runway, checking directional limitations, or displaying runway details.

If that table is added later, keep it compact:

```text
airport_id
source_runway_id
name
length_ft
width_ft
surface
heading
lighting_class
has_ils
primary_end_name
secondary_end_name
```

Do not import approach legs or runway geometry for the initial capability layer.

### Parking

Store counts for gates, general-aviation ramps, cargo ramps, and jetways. These are immediately useful as capacity signals.

Do not store airline-code strings yet. They become valuable only when airline contracts, scheduled traffic, or airline-specific cargo are implemented.

### Aprons and taxi paths

Keep only the counts and turn them into `infrastructure_score`. The individual apron and taxi geometries are visual/navigation data, not required for the economic game.

### Helipads

Keep `helipad_count` now. Add a `helipad` table only when helicopter operations need exact pad size, heading, surface, or availability.

### Communications

Keep capability flags rather than every frequency:

```text
has_tower
has_atis
has_awos_or_asos
has_unicom
communication_count
```

The actual frequencies can remain in the source database until the flight UI needs them. A game airport can already feel more developed or remote from these flags.

### Approaches, runway ends, and ILS

Store summary capabilities:

```text
approach_count
ils_count
has_instrument_approach
has_precision_approach
has_vertical_guidance
```

Use these to derive `instrument_score` and classify airports as visual, basic IFR, advanced IFR, or premium IFR.
The current importer uses LNM VASI data for the vertical-guidance flag; detailed RNP interpretation remains deferred.

Do not import `approach_leg` and `transition_leg` into the canonical world schema until the game actually validates or displays procedures.

## Immersive functionality this enables

This compact layer can support:

- different airport roles and regional identities;
- aircraft-size and runway-surface restrictions;
- cargo contracts that prefer airports with real cargo infrastructure;
- market capacity based on airport scale rather than arbitrary values;
- better facility construction costs;
- fuel availability and operating limitations;
- remote-airport bonuses and penalties;
- instrument-rated or specialist flight contracts;
- airport detail pages that feel informative without exposing raw source complexity;
- deterministic world generation from stable airport characteristics and seeds.

For example, a large airport with cargo ramps, jetways, long hard runways, fuel, tower service, and ILS can naturally become a major logistics hub. A small airport with one short soft runway, no tower, and a few GA parking spots can become a remote feeder location without requiring a custom hand-authored record.

## Explicitly deferred

Do not add these to the first capability-layer version:

```text
individual COM frequency records
apron geometry
taxi-path geometry
approach legs and transitions
full navaid and airway duplication
airline-code interpretation
scenery/BGL path details as gameplay data
raw LNM child tables copied one-for-one
```

They can remain available through the importer or source database and be promoted later when a feature has a clear use for them.

## Design boundary

`airport` stores stable world facts.

`airport_profile` stores derived game meaning.

The save database stores what the player changes at that airport: discovered status, owned facilities, inventory, market state, fees, traffic, and events.

This keeps the world rich enough to feel grounded while preventing static navigation data from leaking into mutable gameplay state.
