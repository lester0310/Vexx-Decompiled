---
unit: game/swoosh
symbol: swoosh
status: pending
score: 11/29
updated: 2026-12-23
levers: []
---

# swoosh

## Summary

`CSwoosh` and `CSwooshSystem`: the trails behind moving objects. 0x800A6174-0x800A9EDC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `2/29`. The project report counts 27/29, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-swoosh.md).
- 2026-12-23: **retail order without `-finline-functions`.** The nine functions after the static initializer are defined `inline`, after `#pragma implementation` and
  `#pragma interface`, as in `particle.cpp`. `range_check.py` 11 EXACT, 16 CONST, 2 FAIL, nothing out of order. The request for the flag is withdrawn.
  The pragma stands after the last type of the file; before the types it also writes out their inline members.
- 2026-12-23: `fn_800A8834`, 8 forms (member read again in the loop, place of the local, reference to the second list): best 105/136 with the local set after `end()`. Not solved.
- 2026-12-23: `fn_800A9158`, 11 forms (shared or local play type, local definition pointer, place of `current`): none better than 155/181. Retail loads the play type of the first
  `switch` into the register of the definition pointer (r6), ours into r0. Next: `-dg` dump, why r0 is not free there.

## Blockers

- `fn_800A8834` 103/136 and `fn_800A9158` 155/181 (registers only).
- Then `.rodata`: retail keeps two constants of `GetCurrentHotpoint`, whose separate copy the linker removed (0x802661B8-0x802661D0). First try the lever that solved `particle_system`: own
  the range up to them and read the later constants through their labels. Not measured yet; the constants made by the compiler itself (bias) after them are the difficult part.
