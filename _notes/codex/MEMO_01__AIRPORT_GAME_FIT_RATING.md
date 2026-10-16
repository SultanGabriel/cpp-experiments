# Memo 01: Airport Game-Fit Rating

## Intent

Little Navmap provides enough airport infrastructure data to make a useful first-pass judgement about how suitable an airport is for inclusion in our logistics game.

This memo defines a derived game rating. It is not a real-world airport ranking and must not replace Little Navmap's source rating.

The rating answers:

> How useful and interesting is this airport likely to be as a location in our game world?

It should support world-generation review, airport filtering, authoring decisions, and later procedural content generation.

## Two ratings, two meanings

Little Navmap already provides `airport.rating`, described as a source quality/infrastructure rating from 0 to 5. Preserve it as `lnm_rating`.

Our generated value is separate:

```text
game_fit_score       integer from 0 to 100
game_fit_band        human-readable classification
game_fit_version     version of the scoring formula
```

The source rating describes what Little Navmap knows about the airport. The game-fit score describes how well that airport supports our gameplay.

An airport can therefore have:

```text
lnm_rating     = 2
game_fit_score = 78
```

A remote airport may have limited infrastructure but still be an excellent early-game or specialist logistics location.

## Source information available

The current LNM database contains useful airport-related tables beyond the main `airport` row:

```text
airport       identity, coordinates, flags, aggregates, runway summary
runway        runway dimensions, surface, heading, lighting
runway_end    runway-end capabilities and approach-light information
parking       gates, ramps, cargo parking, jetways
approach      instrument procedures and approach counts
ils           ILS and related precision-navigation facilities
helipad       helicopter infrastructure
com           communication facilities
taxi_path     taxiway infrastructure and geometry
start         airport start positions
```

The importer should use these tables to enrich the canonical world record, but should not copy every source row into `world.db` merely because it exists.

The bundled source also has incomplete display metadata: `name`, `ident`, and `region` are populated while `icao`, `city`, and `country` are mostly empty. The score must not depend on optional display fields being present.

## Proposed score inputs

The score should be deterministic and derived from facts that are already available or can be cheaply aggregated.

### Identity and validity

Positive signals:

```text
valid coordinates
usable ident
display name
open airport
```

Closed airports should normally receive a score of zero or be marked unavailable. Missing city or country data should reduce completeness only slightly, not eliminate an otherwise useful airport.

### Operational access

Useful signals include:

```text
longest runway length and width
hard/soft/water runway mix
runway lighting
fuel availability
tower or communication facilities
instrument approaches
ILS or precision-approach facilities
```

These indicate which aircraft and contract types can plausibly use the airport.

### Logistics potential

This is especially important for our game:

```text
cargo parking
general-aviation ramps
gates
jetways
aprons
taxi paths
number of starts or parking positions
```

Cargo parking should contribute more to logistics suitability than passenger gates. Jetways can increase commercial potential but should not be required for a cargo or regional location.

### Distinctiveness and variety

The score should retain room for airports that are interesting because they are different:

```text
military status
helipad availability
remote or sparse infrastructure
soft or water runway access
unusual runway configuration
addon/scenery status
```

These should generally become tags or score modifiers, not automatic exclusions. A military airport may be unsuitable for ordinary civilian contracts but valuable for a specialist scenario.

## Initial scoring model

Use a transparent weighted score rather than an opaque machine-learning value:

```text
game_fit_score = clamp(
    access_score * 0.20
  + logistics_score * 0.30
  + infrastructure_score * 0.20
  + flight_capability_score * 0.15
  + distinctiveness_score * 0.10
  + data_completeness_score * 0.05,
  0,
  100
)
```

Each component should first be normalized to 0–100. Counts should use diminishing returns so very large airports do not dominate every category. For example:

```text
normalized_cargo = min(100, cargo_parking_count / 10 * 100)
normalized_runway = min(100, longest_runway_length_ft / 8000 * 100)
```

The constants are content-tuning values, not permanent truths. They should live in one scoring service or configuration structure and be versioned.

The formula should be easy to inspect and adjust. We should be able to explain why an airport scored 84 instead of merely observing that it did.

## Suggested score bands

```text
90–100   Major logistics hub
75–89    Strong game location
55–74    Viable regional location
30–54    Specialist or remote location
1–29     Low-priority / flavour location
0        Closed or unusable
```

The bands are for authoring and UI language. They should not prevent the game from including a low-scoring airport when a scenario or world seed wants it.

## World database representation

The derived values belong in `airport_profile`, not the save database:

```text
airport_id
lnm_rating
game_fit_score
game_fit_band
game_fit_version
airport_role
airport_class
market_size
cargo_score
infrastructure_score
instrument_score
access_score
remote_score
profile_seed
```

The component scores are useful for explanations and future filtering. The final score is useful for quick sorting and authoring.

## Airport explorer presentation

The airport explorer should eventually add this as the second visible column:

```text
Include | Game fit | Ident | ICAO | City | Country / region | ...
```

The cell should show both a number and a short band, for example `84 · Strong`.

The column must support global SQLite sorting, like the other airport columns. The score must therefore be calculated in a queryable staging/profile layer or calculated and persisted before the explorer queries `world.db`.

The score should also be available as filters:

```text
minimum game-fit score
game-fit band
```

## Determinism and versioning

The score must not be random. The same source data and scoring version should produce the same result.

`profile_seed` may later add controlled variety to generated market or gameplay details, but it must not make the suitability score unstable.

When the formula changes, increment `game_fit_version` and regenerate the derived profiles. Record the version in `world_metadata` or `airport_profile`.

## Cleanup-first implementation order

This memo is intentionally a later implementation target. Cleanup should happen first:

1. Normalize database/repository naming and source-path handling.
2. Separate source facts from derived game fields.
3. Make airport filters and global sorting reliable.
4. Add field fallbacks for incomplete ICAO, city, and country metadata.
5. Add compact surface definitions and display descriptions.
6. Add child-table aggregation for runway, parking, approach, ILS, helipad, COM, and taxiway facts.
7. Implement the versioned game-fit scoring service.
8. Persist the score into `world.db` and expose it as the second explorer column.

The rating should enhance authoring and immersion without becoming a hidden gate. It is a recommendation and classification tool, not a judgement that decides which airports are allowed to exist.

## Cleanup pass completed before scoring

The importer now preserves the LNM source airport ID, keeps the source rating separately as `lnm_rating`, and carries the compact runway, parking, communications, approach, ILS, helipad, taxiway, and start-position summaries into `world.db`. The explorer queries those facts page-by-page through SQLite, supports separate ident/ICAO/city filters, and keeps the raw runway surface code available behind a readable UI description.

The first deterministic profile calculation is now generated during world creation with `game_fit_version = 1`. The score is persisted in `airport_profile` together with its component scores, role, class, and capability flags. The remaining work is presentation: expose the explanation in the airport explorer and use the profile in later market, contract, and facility systems.
