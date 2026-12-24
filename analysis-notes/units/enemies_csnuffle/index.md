---
unit: game/enemies_csnuffle
symbol: fn_801C356C
status: pending
score: 108/112
updated: 2026-12-23
levers: []
---

# enemies_csnuffle — fn_801C356C (AdvanceSuck)

## Summary

`fn_801C356C` (112 B) zeroes 24 floats at offsets 0–92 of `this`
(constant `0.0f`, loaded once). On branch `night/enemies_csnuffle-advance-suck`
it is a near-match: all 24 stores in retail order, missing only the
prologue copy `mr r11, r3` (stores use `r3` instead of `r11`).

## Attempts

- 2026-12-23: Replaced empty stub with unrolled `float*` assignments
  `a[0..22] = 0.0f; a[23] = 0.0f;` (source order 0..23, compiler
  schedules the offset-92 store first). `verify_unit.py game/enemies_csnuffle
  --symbol fn_801C356C` → `FAIL fn_801C356C size 108/112`.
  Tried and ruled out: `a[23]` first (emits 88, 92, 0…84), `char*`
  offsets, `SuckState` struct, inline helper, `p++` walk (`stfsu`),
  extra `actor`/`dt` parameters with `(void)` casts — none emits
  `mr r11, r3`.

## Blockers

- One instruction: the `this` copy `mr r11, r3`. Playbook row 101
  (fresh pseudo via inline helper) did not reproduce it here.

## Sources

- Retail disassembly: `build/GJXP51/asm/auto_01_801B0590_text.s`
  (`fn_801C356C`).
