# MSFS EFB integration

Status: Planned
Priority: High
Importance: Very High
Refinement: High
Type: Feature
Tags: efb, msfs2024, simconnect, cockpit, market, cargo, flight-operations

## Purpose

Provide a compact, touch-friendly SXFS interface inside MSFS for the parts of
the company that are useful while operating an aircraft.

The EFB is an operational companion, not a duplicate of the main SXFS
application. The desktop application remains the place for company management,
full finance, global market analysis, aircraft management, facilities,
production, banking, analytics, and save management.

The EFB answers:

> What matters at my current airport, in my current aircraft, and for my
> current flight?

## Relationship to simulator integration

This feature depends on `F12_SIMCONNECT_FLIGHT_INTERFACE.md`, but is a
different layer:

~~~text
MSFS 2024
    ↓
SimConnect adapter
    ↓
normalized flight interface
    ↓
SXFS EFB operational state
    ↓
home, market, cargo, flight, and company views
~~~

The EFB should consume normalized game services and state. It should not call
SimConnect directly or implement finance, inventory, market, or flight rules
itself.

## Initial EFB scope

### Persistent status bar

Most pages should retain a compact operational status bar containing context
such as:

~~~text
EDKA | D-FSX1 | €84.3k | Cargo 182 / 410 kg
EDKA → EDDK | D-FSX1 | 00:32 | Cargo 320 kg
~~~

The displayed values should adapt to parked, loading, and in-flight states.

### Home

The home page is a compact dashboard showing:

- current airport;
- current aircraft;
- company cash;
- cargo capacity and load;
- active flight or destination;
- notable local market movement;
- quick links to the main EFB pages.

### Market

The local market should support useful interaction rather than only summaries:

- local commodity quotes;
- buy and sell prices;
- daily or recent movement;
- stock and recent volume;
- compact price chart;
- available cargo capacity;
- quantity selection and estimated value;
- buy and sell actions.

Nearby markets should use a bounded radius and show practical destinations and
market previews. Advanced global search, scanners, large comparison tables,
and deep analytics remain in the main application.

### Cargo and warehouse

Aircraft cargo and warehouse inventory remain distinct concepts and views.
The EFB may support:

~~~text
warehouse → aircraft
aircraft → warehouse
~~~

Cargo manipulation should normally be unavailable during flight. The first
warehouse view should focus on the current airport; remote warehouse browsing
can come later.

### Flight and destination

The EFB should show the current departure, destination, cargo, contract or job
context, and flight state. It should use the MSFS flight-planning context where
practical, while leaving route planning, procedures, navigation, and waypoints
to MSFS.

It may also provide a simple SXFS destination when the game needs one. During a
flight it can show destination market previews and operational progress.

### Company

The company page should remain small and operational:

- cash;
- recent income and expenses;
- owned aircraft count;
- active flights;
- recent financial operations;
- important alerts.

Detailed finance, loans, aircraft acquisition, facilities, and long-term
planning remain desktop features.

## Initial navigation

~~~text
SXFS
├── Home
├── Market
│   ├── Local Market
│   ├── Commodity Detail
│   └── Nearby Markets
├── Cargo
│   ├── Aircraft Cargo
│   └── Warehouse
├── Flight
│   ├── Current Flight
│   ├── Destination
│   └── Contract / Job Context
└── Company
~~~

This can be implemented with nested pages or views where that produces a
better cockpit workflow. The hierarchy should remain shallow and touchable.

## Domain boundaries

The EFB is a presentation and command surface. It may request operations such
as market purchase, market sale, cargo transfer, flight start, and flight
completion, but those operations must be validated and committed by the normal
game services.

~~~text
EFB command
    ↓
game service
    ↓
save state, inventory, market, finance, and flight records
~~~

This prevents the EFB from creating a second implementation of the game's
rules.

## Deliberately deferred

- complete cockpit replacement for MSFS;
- advanced global market analysis;
- full finance and loan management;
- aircraft acquisition and detailed maintenance management;
- remote warehouse management;
- full mission and contract authoring;
- multiplayer synchronization;
- support for every simulator interface;
- complex EFB customization.

## Design principle

> The main SXFS application is where the player builds and manages the
> company.
>
> The MSFS EFB is where the player operates that company while flying.

The EFB should be useful enough that normal flight operations do not require
constant switching to the desktop application, while the desktop application
remains substantially better for complex planning and management.

## Weight

~~~text
Gameplay impact:   Very High
Player visibility: Very High
Effort:            Very High
Risk:              High
Priority:          High
Importance:        Very High
Refinement:        High
~~~
