---
unit: game/particle_container
symbol: particle_container
status: open
score: 8/9
updated: 2026-12-24
levers: []
---

# particle_container

## Summary

Particle systems of a level.

## Attempts

- 2026-12-24: 6/9 to 8/9 with real classes.

## Blockers

- `verify_unit.py` reports FAIL with `reloc=None/None` for functions with float or string literals: the unit has no `.rodata` range in `splits.txt` yet. `check.py` counts them as exact and `constants.py` finds no wrong value. Functions: `EnableParticleSystem`, `Render`, `fn_80053ACC`.
- `SpawnParticle`: 4 of 245 instructions differ, only `r22` and `r23` (flags and matrix) are swapped. The register priorities are equal. About 20 forms were tried. Best idea: "Find the missing instruction" in the playbook.
