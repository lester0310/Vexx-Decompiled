---
unit: game/fn_8019da14
symbol: fn_8019DA14
status: matched
score: 286/286
updated: 2026-12-21
levers: [mps-float, constant-pool-order, local-const-pool-order, real-virtuals]
---

# fn_8019DA14

## Attempts

- 2026-12-21: matched 286/286.
  - `.rodata` order is 0.5 then 0.0, but the code reaches 0.0 first. A `const float`
    local declared at the top enters 0.5 into the pool first; its uses still fold to
    the literal. A file-scope `static const float` folds with no pool entry, and a
    non-const local changes the load placement.
  - Real virtual methods are needed: a hand-written vtable call evaluates `State()`
    before loading the vtable.
  - `case 57` and `case 58` need separate bodies; shared labels merge into a range test.
  - The team test is an `int` mask (`1 << (team - 1)`), not a bool.
  - `OnDamage` takes the float before the int (`fmr f1` before `mr r5`).
  - `-mps-float`, own `.rodata` `0x8027D8AC..0x8027D8B4`.

## Blockers

- None (resolved 2026-12-21).
