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
- 2026-12-24 (constants): the unit owns `.rodata` 0x8025A768-0x8025A8A8 in `splits.txt`; every word equals retail and `verify_unit.py` gives 8/9. Strings are literals now.
  `EnableParticleSystem` needs its two factors as `const float` before the conversion. Retail has "data\\particle\\" twice: `x_strlen` takes a named array, `find` a literal.
  With two literals `SpawnParticle` gets 38 different instructions. Only `SpawnParticle` (`r22`/`r23`) blocks it.
- 2026-12-24 (PS2-first pass): `SpawnParticle` still 4 of 245. PS2 shows `start = find + strlen - 1` and `data + (start + 1)`; 11 forms gave 4 to 68. `flags` and `matrix` have equal priority (2 uses, 147 instructions). PS2 gives no
  other hint. Next idea: something that makes the life of `flags` one instruction shorter.

## Blockers

- `SpawnParticle`: 4 of 245 instructions differ, only `r22` and `r23` (flags and matrix) are swapped. The register priorities are equal. About 20 forms were tried. Best idea: "Find the missing instruction" in the playbook.
- 2026-12-24 (match/leftovers): 8 of 9 exact, `SpawnParticle` 4 of 245 differ: `flags` and `matrix` have each other's register (r22, r23). Cause (`-dl`): both have 2 uses and live 146 and 147 instructions, which is the
  same priority, so the first parameter wins. Retail gives `matrix` the first register, so it has one more use there (one that leaves no instruction), or a clearly shorter life. About 28 forms without effect: named locals for the
  arguments, other parameter types of `Spawn`, wrappers for `Spawn`, `return` of the call, `Shimmer()`, a reference to `matrix`.
