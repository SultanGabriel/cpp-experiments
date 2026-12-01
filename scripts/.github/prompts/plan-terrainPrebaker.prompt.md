## Plan: Greenfield terrain prebaker

Build a new, developer-first terrain prebaking CLI from scratch. The new tool should be explicit, loud, and safe by default: it should support global world runs, refuse accidental explosion in request count or disk usage without confirmations, cache aggressively, resume cleanly, and emit enough telemetry to make large jobs understandable.

**Steps**
1. Define the new tool boundary and CLI contract.
   - Replace the prototype with a fresh package layout for a reusable CLI entry point, core tile math, fetch/cache logic, output encoding, and run orchestration.
   - Make the command accept explicit world-scale inputs by default: zoom range, bounds or global mode, output root, cache root, token source, and safety overrides.
   - Design the interactive confirmation flow so dangerous runs require an estimate and an explicit acknowledge step.

2. Build the core tile math and world coverage planner.
   - Reuse the proven lon/lat to tile math, but move it into a dedicated module with input validation and world-bound clamping.
   - Add helpers that compute exact tile counts for a zoom or zoom range, so the CLI can estimate total requests and output size before starting.
   - Add a planner that can enumerate the whole world or a bounded region in a deterministic order for resumability.

3. Implement guarded download and cache handling.
   - Centralize HTTP fetching in one module with retries, backoff, concurrency caps, and per-run rate limiting.
   - Enforce cache-first behavior so already-downloaded tiles are skipped immediately.
   - Add hard safeguards for request storms: maximum concurrency, maximum requests per minute, and a large-run confirmation gate that triggers when thresholds are exceeded.

4. Implement height decoding, output encoding, and metadata.
   - Choose a compact tile format as the primary artifact, with a JSON manifest or sidecar metadata file for debugging and integration.
   - Preserve enough metadata to reconstruct bounds, zoom, source tile coordinates, min/max height, and format version.
   - Keep a debug-friendly mode that can emit readable inspection artifacts for troubleshooting without bloating the normal output path.

5. Add orchestration, progress reporting, and resumability.
   - Wire the planner, fetcher, decoder, and encoder into a resumable job runner.
   - Track completed tiles in a manifest so interrupted runs can continue without redoing finished work.
   - Emit verbose progress output: tile counts, ETA, request rate, cache hit rate, bytes written, and any skipped or retried tiles.

6. Add storage and safety controls for very large runs.
   - Implement disk-budget estimation before the first request, with a warning or hard stop when the estimated output would exceed configured limits.
   - Add optional compression and/or chunking so whole-world jobs do not silently consume excessive disk space.
   - Make the user opt in to expensive global runs with a confirmation prompt and an override flag for automation.

7. Validate the new tool on a narrow slice and then on a world-scale dry run.
   - Test the tile math, planner, caching behavior, and file encoding with unit-level checks.
   - Run a dry-run estimate for a representative region and for the whole world to confirm the request and disk estimates are sane.
   - Exercise an interrupted run and a resume path to verify no duplicated work.

**Relevant files**
- `s:\Projects\sx-world-sphere\scripts\main.py` — current prototype reference only; do not extend it, replace it with a clean entry point or split modules around it.
- New CLI module(s) under the scripts folder — home for argument parsing, orchestration, and safety prompts.
- New tile math module — deterministic world coverage and bounds handling.
- New terrain fetch module — retry, throttling, caching, and token usage.
- New output/metadata module — compact storage format plus JSON manifest or debug artifacts.

**Verification**
1. Run unit checks for tile math and world coverage calculations.
2. Run a dry-run estimate that prints tile count, request count, and estimated disk usage without downloading anything.
3. Run a small real-area bake to verify caching, progress output, and resume behavior.
4. Run a forced large-run confirmation path to confirm the safety gate blocks accidental global exports.

**Decisions**
- Scope includes a full greenfield rewrite, not incremental edits to the current prototype.
- Default behavior should be strict and interactive, with explicit overrides for automation and large runs.
- The tool should be able to cover the whole world, but only after an estimate and confirmation.
- Primary output should favor compactness; JSON should be used for metadata and developer visibility, not as the only storage format.
- `.hgt` compatibility can be considered as an optional adapter later, but the first pass should optimize for a sane internal format plus metadata.

**Further Considerations**
1. Decide whether you want a custom compact format only, or a dual path with `.hgt` export/import compatibility for GIS tooling.
2. Decide whether the world bake should default to a single-threaded safe mode or a low-concurrency worker pool with a strict cap.
3. Decide whether the run should stop at the first failed tile or continue and summarize failures at the end.