---
unit: game/random_pick_anim_link
symbol: random_pick_anim_link
status: matched
score: 14/14
updated: 2026-12-21
levers: [named-literal-pool-order, rodata-ownership]
---

# random_pick_anim_link

## Summary

0x8013031C-0x80130958, 14 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `13/14`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: **matched**, `14/14`. `fn_8013031C`: the random scale is `const float scale = 1.0f / 32767.0f;` inside an inline `RandomUnit()`. Retail has that constant before the integer-conversion constants in the pool, which showed that it is named before the conversion; a literal in the expression swaps `f12` and `f13`. Owns `.rodata` 0x80270340-0x80270358.
- 2026-12-22: `fn_8013058C`: removed the `volatile` pointer that pinned the store order; the list constructor returns its object, and the stores are plain and in field order. Still `14/14`.
- 2026-12-26: rewritten on real classes (`anim_link.hpp`: `CAnimLinkToken`, `CAnimLink`); no raw offsets are left, and the file owns all its constants. `BreakLink` goes over the links of its argument instead of its own, as in retail.
- 2026-12-26: The compiler writes the method table of CAnimLinkToken; the table unit owns the bytes and symfix compares them with retail. `Init` and `AddLink` were missing in the class. `verify_unit.py --all`: 14 of 14 functions exact.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `random_pick_anim_link.cpp` until 2026-12-26; it is `AnimLink.cpp` now.
