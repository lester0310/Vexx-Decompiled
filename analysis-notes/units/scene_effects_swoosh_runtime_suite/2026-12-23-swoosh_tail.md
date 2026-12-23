# scene_effects_swoosh_runtime_suite: the tail, 0x800A5B54-0x800ABACC (2026-12-23)

Scores are from `rangecheck.py` (new source against the retail suite object) or `verify_unit.py` (split units).

| Source | Range | Exact | Const | Total | State |
|---|---|---|---|---|---|
| `memory_hierarchy.cpp` | 0x800AADB0-0x800ABACC | 20 | 0 | 20 | split, `Object(Matching)`, `verify_unit.py --all` 20/20, asmcheck 0; DOL gate pending |

## Findings

- `memory_hierarchy` is `C:/Projects/NewTech/Shared/Support/ResourceSystem/MemoryHierarchy.cpp` (the path is a string of the unit, `lbl_802664A4`).
  A memory manager that owns two others: blocks live in main memory and the oldest ones move to a second manager. A binary heap orders the
  blocks by age.

## New levers
