# Aircraft wear and failure

Status: Deferred
Priority: Optional
Type: Feature
Tags: aircraft, maintenance, reliability, failure
Roadmap: Later

## Purpose

Give aircraft operation a light maintenance consequence later in the project,
without building a complex component-level simulation too early.

This feature is deliberately outside the first aircraft and flight loop.
Flight hours may be recorded now as neutral usage history, but engine-start
cycles, wear, maintenance, downtime, and failures are deferred.

The long-term game direction does include a damage and reliability system.
Deferring the implementation is a sequencing decision, not a rejection of the
feature. If no higher-priority mechanic replaces it, this remains the planned
aircraft consequence system for later development.

## Intended behavior

- Add an aircraft condition value from 0 to 100 when this feature is activated.
- Use existing flight hours and, later, engine-start cycles as possible wear
  inputs.
- Move aircraft through simple states such as healthy, degraded, and grounded.
- Let maintenance restore condition at a financial cost and downtime cost.
- Use wear to influence operating cost, reliability, and used-aircraft value.
- Make failure events explainable and linked to condition or overdue
  maintenance.

## Deferred save schema direction

This is a future schema direction, not a v0 migration:

```text
aircraft                 -- future projected state
condition_percent
maintenance_due_at
unavailable_until

aircraft_maintenance     -- service history
id
aircraft_id
performed_at
service_type
condition_before
condition_after
downtime_until
financial_operation_id

aircraft_failure         -- failure history
id
aircraft_id
occurred_at
severity
description
resolved_at
financial_operation_id
```

The current aircraft record should remain focused on ownership, location,
status, flight hours, and cycles. Current condition and availability can be
added to that record once the feature is actually implemented, while
maintenance and failure tables preserve historical events. Financial effects
should link to `financial_operation` rather than inventing a separate finance
path.

## Boundaries

The first version does not include any wear, maintenance, or failure behavior.
When this feature is eventually implemented, it still should not simulate
individual engines, tires, avionics, component damage, catastrophic loss, or
realistic maintenance regulations initially.

Failures should initially be warnings, degraded operation, or temporary
grounding. Random catastrophic punishment is explicitly out of scope for the
first version.

## UI direction

Later, aircraft details can show condition, hours, cycles, maintenance status,
next recommended service, and any active issue. Maintenance should clearly
show cost, duration, and expected result before confirmation.

## Dependencies

This depends on owned aircraft, finance, and flight completion events. It is
also a later extension point for the aircraft market, where condition affects
price and buyer interest. None of these dependencies should force the feature
into the initial aircraft implementation.

## Open questions

- Should wear be time-based, flight-based, or a combination?
- How deterministic should failure outcomes be for debugging and player trust?
- Can a company choose cheaper maintenance with higher residual risk?

## Weight

```text
Gameplay impact:   Medium
Player visibility: Medium
Effort:            Medium
Risk:              Medium
Priority:          Optional
```
