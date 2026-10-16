#!/usr/bin/env python3
import sqlite3
import json
import sys
from pathlib import Path

KEYWORDS = [
    "airport", "runway", "waypoint", "approach", "procedure",
    "transition", "vor", "ndb", "ils", "localizer",
    "glideslope", "airway", "route", "parking", "helipad"
]


def qident(name: str) -> str:
    """Safely quote SQLite identifiers."""
    return '"' + name.replace('"', '""') + '"'


def fetch_all_dicts(cur, query, params=()):
    cur.execute(query, params)
    cols = [d[0] for d in cur.description]
    return [dict(zip(cols, row)) for row in cur.fetchall()]


def get_tables(cur):
    cur.execute("""
        SELECT name, type
        FROM sqlite_master
        WHERE type IN ('table', 'view')
          AND name NOT LIKE 'sqlite_%'
        ORDER BY type, name
    """)
    return cur.fetchall()


def inspect_table(cur, table_name, sample_limit=5):
    table_q = qident(table_name)

    columns = fetch_all_dicts(cur, f"PRAGMA table_info({table_q})")
    foreign_keys = fetch_all_dicts(cur, f"PRAGMA foreign_key_list({table_q})")
    indexes = fetch_all_dicts(cur, f"PRAGMA index_list({table_q})")

    index_details = []
    for idx in indexes:
        idx_name = idx["name"]
        index_details.append({
            **idx,
            "columns": fetch_all_dicts(cur, f"PRAGMA index_info({qident(idx_name)})")
        })

    try:
        cur.execute(f"SELECT COUNT(*) FROM {table_q}")
        row_count = cur.fetchone()[0]
    except Exception as e:
        row_count = f"ERROR: {e}"

    try:
        samples = fetch_all_dicts(cur, f"SELECT * FROM {table_q} LIMIT ?", (sample_limit,))
    except Exception as e:
        samples = [{"error": str(e)}]

    return {
        "name": table_name,
        "columns": columns,
        "foreign_keys": foreign_keys,
        "indexes": index_details,
        "row_count": row_count,
        "samples": samples,
    }


def find_relevant_tables(schema):
    relevant = {}

    for table in schema["tables"]:
        table_name = table["name"].lower()
        column_names = [c["name"].lower() for c in table["columns"]]

        hits = []

        for kw in KEYWORDS:
            if kw in table_name:
                hits.append(f"table:{kw}")

            for col in column_names:
                if kw in col:
                    hits.append(f"column:{kw}:{col}")

        if hits:
            relevant[table["name"]] = sorted(set(hits))

    return relevant


def print_human_summary(schema):
    print("\n=== DATABASE SUMMARY ===")
    print(f"File: {schema['database_path']}")
    print(f"SQLite version: {schema['sqlite_version']}")
    print(f"Tables/views: {len(schema['tables'])}")

    print("\n=== TABLE ROW COUNTS ===")
    for table in schema["tables"]:
        print(f"{table['name']:<40} {table['row_count']}")

    print("\n=== RELEVANT AVIATION TABLES / COLUMNS ===")
    if not schema["relevant"]:
        print("No obvious aviation tables found by keyword scan.")
    else:
        for table_name, hits in schema["relevant"].items():
            print(f"\n{table_name}")
            for hit in hits:
                print(f"  - {hit}")

    print("\n=== TABLE COLUMNS ===")
    for table in schema["tables"]:
        print(f"\n[{table['name']}] rows={table['row_count']}")
        for col in table["columns"]:
            pk = " PK" if col["pk"] else ""
            nn = " NOT_NULL" if col["notnull"] else ""
            default = f" DEFAULT={col['dflt_value']}" if col["dflt_value"] is not None else ""
            print(f"  - {col['name']} : {col['type']}{pk}{nn}{default}")


def inspect_database(db_path: Path, output_json: Path | None = None, sample_limit=5):
    if not db_path.exists():
        raise FileNotFoundError(f"Database not found: {db_path}")

    con = sqlite3.connect(f"file:{db_path}?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    cur = con.cursor()

    cur.execute("SELECT sqlite_version()")
    sqlite_version = cur.fetchone()[0]

    tables_raw = get_tables(cur)

    schema = {
        "database_path": str(db_path.resolve()),
        "sqlite_version": sqlite_version,
        "tables": [],
        "relevant": {},
    }

    for table_name, table_type in tables_raw:
        table_info = inspect_table(cur, table_name, sample_limit=sample_limit)
        table_info["type"] = table_type
        schema["tables"].append(table_info)

    schema["relevant"] = find_relevant_tables(schema)

    con.close()

    print_human_summary(schema)

    if output_json:
        output_json.write_text(
            json.dumps(schema, indent=2, ensure_ascii=False, default=str),
            encoding="utf-8"
        )
        print(f"\nJSON written to: {output_json}")

    return schema


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage:")
        print("  python inspect_lnm_db.py path/to/little_navmap.sqlite [output.json]")
        sys.exit(1)

    db_path = Path(sys.argv[1])
    output_json = Path(sys.argv[2]) if len(sys.argv) >= 3 else Path("lnm_schema_dump.json")

    inspect_database(db_path, output_json=output_json, sample_limit=5)
