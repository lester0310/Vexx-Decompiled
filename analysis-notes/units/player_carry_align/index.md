---
unit: game/player_carry_align
symbol: fn_801847CC
status: matched
score: 239/239
updated: 2026-12-21
levers: [-mps-float, direct handler addresses, own rodata, symbol fixup]
---

# fn_801847CC

## Attempts

- 2026-12-21: rewritten as the player's action setup (19 handler registrations). The handlers must be
  passed straight to `fn_800D62B8`; an inline wrapper puts their addresses in a register. The zero
  vector is an unnamed `vector3(0, 0, 0)`. Three constants belong to `player_interact_switch.cpp` and
  stay `extern`. `verify_unit.py` → `239/239`.

## Blockers

- None (resolved 2026-12-21).
