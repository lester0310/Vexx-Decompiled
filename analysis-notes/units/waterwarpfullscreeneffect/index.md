---
unit: game/WaterWarpFullscreenEffect
symbol: WaterWarpFullscreenEffect
status: matched
score: 6/6
updated: 2026-12-26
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
- 2026-12-24 (match/sounds2): **46 to 52 of 58**. Exact now: `fn_8007CC5C`, `fn_8007D2EC`, `fn_8007D648`, `fn_8007F0F4`, `fn_8007F598`, `CSoundInfo::Parse`. The levers are in the playbook (section "2026-12-24: sounds suite").
- 2026-12-24: open `fn_8007F9A8` (8 of 203, was 12). Retail keeps `sound` in `r11` over the loop end (`lwz r0,144(r1); lwz r9,8(r24); mr r11,r0; cmpw r0,r9`): gcse inserts the load at the end of both blocks before the loop test. Ours loads again.
  About 45 forms (loop kinds, iterator helpers, a local copy = 9, address taken early or used after the loop). Next: a loop condition with a second part, or a nested loop, as in the exact `fn_80072F58` of `material_manager`.
- 2026-12-24: open `Update(CGame, CLevel)` (41 of 208, was 47): the same missing gcse insertion of `sound`; the frame and one saved register follow from it. Solve `fn_8007F9A8` first.
- 2026-12-24: open `Update(CMicrophone, CActor)` (9 of 222, was 29). Before `StopAudioObject` retail loads `_g_Game` before `sound`; `addi r5,r1,8` comes before `li r4,0` at the first modulator call. 13 forms of Stop, 7 of the
  modulator, 10 of the pointer. `AudioInstance* audio = sound->audio;` gives 8, not applied. Next: a Stop helper that is a member of the game class.
- 2026-12-24: open `fn_8008004C` (37 of 207, was 48): the velocity is read through `particle->velocity` member by member. Retail also has `self + 4` in `r31` recomputed at the case ends, and `addi r9,r28,16` for the position. About 35 forms of
  position, velocity and loop. Next: the position read through a pointer that is used once more after the copy.
- 2026-12-24: open `fn_8007DE70` (36 of 198). Members set in an inline `Init()` called from the constructor give 26, a search over the store order 21; not applied, the order was found by search only. Retail stores columns to quadCount and loads 0.03
  before the table store. Best with a table store placed by hand: 18. Next: two nested inline constructors, base part first. The PS2 order is columns, rows, pointColumns, pointRows, pointCount, amount, quadCount, depth, oldTarget, red, green, blue, speedScaleX, speedScaleY.
- 2026-12-24: open `fn_8007C52C` (130 of 346): not worked on in this pass.
- 2026-12-24 (match/sounds3): **52 to 57 of 58** (`check.py`; `verify_unit.py`, `order.py` and the image were not run, the unit is not split). `constants.py` lists 9 differences, all of them the names of the function statics of `fn_8007C52C`
  (retail `.bss` 0x80307900-0x8030791C). What solved each function:
  - `fn_8007C52C` (130 to 0): the first material call goes through an inline function with a `float` parameter; `int steps = 16;` stands before the `if (camera)`, so the loop test still exists when gcse runs and no address is
    moved out of the loop; `u0`-`v1` and `endU` are set before `endW` and `endH`.
  - `fn_8007F9A8`, `Update(CMicrophone, CActor)`: `++sound` stands in every case and in `default`, as in the PS2 code, not once after the `switch`. The load in `default` lets PRE keep `sound` over the loop end (`compute_redundant` in `lcm.c`
    skips a value that is not used again later).
  - `Update(CGame, CLevel)`: the same, plus a message class with a base class (`Message(type)`), and `isLooped()`. Both only change the counts of `loop.c` (life of the zero, number of instructions). The base class and the method are INFERRED.
  - `fn_8008004C`: the same, plus `particle->Position().x`, `.y`, `.z` in three separate calls by value (PS2 shows the copies) and a `Velocity()` getter that returns a reference.
- 2026-12-24 (match/sounds3): open `fn_8007DE70` (36 of 198). An initializer list in declaration order (the PS2 store order), with constants or computed counts and four forms of the tail: 38 in all 20 results looked at (96 forms compiled).
  Next, not measured: a part of that order in an inline `Init()`, for all start and end points, the rest in the list or the body (retail loads 0.03 after the integer stores, which fits constants of an inlined body).
- 2026-12-24 (match/sounds4): open `fn_8007DE70` (36 of 198, source not changed). About 2500 forms compiled, none exact. Results:
  - The idea above is measured: all start and end points of `Init()` in PS2 order, constants or computed counts: 26 at best.
  - `Init()` with everything, order columns to quadCount, oldTarget, speedScaleX, speedScaleY, red, green, blue, depth: **21**. Only the place of the vtable store is then wrong (retail has it later), plus the registers that follow
    from it. The order was found by search and differs from the PS2 order, so it is not applied. Assignment helpers and named constants also give 21.
  - Reading (from `alias.c`, `flow.c`, not from a scheduler dump): retail loads the integers first because a later constant load depends on their stores, so that constant has lost its "unchanging" flag (inlined body).
    The vtable store does not have that priority, so it probably stands after the constant loads in the original.
  - Forms that put it there: a second base class with the members (28 at best, 199 instructions: one extra `addi` for the pointer to that base); a class between `CFullscreenEffect` and this one with an inline constructor
    (23 at best, 201 instructions: its own vtable store stays, all 1680 orders tried). `flow.c` removes that first store only if no conflicting load stands between the two; with 3, 3 and 0.03 as parameters it is removed, but 0.03 is then
    loaded before the base constructor (32).
  - Next: a form where the vtable store comes after the inlined constants without a first store. The PS2 constructor has one vtable store, before the members, and no trace of a class in between.
