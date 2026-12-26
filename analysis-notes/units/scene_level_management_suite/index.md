---
unit: game/scene_level_management_suite
symbol: scene_level_management_suite
status: pending
score: 59/66
updated: 2026-12-24
levers: []
---

# scene_level_management_suite

## Summary

Level, histories, controllers and file manager (0x80044584-0x80052340). The suite holds many original files, so splitting by file is the route to promotion. The score above is the suite
source in the build. The sources below are written but not split and not in `configure.py`, so they do not count yet.

## New sources, compared with the retail suite object (2026-12-23)

CONST means equal except that constants are addressed through the new file's own `.rodata`, which a split should fix.
Measure again with `python3 tools/diff/range_check.py <suite> src/game/<source>.cpp -mps-float`. It also compares the constants' values. The notes call an earlier copy of it `rangecheck.py`.

| Source in `src/game/` | Exact | CONST | Not exact | Details |
|---|---|---|---|---|
| game_controllers, history | 30 | 8 | 3 | [note](2026-12-23-level_front.md) |
| level_tail | 80 | 0 | 4 | [note](2026-12-23-level_tail.md) |

Not written: 0x80046F80-0x80050268 (`CLevel`), and the gaps listed in the notes.

## Attempts

- 2026-12-23: ten agents wrote the sources above, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 7/227.
- 2026-12-24: split. These files have their own units now, checked by `verify_unit.py` and the report: game_controllers_front (0x80044584-0x80044618); game_controllers (0x80044618-0x80044A4C); save_files_front (0x80044A4C-0x80045EFC); history (0x80045EFC-0x80046F80); level_tail (0x80050620-0x80052340). This unit keeps the rest.
  `game_controllers` is 17/17; only its constants stop it: retail has the unused message "Blocking on an async load for CRC=%x." at 0x80259A24, from code that was removed.
- 2026-12-24: front part of Level.cpp (0x80046F80-0x80050620, 66 functions): 2 to 59 exact by `tools/match/check.py`, 0 constants differ, lint 0 blocking. The unit now uses `-mps-float` like `level_tail`. All functions have a body.
  Level.cpp is one original file from 0x80046F80 to 0x80052670: `fn_80052644` in `level_fragments_suite` is its `_GLOBAL_.I`, which calls the static initializer `fn_80050530`.
  So our object has one extra function (`_GLOBAL_.I...`) until the parts are one unit. It also owns `.bss` 0x80303A04-0x803078D0 (0x3ECC bytes, the same size as ours), which `splits.txt` does not list yet.

### Open functions (instructions, different)

- `fn_80047188` Reset (544, 4): only two stack slots of saved addresses are swapped: retail keeps `&performances` (404) at 184(r1) and the third zero for `fill` at 188(r1). Tried: a named object for `new`, other places of
  `word360`, a reference for the member, a `Fill` template, return types. Best idea: one more or one fewer use of the address of `performances` changes the priority.
- `fn_8004AEA4` (251, 3): `extsb r0,r0; cmpwi r0,0`, ours `extsb.`; the first `push_back` is not merged with the other one. About 30 forms of the test and the insertion tried. Best idea: the order goes through an `int` parameter.
- `LoadPreCacheFiles` (87, 6): retail computes `&files` for each call (`addi r3,r1,264`) and keeps `&name` in r30; ours keeps `&files`. Tried: `Add`/`Append` inlines, named pointers, return types. Best idea: `files` is filled by an
  inline function that has its own local, or the string is created by a helper.
- `fn_8004F94C` (46, 6): code exact, but retail reserves 8 more bytes of the stack. `char unused[5]` makes it exact (8 bytes in an 8-byte array do not get a slot). Not committed, it needs an approval.
- `fn_8004F6CC` (160, 29): the clock. Retail keeps `&clock->time` in r31 for minutes and hours, reads seconds through `clock`, and copies r31 to r28 for the loop. Tried: `Now()` as method of the clock or of the time, local references and pointers,
  `abs` and `if` (`abs` is right). With a reference in `Now()` and `time` in both copies: 30 different, and the frame is right. Best idea: a reference in `Now()`, but `clock->time` in both copies without an extra saved register.
- `CLevel::Render` (194, 25): retail reserves 880 more bytes of the stack, twice the size of a `View`. With `char unused[880]` 7 differences are left: r31 holds the 0 for `currentCamera`, and the iterator gets a 0 before its first value.
  Two real `View` locals add constructor calls (78 different). Not committed, it needs an approval; first find the last 7.
