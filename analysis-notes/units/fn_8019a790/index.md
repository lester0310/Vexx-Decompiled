---
unit: game/fn_8019a790
symbol: fn_8019A790
status: matched
score: 181/181
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, callee-return-type]
---

# fn_8019A790

## Attempts

- 2026-12-21: matched 181/181. PS2 name (medium): `CRex::Patrol`.
  - `m_direction.Set(dx, 0.0f, dz)` followed by the shared `Normalize`.
  - `fn_800756FC` returns `int`; declaring it `void` swaps two argument moves.
  - The path shift loop is `for (i = 1; i < 4; i++) path[i - 1] = path[i];`.
  - `-mps-float`, literals, own `.rodata` `0x8027D4F0..0x8027D4F8`.

## Blockers

- None (resolved 2026-12-21).
