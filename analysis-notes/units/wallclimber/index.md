---
unit: game/wall_climber
symbol: 0x801E87E0-0x801E9718
status: matched
score: 10/10
updated: 2026-12-24
levers: [named-constants-pool-order, two-arms-cross-jump]
---

# wall_climber

## Summary

The hold of the player on a wall (`CWallClimber`; the PS2 version suggests `CanGrab`, `CanGrabNearby`, `Move`, `Start`). Joined on 2026-12-24 from
[`wall_climber_move`](../wall_climber_move/index.md), `wall_climber_vectors` and [`wall_climber_attach`](../wall_climber_attach/index.md), which hold the earlier history.
It owns `.rodata` 0x80287528-0x802875B0: the constants of the three parts in address order, with the debug string "Blocking on an async load" at 0x80287564.

## Attempts

- 2026-12-24: **`fn_801E87E0` 91/91.** Each arm of `isForward` makes its own comparison, and the result goes to a named variable. The compiler merges the arms after the
  register allocation, so the variable lives in two blocks and gets `r3`. With one comparison after the choice of the limit it is written to `r11` at once (3 differ).
- 2026-12-24: **`fn_801E8C94` 393/393** (from 11). The factors 1.05, 3, 0.05 and 0.95 are named `const float` locals, declared before the first use of 0.01. The load of 0.95 then leaves the last
  block, the life of the normal's address is 30 instructions and not 33, and it is allocated before the address of `hit`. The sign was in `.rodata`: retail stores 0.01 after the four others.
  The former `extern const float kWallGap` (defined after the function) gave the right order of the pool but not the code. The same in `fn_801E894C`: `reach = 4.0f` is named, so -1 comes after it.
- 2026-12-24: joined, because the `double` -0.01 at 0x802875A0 needs an 8-byte aligned start and only 0x80287528 has one.
- Not certain: `fn_801E92B8(int, int)` and `fn_801E96EC` look like the static initializer of `lbl_8031ECF4` and its `_GLOBAL_.I`, with small functions between them. That is the pattern of
  `-finline-functions` (see `fn_8018f87c`). They match as normal functions, so no flag was changed.

The source file was `wall_climber.cpp` until 2026-12-26; it is `WallClimber.cpp` now.
- 2026-12-26: owns `.bss` 0x8031ECF4-0x8031ED00, `CWallClimber::m_YAxis` (name from the PS2 build). Memory type without a constructor, because the hand-written initializer sets it. `main.dol` OK.
