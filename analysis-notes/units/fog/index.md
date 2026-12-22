---
unit: game/fog
symbol: fog
status: matched
score: 22/22
updated: 2026-12-22
levers: [named-constant, dead-self-store, ps2-disassembly, real-class]
---

# fog

## Summary

0x80125B3C-0x8012658C, 22 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `19/22`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: matched, `22/22`, as the real classes `CFog` and `CFogManager` with PS2 names and no `volatile` tricks.
  `.rodata` 0x8026EA70-0x8026EBC0 is owned. About 30,000 variants of `Update` got no closer than 13 wrong instructions;
  three pieces of evidence outside its code solved it:
  - Retail's constant order is `0.1, 0, 0.001`. A plain literal gives `0, 0.1, 0.001`, so the tolerances were named
    local constants (`const float kTolerance = 0.1f;`).
  - Declaring the color tolerance right after `desired` fixed the vector copy and the three red tests (13 -> 7).
  - The PS2 disassembly calls `SetColor(m_DesiredColor)`, which stores `m_Color` **and** `m_DesiredColor`. The second
    store writes the value back to where it came from, so the compiler deletes it, but it still changes the register choice (7 -> 0).

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