- 2026-12-24 (Fable pass, match/fable-warp): open `fn_8007DE70` (36 of 198, source not changed). Both scheduler dumps read (`-dS -dR -fsched-verbose-6`; `=N` is refused), several thousand orders of a standalone model compiled (not the unit).
  - Second pass on the plain stream (current source): every constant has its own register, so there are no hard-register dependences; all stores have priority 7 and come after all `li`. It cannot give the retail order.
  - Retail reuses registers: `r9` for 3 and the vtable, `r0` for 16 and 255, `r11` for 9 and 64, `r10` for 4 and 128, `f0` for both floats. So the FIRST pass already issued the six integer stores before those four constants were
    loaded, and `stfs 56` before the load of 0.5. The retail order is consistent as the output of the first pass that the second pass leaves alone.
  - `rank_for_schedule` before reload, second rule after priority: the instruction that ends a register's life goes first (`INSN_REG_WEIGHT`). Retail has `stw 40, 48, 52` before `stw 36, 44`, `stw 72` before `stw 68` and
    `stfs 108` before `stfs 104`: in the original stream columns came before rows, pointColumns before pointRows, depth before oldTarget and speedScaleX before speedScaleY. That is the PS2 declaration order, not the order in the source now.
  - The separate `lis` for 0.5 beside `lis r27` is also there in the plain form (insn 818 and 96), so it does not prove an inlined body. What needs one: the load of 0.03 waits for `stw 60` although its `lis` is issued early.
    `alias.c`: a constant load without the unchanging flag has no `MEM_SCALAR_P` either, so it depends on every earlier store through `this`; no form of member store avoids that for the vtable store.
  - Model (`build/tmp/warp/h/harness.py`: plain struct, vtable pointer as a member that can stand anywhere, inline `Init()`, optional plain part before and after): hill climb over the order and the cut points, order of the
    29 instructions only: PS2 order with the vtable store first 28, best found 10 to 12 (vtable store after amount and oldTarget). No order gave 0, so one inline body with both loads is not the original shape.
  - Still open: the vtable chain is issued after `li 0` and `li 255` in retail, so its priority is below 9, and `stb 100/101/102` and `stw 68` come after the load of 0.5. Next: a model with the priority of each instruction as the
    unknown (solve for the dependence sets from the retail order of each unit, `iu` and `lsu` apart), then look for the C++ shape that gives these sets; candidates are two inline bodies (integers, then the rest) around the vtable store.
  - Second round in the unit (51 forms, `build/tmp/warp/v2.py` and `v3.py`, all member pairs in PS2 order; not applied): two inline bodies `InitGrid()` and `InitRest()` 26 to 29 by the place of amount and quadCount; integers inline and
    the rest plain 34 to 38, the reverse 26 to 38; inline `Init(3, 3)` with computed counts 26 (rest inline) or 34 (rest plain), with 0.03 as a third parameter 38; the computed form directly in the body 38 (cse gives the same stream as
    constants); `SetColor(64, 128, 255)` and `SetSpeedScale(0.5f, 0.5f)` after an inline integer part 27 with the scales first and 35 with the colours first, in a plain body 38. Best 26, the value known before.
    `-dS` of the 26 form (`a2`) and the 27 form (`f4`): the vtable chain has priority 17/16/15 and 13/12/11, and its store is issued before the load of 0.03 in both. A member struct with a constructor was not compiled
    (it renames members that other functions use).
- 2026-12-26: The compiler writes the method table of CWaterWarpFullscreenEffect; the table unit owns the bytes and symfix compares them with retail. The unit stays NonMatching: the constructor (160/198) and Simulation (89/97) differ, as before. `verify_unit.py --all`: 4 of 6 functions exact.
- 2026-12-26 (work/open2): **constructor 198/198, 6 of 6 functions, `Matching`.** The grid members (`columns`, `rows`, `pointColumns`, `pointRows`, `pointCount`), `amount` and `quadCount` are **`const` members**, all members set in the
  initializer list in the PS2 order. The first scheduler then has other dependences for these stores, which gives retail's order. Measured with `const` on groups of members (93 forms): grid + amount + quadCount 0 (also with the two speed scales
  `const`); with depth before oldTarget in the body 0, the reverse 2; plus the colours 23; without quadCount 24; without amount 27; grid alone 25. That the members were `const` is INFERRED, but nothing ever changes them.
  Before that, also measured: references or pointers in inline `Init` functions over every start and end point in three orders (819 forms) 26 at best, store helpers for each type (810 forms) 36 to 38.
  The rest was data: the strings of `x_debug.hpp`, 255 and the pi of the constructor (`3.1415927f`, not `3.141593f`).

## Blockers

None.

## Sources

- Range split out of `scene_materials_navigation_suite` on 2026-12-23: [its history](../scene_materials_navigation_suite/index.md).
- 2026-12-26: `scene_post_processing_sounds_suite` was split into its original files. The constructor of `CWaterWarpFullscreenEffect` is still open, so only this file (6 functions) stays
  `NonMatching`. `PrismEdgedBlurFullscreenEffect`, `RadialBlurFullscreenEffect`, `SuckHoleFullscreenEffect`, `SoundInfo`, `SoundManager` and `SoundsA` (52 functions) are `Matching` and own their constants now.
  - `Display` of the prism effect: a named constant `one = 1.0f` before the conversions of `width` and `height` gives retail's order of the constants (344 to 346 of 346).
