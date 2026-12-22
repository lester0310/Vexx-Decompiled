---
unit: game/player_dive_strike
symbol: fn_8018228C
status: matched
score: 306/306
updated: 2026-12-21
levers: [Min and Max as separate steps, LastPosition accessor, chained zero assignment, two-tier Normalize, -mps-float, own rodata]
---

# fn_8018228C

## Attempts

- 2026-12-21: rewritten with a real class layout; the old source described another function. Levers:
  `x = y = z = 0.0f` gives the store order y, z, x; the clamp is two assignments (`Max`, then `Min`),
  which keeps the extra `fmr`; reading the old position through a `LastPosition()` accessor fixes the
  load order of the subtraction. `verify_unit.py` → `306/306`.

## Blockers

- None (resolved 2026-12-21).
