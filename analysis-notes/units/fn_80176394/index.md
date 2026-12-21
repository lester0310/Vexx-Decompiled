---
unit: game/fn_80176394
symbol: fn_80176394
status: matched
score: 203/203
updated: 2026-12-21
levers: [NoMode inline, chained zero, lengthSquared reuse, -mps-float]
---

# fn_80176394

## Attempts

- 2026-12-21: 203/203. `-mps-float`, own `.rodata` 0x8027A4EC-0x8027A500.
- The mode test needs a separate `bool NoMode()` inline. Testing `m_mode != 0` directly drops
  the `subfic/adde` pair and the shared cr7 result.
- In `Normalize`, the second `x_1oversqrt__Ff` result goes back into `lengthSquared`; a new
  `inverse` local takes f1 for one of the products.
- Velocity is cleared with `x = y = z = 0.0f`. `direction.Yaw()` as an inline method makes the
  z load go through the saved pointer; a direct `x_atan2__Fff(direction.x, direction.z)` does not.

## Blockers

- None (resolved 2026-12-21).
