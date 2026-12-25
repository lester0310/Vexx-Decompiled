---
unit: game/particle_container
symbol: particle_container
status: near-match
score: 8/9
updated: 2026-12-24
levers: []
---

# particle_container

## Summary

Particle systems of a level.

## Attempts

- 2026-12-24: 6/9 to 8/9 with real classes.
- 2026-12-24 (PS2-first pass): `SpawnParticle` still 4 of 245. PS2 shows `start = find + strlen - 1` and `data + (start + 1)`; 11 forms gave 4 to 68. `flags` and `matrix` have equal priority (2 uses, 147 instructions). PS2 gives no
  other hint. Next idea: something that makes the life of `flags` one instruction shorter.

## Blockers

- `verify_unit.py` reports FAIL with `reloc=None/None` for functions with float or string literals: the unit has no `.rodata` range in `splits.txt` yet. `check.py` counts them as exact and `constants.py` finds no wrong value. Functions: `EnableParticleSystem`, `Render`, `fn_80053ACC`.
- `SpawnParticle`: 4 of 245 instructions differ, only `r22` and `r23` (flags and matrix) are swapped. The register priorities are equal. About 20 forms were tried. Best idea: "Find the missing instruction" in the playbook.
- 2026-12-24 (match/leftovers): 8 of 9 exact, `SpawnParticle` 4 of 245 differ: `flags` and `matrix` have each other's register (r22, r23). Cause (`-dl`): both have 2 uses and live 146 and 147 instructions, which is the
  same priority, so the first parameter wins. Retail gives `matrix` the first register, so it has one more use there (one that leaves no instruction), or a clearly shorter life. About 28 forms without effect: named locals for the
  arguments, other parameter types of `Spawn`, wrappers for `Spawn`, `return` of the call, `Shimmer()`, a reference to `matrix`.
