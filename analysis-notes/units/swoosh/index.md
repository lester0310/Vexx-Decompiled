---
unit: game/swoosh
symbol: swoosh
status: pending
score: 27/29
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
- 2026-12-23: **constants equal, no exception needed.** `.rodata` 0x80266090-0x802661D0 is split and equal (320 bytes). The string of the resource wait and the unread pair 0.0, 1.0
  (0x802661B8) are named constants at the end of the file: named data is written before the constants of the late inline functions, which is retail's order. `verify_unit.py` 27/29,
  DOL SHA-1 OK. The symbol sizes at 0x8026618C and 0x802661C8 are corrected.
- 2026-12-23: `fn_800A9158`, 19 more forms with the lever of `fn_80095FD0` (type first, pointer assigned again at five places): no gain. 169/181 now that the constants are equal. In
  retail the play type is in r6, the register of the definition pointer, although r0 is free: both act as one value. Next: find what makes one pseudo of them.
- 2026-12-23: `fn_800A8834`, 7 wrapper and helper forms (playbook: wrapper over an inline helper): all worse than 105/136, and the size changes. Retail makes a second value of the two things
  that the loop uses (`mr r27,r4` for the address of `otherPoints`, `mr r28,r10` for `useHotpoint`). Not tested: `useHotpoint` as a `const` member, which needs a constructor that sets it.
- 2026-12-23: **`fn_800A9158` 181/181 EXACT, first form.** The debug print has `%s` in its format but our call passed no name. With `self->definition->name` (offset 0 of the definition) the pointer
  itself is the fourth argument. That gives it a preference for r6, the copy `mr r6,...` disappears, and the play type takes over the preference where the pointer dies (`expand_preferences` in `global.c`).
  The missing argument was an error in our source, so no form of the `switch` could have solved it.

## Blockers

- `fn_800A8834` 105/136 and `fn_800A9158` 169/181 (registers only).
