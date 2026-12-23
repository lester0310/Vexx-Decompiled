---
unit: game/vector_interpolation
symbol: fn_801171C0
status: matched
score: 3/3
updated: 2026-12-23
---

# vector_interpolation

## Summary

A vector blend, a cosine interpolation and a linear map. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 3/3 (DOL SHA-1 OK). exact, 3 of 3 (needs `-mps-float`). `fn_80117300` needed its two limits as `static
  const float` at the top of the function, before the first test: retail stores them in `.rodata` a second time next to the
  literals (0, 1, 0, 1), and their load does not wait for the store of the time.
