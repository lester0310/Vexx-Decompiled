---
unit: game/fn_80165618
symbol: fn_80165618
status: matched
score: 155/155
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, float-arg-in-f1, real-constructor]
---

# fn_80165618

## Attempts

- 2026-12-21: matched 155/155.
  - The radius (`+4`, default 0.5) looked like a dead load; it is the float argument
    (`f1`) of `fn_800D3DC0`. Its prototype was missing it.
  - `damaged` is `after < before`, not `>`.
  - Declaring the real constructor `CDamageInfo(float, int)` (mangles to the retail
    symbol) fixes the argument schedule; calling it as an `extern "C"` function swaps
    `li r4` and `mr r3`.
  - `SetCollision()` inline gives the `16(r30)` store through the object pointer. The
    event uses an inline constructor. The debug colour is stored a, r, g, b.
  - The PS2 name `CGenerator::Generate` does not fit the code (a melee hit test).
  - `-mps-float`, literals, own `.rodata` `0x80276F8C..0x80276F94`.

## Blockers

- None (resolved 2026-12-21).
