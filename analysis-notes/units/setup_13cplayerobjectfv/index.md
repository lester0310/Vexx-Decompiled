---
unit: game/setup_13cplayerobjectfv
symbol: Setup__13CPlayerObjectFv
status: matched
score: 371/371
updated: 2026-12-21
levers: [rotations returned by value from two returns, Stop() on the trail member, reference to the sight member, own rodata from the second constant]
---

# Setup__13CPlayerObjectFv

## Attempts

- 2026-12-21: rewritten with real classes. Levers: `Rotations()` returns by value from two return statements
  and `BuildAngles` is declared returning `radian3`, so the angles go straight into one shared slot; the
  heading and the mass are computed into locals before the constants are loaded; `link` and `SpawnActor` are
  declared returning a value, which fixes the order of their argument moves.
- The strings and the 0.0 at 0x80279E3C-0x80279E9F start 4 bytes off an 8-byte boundary while the object holds a
  double, so the split starts at 0x80279EA0. `verify_unit.py` → `371/371`.

## Blockers

- None (resolved 2026-12-21).
