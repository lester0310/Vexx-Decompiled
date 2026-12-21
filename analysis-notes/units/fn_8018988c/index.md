---
unit: game/fn_8018988c
symbol: fn_8018988C
status: matched
score: 214/214
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, inline-method, named-constant-pool-order]
---

# fn_8018988C

## Attempts

- 2026-12-21: matched 214/214. First-person look: turns the stick into yaw and pitch, then places the eye and camera target.
  - The whole stick-reading block is an inline method (`Look(elapsed)`). Written in
    the function body, one store stayed on the wrong side of the next constant load.
  - `yawRate` and `pitchRate` are locals read before each stick test; the steps are
    stored by `if/else` and then reloaded.
  - `const float forward = -1.0f` before the pitch clamp gives the retail pool order.
  - `-mps-float`, literals, own `.rodata` `0x8027C334..0x8027C350`.

## Blockers

- None (resolved 2026-12-21).
