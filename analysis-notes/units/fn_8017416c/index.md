---
unit: game/fn_8017416c
symbol: fn_8017416C
status: matched
score: 216/216
updated: 2026-12-21
levers: [struct return, matrix evaluated before point address, temp slots]
---

# fn_8017416C

## Attempts

- 2026-12-21: 216/216. Own `.rodata` 0x8027A448-0x8027A44C.
- Writing `actor->WorldMatrix().Transform(offset)` at the call site makes GCC take the offset's
  address after the matrix refresh, as retail does. A `LocalToWorld(offset)` wrapper takes it
  before, and scores 250.
- The middle point is one expression, `(Left() + Right()) * 0.5f`, and the function returns a
  named `result`; both fix the temporary slots and the final integer copy.

## Blockers

- None (resolved 2026-12-21).
