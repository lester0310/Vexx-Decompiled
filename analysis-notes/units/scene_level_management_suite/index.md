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
