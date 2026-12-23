---
unit: game/part_def
symbol: part_def
status: pending
score: 14/17
updated: 2026-12-23
levers: []
---

# part_def

## Summary

`CPartDef`: constructor, destructor and the getters that turn text into numbers. 0x800946F4-0x800955A4, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `14/17`. The project report counts 16/17, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-load_particle.md).

## Blockers

- `fn_800946F4` 1136/1128 bytes: our cse keeps two member addresses in registers. A split of its constants also needs `.data` 0x802A4B50-0x802A6260.
