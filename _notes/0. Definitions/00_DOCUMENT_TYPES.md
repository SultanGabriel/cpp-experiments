# Project document types and definitions

Status: Reference
Priority: Foundation
Type: Definition
Tags: conventions, workflow, definitions, memos

This directory is the canonical home for project definitions. Planning notes
live under Ideas; normative development definitions and canonical SQL also live
here.

## SX-tagged notes

Content explicitly marked with an SX tag is user-authored source material.
Examples include #sxfs, SX: sections, and notes or sections otherwise
identified as SX-tagged.

SX-tagged content is reserved for the user to write and maintain. It may be
read, referenced, summarized, or used as context for other documents, but it
must never be changed, reformatted, moved, renamed, or deleted by the project
workflow.

## Feature memo: F00

Describes one player-facing feature briefly: its purpose, boundaries,
dependencies, open questions, and priority weight.

F00 is a planning identifier, not a C++ or runtime feature flag. Runtime
feature flags will be designed separately if the game eventually needs them.

## Temporary idea inbox: FXX_TEMP

FXX_TEMP.md is the active project-management inbox for ideas, loose concepts,
and decisions that need discussion before receiving a permanent identifier.

When a random idea appears during another discussion, it should either be:

1. handled immediately if it is clearly part of the current task;
2. added to FXX_TEMP.md with its context and open question; or
3. clarified with the user if filing it would change the current direction.

The inbox is reviewed one item at a time. An item is then promoted into an
F00 feature memo, D00 design memo, SQL00 schema memo, DEV development memo, or
removed when it is explicitly rejected. The file is considered clear only
when every item has been promoted, resolved, or deliberately discarded.

Do not use FXX_TEMP as a permanent cross-reference. It is an inbox label.

## Recommended feature memo shape

Feature memos should stay short, but the following order keeps them useful:

1. Purpose — why the feature exists for the player.
2. Player loop — the action and result the player experiences.
3. Core behavior — the smallest rules that make it real.
4. State ownership — what belongs in world.db versus save.db.
5. Boundaries — what is deliberately not included yet.
6. UI direction — only the key screens or interactions.
7. Dependencies — features or services that must exist first.
8. Invariants — rules that must remain true across failures or retries.
9. Open questions — unresolved decisions, not vague todo lists.
10. Weight — impact, visibility, effort, risk, and priority.

Feature memos describe intent and boundaries. Detailed table definitions go into
canonical development SQL or SQL00 planning memos, and concrete application
wiring goes into F00_I00 documents.

## Integration memo: F00_I00

Describes how one feature is connected to the application, save flow, UI, or
another feature. It is more concrete than the feature memo, but does not need
to finalize database tables.

## Design memo: D00

Records an architectural decision or domain model that may affect several
features. Design memos should explain the chosen direction and the tradeoff.

## SQL memo: SQL00

Describes proposed database tables, keys, indexes, constraints, migrations,
and read/write ownership. SQL00 memos are planning documents; finalized
development schema belongs in the canonical SQL files under _notes/0. Definitions/.

## Development documents

Development plans use the format:

~~~text
DEV010_SHORT_TITLE.md
DEV100_SHORT_TITLE.md
~~~

The three digits encode the target semantic version. The filename must not
repeat the version in another form. For example, use
DEV010_SAVE_FOUNDATION.md, not DEV010_V0_1_0_SAVE_FOUNDATION.md.

Development documents use uppercase Roman numerals for true chapters:
I., II., III., and so on. Nested sections use the chapter number plus a
decimal section number, such as IV.1 and IV.2.

Major todo items use a Roman identifier followed by 00 and count upward within
the document: I00, II00, III00, and so on. These identifiers are for major
outcomes only; small implementation tasks remain ordinary prose or checklists
beneath them.

Every development memo begins with a short todo list of major capabilities
that must function when the slice is complete. These are product or system
outcomes, not small implementation tasks.

A development memo may contain architecture, logic, UI boundaries, database
contracts, implementation stages, release checkpoints, and completion
criteria. Development memos may describe several intermediate releases before
the target version is reached.

## Development SQL location

Final SQL schema definitions for an active development slice live under
_notes/Development/0. Definitions/. They are maintained with the development
work and are separate from SQL00 planning memos.

## Development memo type

Development memos live in _notes/Development/ and describe an approved or
proposed implementation slice rather than an idea. Their three digits encode
the target semantic version: DEV100 means v1.0.0, DEV010 means v0.1.0, and
DEV001 means v0.0.1.
