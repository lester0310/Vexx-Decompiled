---
unit: game/particle_container
symbol: particle_container
status: near-match
score: 8/9
updated: 2026-12-24
levers: []
---

# particle_container

## Attempts

- 2026-12-24 (match/leftovers): 8 of 9 exact, `SpawnParticle` 4 of 245 differ: `flags` and `matrix` have each other's register (r22, r23). Cause (`-dl`): both have 2 uses and live 146 and 147 instructions, which is the
  same priority, so the first parameter wins. Retail gives `matrix` the first register, so it has one more use there (one that leaves no instruction), or a clearly shorter life. About 28 forms without effect: named locals for the
  arguments, other parameter types of `Spawn`, wrappers for `Spawn`, `return` of the call, `Shimmer()`, a reference to `matrix`.
