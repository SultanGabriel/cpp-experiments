# Memo 03: Airport Profile Implementation Notes

The world builder now creates a compact profile for every imported open airport. Raw LNM facts remain in `airport`; derived meaning is stored in `airport_profile`.

This profile contract is emitted as world schema version 4. Existing version 3 worlds remain readable; missing optional source columns use safe read-only fallbacks.

## Profile contents

The profile stores stable classifications:

```text
airport_role: hub, cargo, regional, general_aviation, remote, military, helicopter
airport_class: small, medium, large, major
```

It also stores capability flags for hard runways, instrument approaches, precision approaches, and vertical guidance. The current vertical-guidance signal uses LNM VASI counts; detailed RNP interpretation remains a later extension.

Component scores cover access, logistics, infrastructure, instruments, flight capability, remoteness, distinctiveness, and data completeness. `cargo_score` remains a compact 0.10–1.00 market-generation value; the other component scores use 0–100.

## Game-fit calculation

The deterministic version-1 score is:

```text
access              20%
logistics           30%
infrastructure      20%
flight capability   15%
distinctiveness     10%
data completeness    5%
```

The result is clamped to 0–100 and assigned a stable band. It is a recommendation for authoring and procedural generation, not an exclusion rule.

## Intended consumers

The future airport detail view should turn these values into readable tags and an explanation such as “cargo-capable”, “IFR-capable”, “remote”, or “limited services”. The explorer can sort and filter by `game_fit_score`, role, class, and individual capabilities without re-reading LNM child tables.

Market generation uses `market_size`, `cargo_score`, and `profile_seed`. Contract and facility systems can use the component scores and capability flags. Save data should reference the stable airport ID but never modify this static profile.

## Versioning and limitations

`game_fit_version = 1` identifies the current formula. A formula change requires regenerating profiles and incrementing the version. Missing city/country metadata is reflected in data completeness but does not invalidate an otherwise usable airport.

The importer intentionally does not copy runway geometry, individual frequencies, approach legs, or taxi geometry. Those remain deferred until a feature needs them.
