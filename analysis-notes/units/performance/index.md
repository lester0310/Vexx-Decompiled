---
unit: game/performance
symbol: performance
status: matched
score: 21/21
updated: 2026-12-22
levers: [static-init-table, nested-accessor-diamond, builtin-new, copy-member-not-constant]
---

# performance

## Summary

0x80127848-0x80129BD0, 21 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `16/21`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: `fn_80129590` (15 -> 0) is the compiler's static initializer for the 14-entry property table, not
  hand-written code. Each entry is `PropInitEntry().Set(name, type, offset)` returned from a small inline helper. The
  seven functions after it are deferred inline functions, and `fn_80129BA4` is the `_GLOBAL_.I` stub.
- 2026-12-22: `fn_80127D08` (34 -> 0). The first allocation uses the real global `operator new`; `field44` and `field50`
  copy `field40` instead of repeating `1.0f`.
- 2026-12-22: `fn_801282E4` (129 -> 28 -> 1 -> 0). Typed `PerfActorPtr` members fix the size. The two stores read the
  shape through a nested accessor (`Movement()`), the two tests through a flat one (`Speeds()`), and the last read goes
  through `s`, not `c`.
- 2026-12-22: the unit owns `.rodata` 0x8026F210-0x8026F340 and `.bss` 0x8030AB48-0x8030AC28, both equal to retail.
  `verify_unit.py --all` -> `21/21`, `asmcheck.py` 0, `main.dol` SHA-1 OK.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
