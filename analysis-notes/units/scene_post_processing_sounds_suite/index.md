---
unit: game/scene_post_processing_sounds_suite
symbol: scene_post_processing_sounds_suite
status: pending
score: 46/58
updated: 2026-12-24
levers: []
---

# scene_post_processing_sounds_suite

## Summary

Further full-screen effects and the sound manager. Range 0x8007C52C-0x80080610. All 58 functions have a body. Built with `-mps-float`.

## Attempts

- 2026-12-23: made when `scene_materials_navigation_suite` was split by file. `verify_unit.py --all` → 2/58.
- 2026-12-24: 46 of 58 have retail's instructions (`tools/match/check.py`; `verify_unit.py` was not run), all bodies written. The constants of the exact functions agree. Open, with the number of different instructions:
  - `fn_8007CC5C` radial blur Display (2): only f22/f23 of the constants 6 and pi/180 are swapped. The three variables `step`, `first`, `range` inside the loop, in this order, gave the rest; all orders,
    `Radians()` and `Between()` helpers, and a variable for pi/180 were compiled. Idea: another use or lifetime of one of the two constants.
  - `fn_8007D648` Reset (2): retail stores 136, 96, 104, 124, 92; ours puts 124 earlier. About 45 store orders and chained forms.
  - `fn_8007D2EC` CSuckHole constructor (2): `v + step` stands one instruction too early in the outer loop. Tried swapped updates, updates in the `for` header, swapped declarations, chains.
  - `fn_8007F0F4` LoadSound (4): in the inlined `CSoundList` constructor `offset.z` and `offset.y` are stored too early (retail: z, distance, looped, y). About 18 orders. Idea: the real constructor has a member with its own constructor.
  - `fn_8007F598` SetMaterialType (5): retail shares the last `extsb; bl` of both branches and stores `high` before it takes the address of `low`. Tried declaration order, pointer, `SetVariance`, `flip_returns.py`.
  - `fn_8007F9A8` (12): retail keeps the loaded `sound` in r11 from the loop test and loads `sound` before `end`. `atEnd()` is the best of eight loop forms.
  - `CSoundInfo::Parse` (15): one stack slot (retail: string 16, temporary 24, `id` 32; ours `id` 24, temporary 32) and r27/r28 swapped. `std::string` is 8 bytes (allocator member after the pointer), and the
    loop is `for (;;)` with `if (at != -1) {...} else break;`. The third argument of `sscanf` at 8(r1) is an array of 5 to 7 bytes here; that is a guess (INFERRED), its purpose is unknown.
    Tried: 24 declaration/constructor forms, `id` through a reference, pointer, inline helper or array. Idea: find what delays the slot of `id` until after the temporary.
  - `Update(CMicrophone, CActor)` (29): retail moves the zero of the message out of the loop (one more saved register, frame 8 larger). An aggregate initializer calls `memset`.
  - `fn_8007DE70` CWaterWarp constructor (36): only the order of the constant loads and stores at the start. About 20 orders of list and body.
  - `Update(CGame, CLevel)` (47): same cause as `fn_8007F9A8`, plus the saved zero and `self + 4` computed again at the ends of the cases (PRE).
  - `fn_8008004C` (48): retail computes the next particle at the end of each case (PRE) and keeps only `&particle->velocity` as loop pointer. Tried a `Position()` getter and a velocity reference.
  - `fn_8007C52C` prism blur Display (130): frame 16 larger than retail, 0.0f loaded before the material call in retail (f31, then copied), alpha branches. `Color` by value is better than by reference (130 against 144).
    Its function statics `lastPosition` and `lastRotation` are retail `.bss` 0x80307900 and 0x80307910 and need names or a range on promotion.

## Blockers

- See the open functions in the attempt of 2026-12-24. `CEffect` and `CFullscreenEffect` are in `src/game/materials_effects_types.hpp`.

## Sources

- Range split out of `scene_materials_navigation_suite` on 2026-12-23: [its history](../scene_materials_navigation_suite/index.md).
