---
unit: game/enemies_cyabuguard
symbol: enemies_cyabuguard
status: matched
score: 40/40
updated: 2026-12-21
levers: []
---

# enemies_cyabuguard

## Summary

Mode-table entry points: each runs one virtual function of the creature. Plus the idle exit and a ground probe.

## Attempts

- 2026-12-21: Wrote all 40 functions on the shared `src/game/creature.hpp` (virtual table at offset 608). fn_801CD650 needs a `const Vec3&` to the position taken before the scale, so its three loads move above the stores. Hash OK. Result: matched, 40/40.
