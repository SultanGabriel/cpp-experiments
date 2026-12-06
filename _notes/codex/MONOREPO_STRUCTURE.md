# Monorepo structure

The repository root remains `sx-world-sphere` and now coordinates multiple applications.

```text
apps/debug-utils/   Existing application: globe, tools, templates, and World Builder
apps/game/          New game application, initially minimal
apps/sx-reorder/    Pane-oriented application shell with shared navigation state
common/             Reusable domain, database bridge, UI components, and theme assets
_notes/             Project and Codex notes
scripts/            Python and other maintenance/import tooling
```

The root `CMakeLists.txt` coordinates the workspace. Each application and `common/` has its own `CMakeLists.txt`; applications link reusable code through the `sx_common` target.
