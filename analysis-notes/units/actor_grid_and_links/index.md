---
unit: game/actor_grid_and_links
symbol: actor_grid_and_links
status: near-match
score: 66/67
updated: 2026-12-24
levers: [branch-targets, register-priority, named-member-reference, copy-constructor-slot]
---

# actor_grid_and_links

## Summary

`CActor`: modes, children and passengers, machine connections, particles, hot points, paths, timers and movement
(0x800CAB80-0x800D221C, 67 functions, `-mps-float`). 66 functions are exact.

## Attempts

- 2026-12-24: first source for the whole unit. `check.py` and `tools/match/branches.py`: 66 of 67 functions, no wrong branch target.
  `verify_unit.py` also reports the constants while the unit does not own its `.rodata` (see Blockers).

## Blockers

- `EndFollowingParticles__6CActorFv` 104/106: in `case 0`, retail has `li r4,0` before `addi r3,r31,464`; ours has the reverse. Tried without
  effect: `operator=`, one to three inline levels, a method of the list entry, reference and pointer to the member, named 0 (pointer, `int`,
  `const int`), the switch value as argument, a conditional 0, a free function.
- `.rodata`: the constants have the order and values of retail from 0x80267A70 to 0x80267ADF. Retail then has two strings that no function here uses
  ("Actor placeholder not recognized: %s", 0x80267AE0, and "Particle placeholder not recognized: %s", 0x80267B08), and a third one at
  0x80267B60 ("Blocking on an async load for CRC=%x."): traces of functions that the original linker removed. A promotion needs a decision about them.

## Sources

- `src/game/effect.cpp` for the paired-single product, `src/game/enemies_mascot.hpp` for the matrix from angles.
- 2026-12-24: `EndFollowingParticles` again, still 2 of 106 different. Also without effect: an inline `Release(particle)` with and without a result, the pointer by reference, a function that returns 0,
  `Particle* const`. The form that solved the same swap in `fn_8005191C` (`level_tail`, an inline function whose result is used) has no place here, because nothing uses a result.
