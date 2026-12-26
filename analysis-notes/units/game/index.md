---
unit: game/game_main_loop
symbol: QuagMain__FiPPc .. 0x8004448C (126 functions)
status: matched
score: 126/126 functions byte-exact
updated: 2026-12-21
levers: [mps-float, split, real copy assignment, stl-style reverse loop, float literal owns rodata]
---

# game_main_loop

## Attempts

- 2026-12-21: split from `platform_game_main_loop_suite` at `QuagMain` (0x8003FAC8), because this half is built with
  `-mps-float` and the runtime half is not. 126/126 with both fake stack pads removed. History before the split:
  [platform_game_main_loop_suite](../platform_game_main_loop_suite/index.md).
- 2026-12-21: **promoted**, 126/126, DOL SHA-1 OK, `.rodata` 0x80259634-0x80259638. The fake code that remained was
  replaced by what it stood for:
  - The `volatile` word-by-word copies -> `LevelCreationInfo` (two strings, ten options) and its ordinary copy and assignment.
  - `volatile` iterator store in `fn_800405DC` -> `for (it = list.rbegin(); it != list.rend(); ++it)`.
  - `volatile` store in `fn_80041BB0` -> the time scale is a member of an 8-byte object, not a lone `float`.
  - one-pass `do { } while (false)` in `fn_800417F8` -> a `0.0f` literal instead of an extern constant.
  - shared `zero` in `fn_8003FE5C` -> `resetResource(self, 0)`, the same free-and-replace every member uses.
- 2026-12-26: the file owns more of its data: .rodata 0x802592A4-0x8025999C (was 0x80259634-0x8025999C); .bss 0x803038D8-0x803039FC. `verify_unit.py` -> 126/126 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method table of CGame; the table unit owns the bytes and symfix compares them with retail. Most bodies are still extern "C" functions. __vt__5CGame covered two tables: the second (lbl_802A8340, 0x38, pure virtuals) has no known class. `verify_unit.py --all`: 126 of 126 functions exact.

## Quirks kept

- `fn_800417F8` sets `tick = 1` on both paths and then tests it. The test is in the retail code (`li r0,1; cmpwi r0,0`);
  the original expression behind it is not known.

The source file was `game_main_loop.cpp` until 2026-12-26; it is `Game.cpp` now.
