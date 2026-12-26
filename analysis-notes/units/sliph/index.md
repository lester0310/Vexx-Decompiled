---
unit: game/Sliph
symbol: CSliph
status: matched
score: 93/93
updated: 2026-12-25
levers: []
---

# Sliph

## Summary

The enemy that hides in a hole and attacks with its long neck. The whole original file, joined from four units.

## Attempts

- 2026-12-25: joined `enemies_hider_update`, `enemies_hider_attack`, `enemies_hider_modes` and `enemies_csliph_modes` on `class CSliph : public CCreature`. `verify_unit.py` → 93/93 functions OK, `main.dol` identical.
  First form of `HeadTrackCallBack` differed (609 of 608 instructions): the neck angles must be one struct, used through a reference.
- 2026-12-26: the form of `TikTok` (approved by the project owner): the compiler makes the method table, the destructor and the inline functions, and the spare copy of the constructor goes to `.stripped`. All functions, `.text` and `.rodata` exact; the table is compared with retail.
- 2026-12-26: built with `-finline-functions` (approved by the project owner), without `inline` on the functions of retail. All functions and constants exact.

## Blockers

- None.

## Sources

- [`2026-12-25-join-trial-sliph.md`](../../sessions/2026-12-25-join-trial-sliph.md); older notes: `units/enemies_subterranean_stalkers/`, `units/enemies_csliph_ctiktok_combat/`.
