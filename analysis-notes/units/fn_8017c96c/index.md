---
unit: game/fn_8017c96c
symbol: fn_8017C96C
status: matched
score: 187/187
updated: 2026-12-21
levers: [-mps-float, shared 0.0 local, rodata split]
---

# fn_8017C96C

## Attempts

- 2026-12-21: 187/187. `-mps-float`, own `.rodata` 0x8027A6E0-0x8027A6E8. The probe radius is a
  non-const `float radius = 0.0f` declared after `SetLength`; a `const float` or literal is
  re-materialised at every call instead of staying in f31.
- Each probe is a separate `if (!hit) return 0;`. A nested or `&&` form gives a different tail.

## Blockers

- None (resolved 2026-12-21).
