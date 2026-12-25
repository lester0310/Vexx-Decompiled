---
unit: game/actor_grid_and_links
symbol: actor_grid_and_links
status: matched
score: 67/67
updated: 2026-12-24
levers: [branch-targets, register-priority, named-member-reference, copy-constructor-slot]
---

# actor_grid_and_links

## Summary

`CActor`: modes, children and passengers, machine connections, particles, hot points, paths, timers and movement
(0x800CAB80-0x800D221C, 67 functions, `-mps-float`). All are exact.

## Attempts

- 2026-12-24: first source for the whole unit. `check.py` and `tools/match/branches.py`: 66 of 67 functions, no wrong branch target.
  `verify_unit.py` also reports the constants while the unit does not own its `.rodata` (see Blockers).

- 2026-12-24: **complete**, `verify_unit.py --all` 67/67, main.dol SHA-1 OK. `EndFollowingParticles`: `link` declared with a return value (`Relink`) gives `li r4,0` before `addi r3`. It owns `.rodata`
  0x80267A70-0x80267B9C; the three unused strings are named constants, as in `actor_type_data`. `fn_800D20B0` is the static initializer of Actor.cpp, and its caller is at 0x800D6FDC in
  `actor_creation_lookup`: the units from here to there are probably one original file, and the `.ctors` entry is not this unit's.

## Sources

- `src/game/effect.cpp` for the paired-single product, `src/game/enemies_mascot.hpp` for the matrix from angles.
- 2026-12-24: `EndFollowingParticles` again, still 2 of 106 different. Also without effect: an inline `Release(particle)` with and without a result, the pointer by reference, a function that returns 0,
  `Particle* const`. The form that solved the same swap in `fn_8005191C` (`level_tail`, an inline function whose result is used) has no place here, because nothing uses a result.
