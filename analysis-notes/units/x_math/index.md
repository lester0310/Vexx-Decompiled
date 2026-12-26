---
unit: game/x_math
symbol: x_math
status: matched
score: 31/31
updated: 2026-12-21
levers: [rodata-ownership, dropped-function-constants, separate-variable-register-preference]
---

# x_math

## Summary

0x80134800-0x801368EC, 31 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `21/31`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: **matched**, `31/31`. `x_sqrt__Ff`, `x_1oversqrt__Ff` and `x_asin__Ff` use the asm blocks approved in [`docs/asm-exceptions.md`](../../../docs/asm-exceptions.md).
  `x_sincos__FfRfRf`: the sine angle is its own variable `sx`, set before `cx` in each branch; reusing `x` makes PI take `f0` instead of `f11` (the allocator hands PI the register preference of `sx * sx`). The series constants are named `const float` locals, which fixes their order in the pool. `fn_80136078`: an inline `SafeDivide` replaces the old `volatile` read. All constants are literals and the power tables are defined here.
  Constants that no code reads (a Cephes `expf`, float and double `log2`, double `log10` and others) belong to functions the original linker dropped, so they are defined by address. Owns `.rodata` 0x80271090-0x802715A8.
- 2026-12-26: the file owns more of its data: .rodata 0x80271028-0x802715C8 (was 0x80271028-0x802715A8). `verify_unit.py` -> 31/31 functions, `main.dol` identical.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
