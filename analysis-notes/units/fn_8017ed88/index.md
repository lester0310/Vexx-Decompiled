---
unit: game/fn_8017ed88
symbol: fn_8017ED88
status: matched
score: 254/254
updated: 2026-12-21
levers: [variadic list calls, inline Reset/Decay methods, -mps-float]
---

# fn_8017ED88

## Attempts

- 2026-12-21: 254/254. `-mps-float`, own `.rodata` 0x8027A788-0x8027A7A0.
- `list::begin`, `end` and `erase` are declared with a trailing `...`, which gives the `crclr` before
  each call. The iterator has no copy constructor and its `operator!=` compares nodes directly.
- `ResetDecay()` and `DecayBreak()` are inline methods. Written out in place, GCC loads the 0.0
  before the store to `m_break` and picks other float registers.
- The symbol fixups for this unit were already in `tools/sym_fixups.json`.

## Blockers

- None (resolved 2026-12-21).
