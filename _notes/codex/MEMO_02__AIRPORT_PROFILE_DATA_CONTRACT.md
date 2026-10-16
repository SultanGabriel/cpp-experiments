# Memo 02: Airport Profile Data Contract

`world.db.airport_profile` is the game-facing interpretation of one imported airport.

It is derived during world creation from canonical `airport` facts and is read by authoring screens and gameplay systems. It must not contain player state.

The profile provides:

```text
airport_role / airport_class
capability flags
market_size / cargo_score
component scores
game_fit_score / game_fit_band / game_fit_version
profile_seed
```

Scores are deterministic, explainable, normalized to 0–100 unless explicitly documented otherwise, and regenerated when the scoring version changes.

The UI should use the profile for airport tags, detail panels, filtering, selection explanations, and world-generation summaries. Runtime gameplay may use it for market capacity, contract eligibility, aircraft access, facility availability, and remote-location modifiers.

The save database must store only player-specific state such as discovered status, ownership, inventory, prices, and events.
