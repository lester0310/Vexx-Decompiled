---
unit: game/particle_effects_simulation
symbol: fn_80220E60
status: matched
score: 7/7
updated: 2026-12-22
levers: []
---

# particle_effects_simulation

## Summary

Seven ProDG functions at 0x80220E60-0x8022108C: the out-of-line members of the two lists of `GC_DVD`
(open files, asynchronous requests). They are declared in `src/game/GC_DVD.hpp`. **The unit's name is an early guess and
wrong**: nothing here has to do with particles. It is kept so that the history can be found.

Until 2026-12-22 the unit covered 0x802193F0-0x8022108C, 29 functions. The first 22 are Dolphin SDK code built with
CodeWarrior, and are now [`sdk_thp_dec`](../sdk_thp_dec/index.md) and [`sdk_thp_audio`](../sdk_thp_audio/index.md).

## The boundary at fn_80220E60

This function is a lone `blr`, so no prologue shows its compiler. It is on the game side because five calls in the
ProDG unit `platform_gc_dvd_subsystem_suite` pass it the result of a disc read by reference, and nothing in the SDK range
calls it. The functions after it serve the same file.

## Attempts

- 2026-12-22: split, then `x_std::list` members with `OwnedFile` and `ReadRequest` items. `verify_unit.py` -> `6/7`.
- 2026-12-22: `fn_80220F0C` 36/45 -> 45/45 by writing the link code in the function with a local `position` (playbook,
  "List insert"). Ruled out before that: seven layouts and copy constructors of `ReadRequest`, all 36/45 or worse.
  Matched, 7/7.
