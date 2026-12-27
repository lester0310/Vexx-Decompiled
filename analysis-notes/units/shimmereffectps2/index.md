---
unit: game/ShimmerEffectPS2
symbol: PostRender__17CShimmerEffectPS2Fv
status: near-match
score: 5/6
updated: 2026-12-26
levers: [shared-camera-variable]
---

# ShimmerEffectPS2

## Summary

`src/game/ShimmerEffectPS2.cpp` (file name of the PS2 build), 0x801F3208-0x801F43F8: `CShimmerEffectPS2`, the heat haze of the console. Method table 0x802D16D8 in `ShimmerEffectPS2_table`.
Joined from [shimmer_effect_draw](../shimmer_effect_draw/index.md) (all earlier forms of the two drawing functions), [shimmer_effect](../shimmer_effect/index.md) and `snapshot_filter_reset`.

## Attempts

- 2026-12-26 (join): one class for all six functions, on the types that the four other screen effects of the console share (`minigame_decls.hpp`, `fullscreen_effect_classes.hpp`). The file owns `.rodata` 0x80287EA8-0x80287FB8 (272 bytes): the strings of
  `x_debug.hpp`, the texts of the constructor and the destructor, the constants of the two drawing functions, "Blocking on an async load". All bytes are the same as in retail. `NonMatching` until `PostRender` is exact (82 of 530).
  - `PreRender` needs the choice of the level written out: with the inline member `Onto()` the unread value leaves no trace (8 instructions instead of 11). The drawing functions need `Onto()`: written out, 96 and 5 instead of 82 and 0.

## Blockers

- `PostRender`, see the notes of `shimmer_effect_draw`.
