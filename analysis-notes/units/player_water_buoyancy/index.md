---
unit: game/player_water_buoyancy
symbol: fn_80178534
status: matched
score: 159/159
updated: 2026-12-21
levers: [variadic list calls, own rodata]
---

# fn_80178534

## Attempts

- 2026-12-21: 159/159. Own `.rodata` 0x8027A584-0x8027A590.
- Reuses the actor list types from `fn_8017ed88` (`begin`, `end`, `erase` declared variadic).
- `m_inWater` (2836) is set before `m_enteringWater` (2832) in source; the scheduler swaps them.

## Blockers

- None (resolved 2026-12-21).
