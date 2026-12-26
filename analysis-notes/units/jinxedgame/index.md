---
unit: game/jinxed_game
symbol: fn_8015402C
status: matched
score: 77/77 functions
updated: 2026-12-22
levers: []
---

# jinxed_game

## Summary

CJinxedGame. ProDG game code.

## Attempts

- 2026-12-22: Split from `jinxed_game_level_suite` along the PS2 class names.
- 77/77, promoted with its own `.rodata` (0x80272D78-0x80273748), `.data` (0x802A78D8-0x802A7910) and `.bss` (0x8031CFA0-0x8031D008). `-mps-float` explains the saved FPR slots of the frames. What each hard function needed: `x_std::string` with a declared copy constructor and `substr` by value (`fn_8015509C`: 8-byte aligned temporaries, no `crclr`); `static const int` lengths and an `else if` chain as in the PS2 build (`ReplacementFont`); `delete settings; settings = 0;` (`Begin`: the parameter register becomes the shared zero), `rumbleIntensity` set last in the settings constructor, and the material id stored by a member function (`GeometryEntry::LoadId`) so that its address is strength reduced; `CurrentMode() == 4 || CurrentMode() == 3` through an inline getter; one accessor call per flag test in the level loops. dtk missed one relocation (0x801551C8), added in `config.yml`. The static initializer `fn_80155D18` is written as a normal function.
- 2026-12-26: The compiler writes the method tables of CJinxedGame, CJinxedGameSettings (INFERRED name), CGamePath, CGamePathNode, CGameNavNode and CGameNavData; the table unit owns the bytes and symfix compares them with retail. All 40 virtual functions of CJinxedGame are real methods. The function at 0x801569DC sits in slot 44, but its name HandleDeleteDataComplete belongs to slot 45 (0x80156ABC): the name looks wrong. Not renamed. `verify_unit.py --all`: 77 of 77 functions exact.

## Blockers

- None recorded.

## Sources

- [older library compiler](../../sessions/2026-12-22-older-library-compiler.md)

The source file was `jinxed_game.cpp` until 2026-12-26; it is `JinxedGame.cpp` now.
