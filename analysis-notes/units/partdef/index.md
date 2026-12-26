---
unit: game/part_def
symbol: part_def
status: matched
score: 17/17
updated: 2026-12-23
levers: [folded-branch-cse-path]
---

# part_def

## Summary

`CPartDef`: constructor, destructor and the getters that turn text into numbers. 0x800946F4-0x800955A4, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `14/17`. The project report counts 16/17, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-load_particle.md).

- 2026-12-23: **Matched, 17/17, DOL SHA-1 OK, no exception.** Constructor 1136 to 1128 bytes and exact: `killTime = Abs(0.0f)` and `randomKillTime = Abs(0.0f)`, as the loader does with the values of the file.
  Each `Abs` of a constant is a branch that cse1 removes, but it still counts for the 10 branches of a cse path. One `Abs` gives 1132 bytes. `Abs` written with `if (v < 0) return -v; return v;` gives 1104.
  `.rodata` 0x80264D58-0x802650A8, `.data` 0x802A4B50-0x802A6260 and `.bss` 0x80308220-0x80308248 are owned. The name getters are inline members after `#pragma implementation`, so they follow the static initializer.
  The table of 256 frames has an error in retail (0.5625 instead of 0.625, 32 words); it is kept. INFERRED: names of the four globals and of `g_TextureNamePattern`, and the unread words 0x80264DC8 and 0x802A625C.

## Blockers

- None.

The source file was `part_def.cpp` until 2026-12-26; it is `PartDef.cpp` now.
