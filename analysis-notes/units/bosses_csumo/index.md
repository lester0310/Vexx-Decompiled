---
unit: game/bosses_csumo
symbol: EnterStunnedMode
status: matched
score: 166/166
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, const-local-pool-order]
---

# EnterStunnedMode

## Attempts

- 2026-12-21: matched 166/166 (`Bosses::CSumo::EnterStunnedMode`).
  - `const float distance` and `const float turnRate`, declared around `Normalize()`, give
    the pool order and place the `lis` for 10.0 ahead of the next call.
  - The stun time is a value/spread pair with an inline `Get()`.
  - `-mps-float`, literals, own `.rodata` `0x80281A38..0x80281A4C`.

## Blockers

- None (resolved 2026-12-21).
