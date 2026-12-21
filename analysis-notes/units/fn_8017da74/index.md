---
unit: game/fn_8017da74
symbol: fn_8017DA74
status: matched
score: 313/313
updated: 2026-12-21
levers: [SetLength returns length > 0, switch for a mode range, -mps-float, own rodata]
---

# fn_8017DA74

## Attempts

- 2026-12-21: rewritten with a real class layout. `SetLength` must return `length > 0.0f` (see
  `fn_8017d100`); its zero is then reused for the vertical speed after the two mode changes. The mode
  range 33 to 35 is a `switch`, because an `if` with both limits is folded into one unsigned compare.
  The head-on flag is set before the `ForwardInWorld` call. The merged symbol at 0x8027A71C was split
  in `symbols.txt`. `verify_unit.py` → `313/313`.

## Blockers

- None (resolved 2026-12-21).
