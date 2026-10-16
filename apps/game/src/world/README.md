# Game world loading

The game treats `sx-world.db` as read-only content. It describes what exists
in the world; a future `save.db` will describe what happened in one playthrough.

## The three layers

```text
WorldDatabase
    owns the SQLite connection and its lifetime

WorldRepository
    translates function calls into SQL queries

World types
    plain C++ data passed to UI/gameplay code
```

## Minimal usage

```cpp
WorldDatabase world;
QString error;

if (!world.open(WorldDatabase::defaultPath(), &error)) {
    // Show error; do not try to query through a closed connection.
}

WorldRepository repository(world.database());
WorldMetadata metadata = repository.metadata(&error);

AirportQuery query;
query.searchText = "Frankfurt";
query.limit = 50;
query.offset = 0;

AirportPage page = repository.queryAirports(query, &error);
```

The repository performs a count query and a limited data query. The UI should
keep `AirportPage::totalCount` and request the next offset when the user moves
to another page. It should not copy the entire airport table into memory.

`WorldDatabase` must outlive `WorldRepository`, because the repository borrows
the Qt SQL connection instead of owning it.

FIXME {SX-TASK}: Add schema/content-version validation using `world_metadata`
before allowing a world to start a new save.
