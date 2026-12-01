
# SXFS EFB Integration Brief

## Purpose

The SXFS EFB integration provides a compact in-simulator interface for the parts of SXFS that are useful during aircraft operation.

The main SXFS application remains the full management interface for markets, company administration, finance, aircraft, facilities, production, analytics, and other complex systems.

The EFB is not intended to duplicate the main application.

Its role is:

> provide fast access to current flight, cargo, local market, nearby market, and company information without leaving MSFS.

The EFB should initially remain small, touch-friendly, and operational. More SXFS functions can be added later where they make sense in the cockpit.

---

## Persistent status bar

A compact status bar should remain visible across most SXFS EFB pages.

When parked, it may show:

```text
EDKA | D-FSX1 | €84.3k | Cargo 182 / 410 kg
```

During a flight:

```text
EDKA → EDDK | D-FSX1 | 00:32 | Cargo 320 kg
```

The exact information may change with context, but the status bar should always provide the most useful current operational state.

---

## 1. Home

The home page is a compact operational dashboard.

It should show at least:

- current airport;
- current aircraft;
- company cash;
- aircraft cargo status;
- active flight or current destination;
- notable local market movement;
- quick links to the main EFB functions.

Example:

```text
SXFS

EDKA
Aachen-Merzbrück

Company cash       €84,320
Aircraft           D-FSX1
Cargo              182 / 410 kg

CURRENT FLIGHT
No active flight

LOCAL MARKET
Medicine          +8.4%
Machine Parts     -3.1%
Food              +1.0%

[ MARKET ]   [ CARGO ]
[ FLIGHT ]   [ COMPANY ]
```

---

## 2. Local market

The EFB must provide useful market interaction and not only display summary information.

The local market page should show the current airport market with a compact table such as:

```text
Commodity        Buy       Sell      24h
Food             €4.20     €3.91     +2.1%
Machine Parts   €18.40    €16.95     -4.2%
Medicine        €31.20    €28.70     +8.4%
```

Selecting a commodity should open a detail page with:

- current price;
- buy and sell quote;
- stock;
- recent volume;
- a small price chart;
- available aircraft cargo capacity;
- quantity selection;
- estimated transaction value;
- buy or sell action.

The EFB market interface should stay simpler than the full market tools in the main application.

---

## 3. Nearby markets

The EFB should provide a simple nearby-market browser.

The player can select a search radius up to a defined maximum.

The nearby-market page should focus on practical flight decisions rather than advanced market analysis.

Example:

```text
Nearby markets
Radius: 75 NM

EDDK    38 NM
EDDL    42 NM
EHBK    29 NM
```

Selecting an airport should allow the player to inspect its current market.

The EFB does not need:

- complex global market search;
- advanced opportunity scanners;
- large comparison tables;
- deep analytics.

Those remain part of the main SXFS application.

The nearby-market feature exists primarily to answer:

> Where could I reasonably fly next, and what does the market there look like?

---

## 4. Cargo and warehouse

Aircraft cargo and airport storage must be separate concepts.

### Aircraft cargo

The aircraft cargo page shows goods physically assigned to the current aircraft.

Example:

```text
AIRCRAFT CARGO

Medicine
180 kg
Average cost €26.80/kg
Origin EDKA

Machine Parts
120 kg
Average cost €15.40/kg
Origin EDKA

Total
300 / 410 kg
```

When cargo operations are permitted, this page allows loading and unloading.

During flight, cargo manipulation should normally be locked.

### Warehouse / local inventory

A separate warehouse or airport-storage page should show goods owned by the company at the current airport.

Example:

```text
EDKA WAREHOUSE

Food              120 kg
Medicine          800 kg
Machine Parts     430 kg
```

The player should be able to:

```text
warehouse → aircraft
aircraft → warehouse
```

without treating warehouse inventory and aircraft cargo as the same UI state.

A later EFB version may also allow browsing company warehouses at remote airports, but the initial focus should remain on the current location.

---

## 5. Flight and destination

The EFB flight page should remain simple and operational.

SXFS should not attempt to replace the MSFS flight planner.

Where practical, SXFS should integrate with the MSFS EFB flight-planning system and use its selected departure and destination.

SXFS may use this information for:

- current flight goal;
- cargo transport;
- passenger jobs;
- contracts;
- mission IDs;
- arrival validation;
- destination market preview.

A simple flight view could show:

```text
FLIGHT

Departure
EDKA

Destination
EDDK

Cargo
320 kg Medicine

Contract
Optional

[ START FLIGHT ]
```

During flight:

```text
EDKA → EDDK

Status
En route

Cargo
320 kg

Destination market preview
Medicine bid: €34.20
```

The player should also be able to set or change a simple SXFS destination where needed, but normal route planning, procedures, waypoints, and navigation should remain with the MSFS flight planner.

Passenger jobs and contract missions can later use the same flight context.

---

## 6. Company

The EFB company page should be small but useful.

It may show:

- company cash;
- current session or recent income and expenses;
- number of owned aircraft;
- active flights;
- recent financial operations;
- important company alerts.

Example:

```text
COMPANY

Cash
€84,320

Recent activity

+ €4,820
Sold Medicine · EDDK

- €2,310
Bought Machine Parts · EDKA

- €420
Flight operating cost
```

Detailed transaction history, loans, aircraft acquisition, facility management, and long-term finance analysis remain in the main SXFS application.

---

## Initial page structure

A practical first structure is:

```text
SXFS
│
├── Home
│
├── Market
│   ├── Local Market
│   ├── Commodity Detail
│   └── Nearby Markets
│
├── Cargo
│   ├── Aircraft Cargo
│   └── Warehouse
│
├── Flight
│   ├── Current Flight
│   ├── Destination
│   └── Contract / Job Context
│
└── Company
```

This may use several pages or nested views where needed. The EFB does not need to stay artificially limited to one simple page per feature if a small hierarchy produces a better cockpit workflow.

---

## Main application boundary

The main SXFS application remains responsible for the more complex experience:

```text
Global markets
Advanced charts
Market analysis
Company management
Full finance history
Aircraft market
Aircraft management
Warehouses
Facilities
Production
Banking
Analytics
Save management
```

The EFB focuses on:

```text
current location
current aircraft
local market
nearby markets
buy / sell
aircraft cargo
warehouse access
current flight
destination
jobs / contracts
basic company state
important alerts
```

---

## Design principle

The intended split is:

> The main SXFS application is where the player builds and manages the company.

> The MSFS EFB is where the player operates that company while flying.

The EFB should therefore remain useful enough that normal flight operations do not require constant switching to the desktop application, while more complex planning and management remain substantially better in the main SXFS interface.
