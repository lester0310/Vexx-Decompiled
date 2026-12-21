---
unit: game/player_uppercut
symbol: fn_80182058
status: matched
score: 141/141
updated: 2026-12-21
levers: [const float reference as compare limit, -mps-float, shared rodata]
---

# fn_80182058

## Attempts

- 2026-12-21: 141/141. `-mps-float`; the constants are read through `extern const float` symbols, so
  the unit has no `.rodata` split.
- **Lever:** `const float& limit = lbl_8027BFF0;` before a comparison whose left side makes a call.
  Retail computes the address of the 5.0 before the call and loads it afterwards; a literal is
  addressed and loaded after the call.

## Blockers

- None (resolved 2026-12-21).
