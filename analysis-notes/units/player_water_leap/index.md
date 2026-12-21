---
unit: game/player_water_leap
symbol: fn_80179238
status: matched
score: 180/180
updated: 2026-12-21
levers: [real class layout, inline Abs]
---

# fn_80179238

## Attempts

- 2026-12-21: 180/180. Own `.rodata` 0x8027A5F0-0x8027A600.
- The two pole ends set `y` from the player and then add `Abs(offset.y)` in a second statement;
  one combined expression is two instructions short.
- `m_pole` is stored first in source, then `m_enteringWater` and `m_inWater`.

## Blockers

- None (resolved 2026-12-21).
