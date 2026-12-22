---
unit: game/fn_80165884
symbol: fn_80165884
status: matched
score: 459/459
updated: 2026-12-21
levers: [const references to external factor and limit, Min by value, explicit if/else zero check, bool setter, -mps-float, own rodata for the double only]
---

# fn_80165884

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: the factor and the limit are bound to
  `const float&` before the direction is normalised, and reach the min through a by-value `Min`; the
  zero check is an `if`/`else` that assigns both ways, because a ternary flips once 0.0 is external;
  `SetFlag(bool)` shares its `1` with the following `IsPlayer()` result. `verify_unit.py` → `459/459`.
- Owning 0x80276F98-0x80276FB0 also matches the code and the bytes, but the link fails with exit code
  99 and no message: the 4 zero bytes left at 0x80276F94 (the 0.0 constant) are dropped as padding, so
  `lbl_80276F94` is undefined.

## Blockers

- None (resolved 2026-12-21).
