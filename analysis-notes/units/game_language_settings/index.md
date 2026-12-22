---
unit: game/game_language_settings
symbol: game_language_settings
status: matched
score: 6/6
updated: 2026-12-22
levers: [static-init-table, inline-member-before-definition, initializer-list-order, subobject-constructor]
---

# game_language_settings

## Summary

0x80123B10-0x80124038, 6 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `5/6`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: `fn_80123C10` (45 -> 0) is the compiler's static initializer for 21 global option objects. Written as real
  classes with constructors it needs no `volatile`, and the names, sizes and `.bss` layout equal retail.
  `fn_80123F84`, `fn_80123FA0` and `fn_80123FC0` are inline members that a constructor calls before their definition.
  `fn_80123B10` is a constructor with a member initializer list and a `Direction` sub-object.
- 2026-12-22: 21 symbols inside those objects were merged into their owners in `symbols.txt`. Five other units now read
  the fields through the object (`lbl_8030A8BC[9]`). The unit owns `.rodata` 0x8026E67C-0x8026E704 and `.bss`
  0x8030A828-0x8030AABC. `verify_unit.py --all` -> `6/6`, lint 0, `asmcheck.py` 0, `main.dol` SHA-1 OK.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
