---
unit: game/swoosh
symbol: swoosh
status: pending
score: 2/29
updated: 2026-12-23
levers: []
---

# swoosh

## Summary

`CSwoosh` and `CSwooshSystem`: the trails behind moving objects. 0x800A6174-0x800A9EDC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `2/29`. The project report counts 27/29, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-swoosh.md).

## Blockers

- `fn_800A8834` 103/136 and `fn_800A9158` 155/181. Nine functions follow the static initializer in retail; `-finline-functions` gives that order but needs the owner's approval, and the request is not complete. `verify_unit.py` counts by position, so it fails everything after the initializer; `range_check.py` gave 11 EXACT, 16 CONST, 2 FAIL.