- 2026-12-24: 59 of 66, now also with exact branch targets. Six functions that were counted as exact had one branch 4 bytes too far (`RenderActor`, `UpdateActor`): retail tests a copy of the index
  (`int index = renderIndex;` in a small inline function), so the compiler does not join the two tests. Without the copy the jump skips the second test. Four `ha` relocations in `config.yml` for the two update functions.
- 2026-12-24: `fn_8004EDAC` 2 to 0 with `damaged = 1;` after `TakeDamage` (PS2 order). 60 of 66 (`check.py`).
- 2026-12-24: .rodata range is 0x80259E00-0x8025A498 (shared with `level_tail`; joining plan in `level_tail/index.md`). The order of our constants now equals retail, except for those that belong to `level_tail`
  (0x8025A210, A37C, A38C) and the unread 1e30 and 0.0 at 0x8025A48C. Levers: `CreateLevelActor` and `ReportAtrBytes` are inline functions, `lbl_802A4A64 = "\001ati"` is defined after `fn_80047188`.
- 2026-12-24 (second pass): 59 to 62 of 66 by `tools/match/check.py`, 97 constants agree.
  - Exact now: `LoadPreCacheFiles` (`Strings` derives from the vector, its inline constructor calls the vector's; `files.Add(name)`), `fn_80047188` (the parameter has the type `LevelObject*`; the extra
    pseudo of a cast copy moved one bucket of the gcse hash table and swapped two spill slots), `fn_8004F6CC` (reference in `Now()`, second time read through a small object; also a real error: the
    direction was `now - target`, retail has `target - now`).
  - `fn_8004AEA4` 3 to 1 of 251, branch targets right (`UpdatesEarly(actor)` for the first test). Left: retail jumps from the first `push_back` to the `bl` of the last one. In our dump the last call is followed by
    `(use (const_int 0))`, which flow adds when a call ends a block. So in retail a block with deleted code stood after the first insertion. About 45 forms tried.
  - `CLevel::Render` 25 to 19 of 194: one `camera` variable for all loops, set to 0 at the top, and `HasCamera` as one `return`. Left: 880 unknown bytes of stack, and the 0 that the default constructor of the iterator
    stores (retail keeps this dead store). Measured with `char unused[880]` (not in the source): only that store is missing. About 60 forms of the iterator tried.
  - `fn_8004EDAC` 2 of 158, same as `fn_8005191C`: about 45 more forms (wrapper functions and classes, types of the last parameter, return type of `TakeDamage` and of the constructor). All 2 or worse.
  - `fn_8004F94C`: unchanged, needs a decision about 8 unused bytes.
- 2026-12-24 (Fable pass): 63 of 66 before and after by `tools/match/check.py` (`fn_8004AEA4` 1 of 251, `CLevel::Render` 19 of 194, `fn_8004F94C` 6 of 46). No source change; about 30 forms measured with `tools/search/variants.py`.
  - `fn_8004F94C`: the 8 bytes are one small object that lives in memory and has no instructions. Measured, each alone before the loop: a local of a class with an empty destructor (`struct Guard { ~Guard() {} }; Guard g;`) 0 of 46;
    the same with only a user copy constructor 0 of 46; the same inside an inline function 0 of 46; a class with only a constructor, `Vector3`-like 12 bytes, `ClockTime`, `char[4]`, `char[9]`, `char[12]`, an unused `(int)before->seconds`,
    `level->clock->Now()`: all 6 of 46 (arrays of 9 or more bytes round to 16 and give a frame of 48). The PS2 function walks the whole actor tree with a separately declared `CActorTree::CConstDeepIterator it;`
    (`it = begin()` is a copy from a temporary at sp+56 to sp+52). A left-over `DeepIterator it;` gives 0 of 46 only when `DeepIterator` gets a destructor or a copy constructor, and that breaks four or five exact functions
    (`fn_8004F3FC`, `fn_800501B4`, `fn_80050268`, `fn_80050388`, `fn_80048A94`), so the object is of another class. Which class is not known: every form that matches is a guess, nothing is in the source.
  - `CLevel::Render`: PS2 `Render__6CLevelFv` has a 64-byte frame and the iterator in a register, so the 880 bytes and the iterator in memory are GameCube only. Measured with `char unused[880]` (not in the source): 1 of 194 with the array
    at the top or just before the iterator; 13 with the array after the iterator, so the 880 bytes were allocated before the iterator. A copy constructor or destructor on `CameraReverseIterator` changes nothing.
    The dead store `stw r31,888(r1)` is deleted in our build by flow (insn 140 is intact in the cse, loop and cse2 dumps and is a deleted note in the flow dump), although the read of `cameras.last` stands between the two stores. So in retail the two stores
    were not the same memory rtx for flow, or a block boundary or a call stood between them. Tried without result: a 4-byte object of another type in a block before the iterator that shares its slot (store still deleted),
    the iterator as the last member of an 884-byte object (36 different). View is 440 bytes with an out-of-line constructor and destructor (`fn_8004C7D0` calls both), so two real views need code that was unreachable.
    Best idea: an inline function with a `View` local (like `BeginRender` with a constant argument) expanded twice in a place where its body is dead, in front of the declaration of the iterator.
  - `fn_8004AEA4`: not worked on in this pass beyond reading: retail cross-jumps the first `push_back` to the `bl` of the last one (`b @3c8`), ours keeps two calls.
