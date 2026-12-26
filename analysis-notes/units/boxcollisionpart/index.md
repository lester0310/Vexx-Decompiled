---
unit: game/box_collision_part
symbol: box_collision_part
status: matched
score: 9/9
updated: 2026-12-22
levers: [rodata-ownership]
---

# box_collision_part

## Summary

0x80130958-0x80131610, 9 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `5/9`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-21: **matched**, `9/9`. The constructor clears its half size through an inline `Zero()` member (`x = y = z = 0.0f`). The three named zeros are plain literals; the earlier claim that literals break `fn_801310D0`, `fn_801314F4` and the constructor was wrong (they only failed because `.rodata` was not owned yet). `extern const float lbl_802703C8 = 0.5f;`, placed before the constructor, supplies the constant that no code uses. What the original source did with it is unknown. Owns `.rodata` 0x802703A0-0x802703D8; `lbl_802703D4` was cut to 4 bytes.
- 2026-12-22: `fn_801314F4`: removed the two `volatile` fakes. The call takes two vector temporaries and a color class with a copy constructor, passed by value. Still fully matched.
- 2026-12-26: the class has a header of its own and the compiler writes its method table, linked as `BoxCollisionPart_table`. `verify_unit.py` → 9/9, main.dol identical.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `box_collision_part.cpp` until 2026-12-26; it is `BoxCollisionPart.cpp` now.
