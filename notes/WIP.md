Architecture:

Database Layer
    |
    v
Airport / NavAid / Waypoint raw records
    |
    v
OverlayFeatureMapper
    |
    v
OverlayFeature[]
    |
    v
MarkerInstance[]
    |
    v
OverlayRenderer


---

Airport   = circle / ring
Waypoint  = small triangle
Fix       = diamond
VOR       = hexagon
NDB       = circle + cross / dotted circle later
UserPoint = pin / small square


---
// Earth
u = 1.0f - j / slices;

// Markers
lon = -lonDeg + 180.0;


---
strat, kind of

Source:
  Mapbox/MapTiler Terrain RGB first
  Copernicus DEM GLO-30 later for controlled offline assets

Bake:
  Python preprocessing pipeline
  Decode to meters
  Reproject to lat/lon
  Generate geodetic tile pyramid
  Store normalized uint16 height tiles
  Compress with zstd
  Write manifest + metadata

Runtime:
  Low-res global fallback
  Quadtree terrain tiles
  Async disk loading
  GL-thread texture upload
  GPU displacement in vertex shader
  LRU cache for CPU/GPU tiles
  Skirts/borders for seams