- 2026-12-24 (Fable pass 2): 63 of 66 before and after by `tools/match/check.py`. No source change: both functions match only with code that never runs or has no effect, so both are reported, not committed. About 35 forms measured.
  - `fn_8004AEA4` (1 of 251), mechanism found. gcse and flow put a `(use (const_int 0))` after a call that is directly followed by a label (`find_basic_blocks`). jump2 cross-jumps `bl; b END` with the `bl` before `END` only when both
    calls have this `use` (the last insertion always has it: the continue label follows). So in retail a used label stood after the first `push_back` when gcse ran, and something that was not trivially dead stood between that label and the
    jump to the loop end; flow deleted it later. Measured, each after `InsertByOrder(level->earlyActors, actor);` in the `then` branch only: `actor = 0;` 0 of 251, `actor = *it;` 0, `early = false;` (with `bool early = UpdatesEarly(actor)`) 0.
    The same after the late insertion: 2; after both: 250 instructions (both merged); after the whole `if`/`else`: 2 (the late one is merged, the mirror image). Without effect, 1 as before: an unused `int dead = actor->timeKind;` (trivially dead,
    deleted before gcse), `inserted = 1;` after `push_back` inside `InsertByOrder` (it stands before the label), `continue` after either insertion, an inline `AddSorted` with an early `return`, `InsertByOrder` returning `inserted` (with `?:` or `if`: 5).
    Worse: two separate `if`s (93 to 109), a `bool AddEarly()` wrapper (94 to 96), an unreachable loop after the early insertion (2, 253 instructions).
    PS2 `UpdateRegularActors` (CodeWarrior) has the same `if (order) { if (order < 0) early else late } else { update; if (order < 0) early }` and shows no extra statement. Which variable the original set after the early insertion is not known.
    Best idea: a local that the update branch reads (a flag or the order) and that the early branch sets as its last statement.
  - `fn_8004F94C` (6 of 46): the PS2 body, left unreachable, gives 0 of 46. PS2 `TriggerClockEvents` is the walk over the actor tree with `CActorTree::CConstDeepIterator` (our `DeepIterator`) that sends events 3 and 4; GameCube walks `timedActors`.
    Measured after the list loop: `return;` and `for (DeepIterator it(level->actors->First()); it.HasMore(); ++it) { CActor* actor = it.actor; actor->HandleEvent(3, 0, before); actor->HandleEvent(4, 0, before); }` 0 of 46; the same under `if (0)` 0;
    with `DeepIteratorAll` 0; with an empty loop body 0; only the declaration, or the declaration and `++it`, after `return`: 6 (the loop is needed, as in the playbook row "Unreachable code after a `return`, with a loop in it").
    No class needs a destructor or copy constructor for this, and no exact function changes. It is code that never runs, so it needs an approval like the stand-in block of `HandleFootSphereCollision`; the class and the body are the PS2 ones, only the place (after a `return`) is inferred.
    The same lever may explain the 880 bytes of `CLevel::Render` (two `View` objects in unreachable code with a loop); not measured.
