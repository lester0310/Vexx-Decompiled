---
unit: game/ShimmerEffectPS2
symbol: PostRender__17CShimmerEffectPS2Fv
status: matched
score: 6/6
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

- 2026-12-26 (`PostRender`): 82 to **0 of 530** with three assignments that nothing reads; `verify_unit.py` 530/530, all six functions exact, `main.dol: OK`. **Needs approval**, see the request below.
  - The old best form (3 of 530) had the right instructions, but the copy of zero in the else arm was in `f13` and retail has `f11`. That register is chosen by local-alloc, not by global as the older note says,
    and it depends on where the first scheduler puts the copy. With `zero = 0.0f;` before `getViewMatrix` the copy goes to `f11`; at the three places after that call it stays in `f13`.
  - The same text at the same places gives `f13` in `PostRenderAfterOverlays`, as in retail. So both functions now have the same form. Before, `zero` stood directly before the last `SetWarp` of the else arm there; both places are exact.
  - The last argument that is zero in `DRAW_ClearScreen` can be `zero` itself, so the second assignment has a reader now. Exact in both functions with `zero` or with `0.0f`.
- 2026-12-26: the project owner approved the exception of `PostRender` (`AGENTS.md`), to be reviewed again later. Rebuilt by the coordinating session: 6/6, 82 different without the values.

## Request: three unread assignments in `PostRender` (open)

**1. Levers and results** (instructions that differ, of 530)

| Form | `PostRender` | `PostRenderAfterOverlays` (of 525) |
|---|---|---|
| as committed | 0 | 0 |
| without all three | 82 | 84 |
| without `speed` in the loop | 66 | 68 |
| without `speed` in the else arm | 8 | 8 |
| without `zero` in the else arm | 5 | 5 |
| without both `speed` | 77 | 79 |
| `zero` at three later places of the else arm | 3 | 0 at the place used before; others not recorded |

Forms of `PostRender` without an unread value, or with fewer, that were tried and are not exact:
- the texture and screen corners (`u0`...`v1`, `x0`...`y1`) shared by both arms and really passed to `SetWarp`, in place of `zero`: 5 at best;
- 0.002, 0.4, 0.5 and 1.0 as variables that are passed to `SetWarp`: 20 to 167;
- about 340 bodies of `SetWarp` and `SetWarpCount` (order of the stores, place of the count, references, types), on the old best form: none below 3;
- 1,344 single statements added to the old best form: none below 3; about 2,700 added tests on five forms: the exact ones set `zero` by a test whose result is always the same there (`missing`, later also `level`), which is less natural than the committed form;
- one test that sets `zero` by the state, in place of `speed` in the else arm: 22 and 27.

These counts are from a comparison of normalized instructions; the committed form also passes `verify_unit.py`.

**2. Earlier approvals of the same kind** (a value that nothing reads). The closest is `PostRenderAfterOverlays` in this file (approved 2026-12-26, to be reviewed again later): the same three assignments, in a function that does the same work.
Others: `PreRender` of this file (`level`), `Light` (`pairs`), `PlayerObject` (`phase`), `CountdownDisplay` (`part`), `PlayerClimb` (`before`), `Level` (`actor = 0`), `actor_collision_response` (`isTurned`).
Unlike `Light` or `Level`, this is three assignments and not one, and `speed` is a choice with two arms.

**3. What the code does, and a port.** `PostRender` draws the heat haze: it copies the picture, sets two layers of moving distortion, and draws the particles, which shift the picture through an indirect texture.
The three assignments run but change nothing that is drawn. Retail shows that something stood there; the names, the values and the places are guesses. The PS2 game moves the warp there when the state is 1, which is the reason for the test of the state.
A port can drop both `speed` blocks and the `zero = 0.0f;` before `getViewMatrix`.

**Decision:** open.
