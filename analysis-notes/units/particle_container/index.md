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
- 2026-12-24 (constants): the unit owns `.rodata` 0x8025A768-0x8025A8A8 in `splits.txt`; every word equals retail and `verify_unit.py` gives 8/9. Strings are literals now.
  `EnableParticleSystem` needs its two factors as `const float` before the conversion. Retail has "data\\particle\\" twice: `x_strlen` takes a named array, `find` a literal.
  With two literals `SpawnParticle` gets 38 different instructions. Only `SpawnParticle` (`r22`/`r23`) blocks it.

## Blockers

- `SpawnParticle`: 4 of 245 instructions differ, only `r22` and `r23` (flags and matrix) are swapped. The register priorities are equal. About 20 forms were tried. Best idea: "Find the missing instruction" in the playbook.
