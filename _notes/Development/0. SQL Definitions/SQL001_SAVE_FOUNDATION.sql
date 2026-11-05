-- Canonical save.db schema for DEV010 / v0.1.0.
-- This file is normative. It is not a migration implementation by itself;
-- the migration named save_0001_initial_foundation must produce this schema.

PRAGMA foreign_keys = ON;

CREATE TABLE simulation_day (
    day_number INTEGER PRIMARY KEY,
    created_at_utc INTEGER NOT NULL,
    started_at_utc INTEGER NOT NULL,
    last_simulated_at_utc INTEGER NOT NULL,
    completed_at_utc INTEGER,
    status TEXT NOT NULL CHECK (status IN ('active', 'processing', 'completed', 'failed')),
    trigger TEXT NOT NULL CHECK (trigger IN ('save_creation', 'session_start', 'manual', 'system'))
);

CREATE TABLE save_metadata (
    id INTEGER PRIMARY KEY CHECK (id = 1),
    schema_version INTEGER NOT NULL,
    save_name TEXT NOT NULL,
    world_id TEXT NOT NULL,
    world_content_version TEXT NOT NULL,
    game_version TEXT NOT NULL,
    created_at_utc INTEGER NOT NULL,
    last_played_at_utc INTEGER NOT NULL,
    current_simulation_day INTEGER NOT NULL,
    world_seed INTEGER NOT NULL,
    FOREIGN KEY (current_simulation_day) REFERENCES simulation_day(day_number)
);

CREATE TABLE player_profile (
    id INTEGER PRIMARY KEY,
    display_name TEXT NOT NULL CHECK (length(trim(display_name)) > 0),
    callsign TEXT NOT NULL CHECK (length(trim(callsign)) > 0),
    experience TEXT NOT NULL,
    created_at_utc INTEGER NOT NULL
);

CREATE TABLE company (
    id INTEGER PRIMARY KEY,
    owner_player_id INTEGER NOT NULL,
    name TEXT NOT NULL CHECK (length(trim(name)) > 0),
    short_name TEXT NOT NULL CHECK (length(trim(short_name)) > 0),
    focus TEXT NOT NULL,
    headquarters_airport_id TEXT NOT NULL,
    created_on_day INTEGER NOT NULL,
    status TEXT NOT NULL CHECK (status IN ('active', 'inactive', 'archived')),
    FOREIGN KEY (owner_player_id) REFERENCES player_profile(id),
    FOREIGN KEY (created_on_day) REFERENCES simulation_day(day_number)
);

CREATE INDEX idx_company_owner_player
    ON company(owner_player_id);

CREATE TABLE company_account (
    company_id INTEGER PRIMARY KEY,
    currency_code TEXT NOT NULL CHECK (length(currency_code) = 3),
    balance_minor INTEGER NOT NULL CHECK (balance_minor >= 0),
    updated_on_day INTEGER NOT NULL,
    FOREIGN KEY (company_id) REFERENCES company(id),
    FOREIGN KEY (updated_on_day) REFERENCES simulation_day(day_number)
);

PRAGMA user_version = 1;