- 2026-12-24 (Fable pass 3, `CLevel::Render` only): 63 of 66 before and after, no source change. 51 forms measured with `tools/search/variants.py` (variant files were under `build/tmp/render/`, not kept), dumps read with `-da`.
  - The 880 bytes: two `View` locals in ONE block that is compiled away give the retail frame and offsets (1 of 194 left), wherever the block stands (before or after the iterator), with or without a loop in it:
    `if (0) { View a; View b; ... }`, `if (SplitScreen()) { ... }` with `inline bool SplitScreen() { return false; }`, `for (int i = 0; i < SplitCount(); ++i) { View a; View b; ... }`, `View views[2]`. Two blocks with one `View` each share the slot (frame 472, 19 left).
    So the place of the two views in the function cannot be read from the frame. PS2 `Render__6CLevelFv` has the same calls in the same order and no view (frame 64); nothing in PS2 names what GameCube compiled away. All of this is a guess: not in the source.
  - The dead store `stw r31,888(r1)`: SN's `flow.c` (`GC source code/NGC_GNU_SRC/NGC/gcc/flow.c`, `mem_set_list`) deletes a store when a later store of the same block has an `rtx_equal_p` address, unless between them stands a call, a label, or a read that may alias.
    A read through `level` or `cameras` never aliases the stack (its base is the argument); a read through a pointer that was itself loaded from memory does. Measured: `Camera* first = cameras[0];` (used later) between the constructor and `it.position = cameras.last` keeps the store (but adds code).
    Kept as well, with 194 instructions: the store in both arms of the `if` in front (`if (...) { Setup(...); it.position = 0; } else { it.position = 0; }`, joined by cross-jumping in jump2). But then the store stands before `lwz r0,8(r29)` and `level`/`camera` swap `r30`/`r31` (56 differ);
    every form that kept the store so far swaps these two, so the retail store costs the allocator nothing: a second test for a future form.
  - Why unreachable code does not help here: an `if (0)` block with a loop is still there after jump1 and cse1 (its `NOTE_INSN_LOOP_END` ends the cse1 block, so a store through a reference made before it stays `(mem (reg))` after cse1), but gcse deletes the unreachable blocks,
    the jump before cse2 deletes the label, and cse2 (which ignores loop notes) turns the address into `(plus r31 888)` again. At flow both stores are in one block with equal addresses. A label can only survive to flow when it loses its last use in cse2 without a changed jump, or in `thread_jumps` (toplev.c runs no jump pass after them).
  - Without effect (1 of 194, with the 880 bytes): `it = CameraReverseIterator(cameras.last)`, an `operator=`, an inline `RBegin(cameras)` by value, `it = cameras.last` by conversion, an inline `Start(it, cameras)` by reference, a reference variable `CameraReverseIterator& r = it` (alone, or with a dead loop behind it),
    an inline `Ref(it)`, `(++it).position = ...`, the init moved in front of the `for`, an empty `do { } while (0)`, a dead loop or dead `if` between declaration and loop. Worse: a copy constructor (a temporary at 896, frame 920, 8 differ), a self-assignment test (85), the declaration in front of the `if` (56: the store moves before the call),
    the reference used for all three loops (10: the address gets `r27`).
  - Best next idea: a conditional jump that `thread_jumps` redirects after cse2, so that the label between `CameraReverseIterator it;` and the loop is unused but still there at flow (jump2 removes it, sched2 then puts `lwz` and `li` in front of the store as in retail).
    That is two tests of the same value with nothing between them, the first jumping to the second; look for it together with the two views, since both are GameCube only.
- 2026-12-25: the PS2 loop after a `return` in `fn_8004F94C` approved by the project owner and in the source: 0 of 46, unit 64 of 66. Open: `fn_8004AEA4` (1), `CLevel::Render` (19).
- 2026-12-26: **`Level.cpp` is one original file**: this unit, `level_tail` and `level_inline_functions` (0x80046F80-0x80052670, 172 functions). `_GLOBAL_.I` at the end calls `__sinit` at 0x80050530, and the constants of the three interleave.
  The joined file (kept as `build/tmp/level_join.patch` in the work tree `par-world`, git-ignored) was built and linked from source, all gates passed: 172 of 172, `main.dol` OK, `complete_data` +17,764 (706,248 to 724,012). It is **not in the tree**, because two functions need a form that needs an approval. The form of each, and the result without it:
  - `UpdateRegularActors`: `actor = 0;` after the early insertion (nothing reads it): exact; without it 1008 bytes, not 1004. About 20 other forms: 1 to 70 different.
  - `CLevel::Render`: `char unused[880];`: exact; without it 19 of 194 differ (stack offsets only). 877, 879 and 880 bytes are equal to retail, 872 and 881 are not. Two `View` objects in a block that never runs give the same.
  - The dead store of `CLevel::Render` is solved in ordinary code (in the tree): `cameras = 0`, later `cameras = &level->m_cameras`. See the playbook, "A dead store that retail keeps".
  - `.rodata` of the file: 0x80259E00-0x8025A498 (0x80259DFC is only padding). Nothing reads 0x8025A370 (0.0), 0x8025A48C (1e30) and 0x8025A490 (0.0). 0x8025A498-0x8025A530 are the header strings of a file without code: `level_constants.cpp`.
  - For the join: `Flags` must be declared in the class and defined under its retail name (calls stay), and dtk misses two `lis` at 0x8004AEF4 and 0x8004AF04 (`add_relocations`, `ha`, `lbl_8025A350`).
