---
unit: enemies_csliph_ctiktok_combat
status: matched
updated: 2026-12-24
---

# enemies_csliph_ctiktok_combat

Behavior of several enemies (0x801E0134-0x801E1B98), 85 functions.

## Attempts

- 2026-12-24: `fn_801E0F0C` and `fn_801E0F68` exact, finished from an uncommitted draft. The test of the enemy's state needs an inline accessor that asks
  another inline function whether there is a state (`hasNoState() ? 0 : state->id`), and three calls of it joined with `||`. The random choice needs the
  chosen state in a local variable, with the test written as `== 0 ? 20 : 19`.
- 2026-12-24 (later): complete, 85 of 85 functions. The unit was rewritten on `creature.hpp` with `-mps-float` and **split into seven Matching units**:
  `enemies_csliph_modes`, `enemies_blower_push`, `enemies_blower_modes`, `enemies_ctiktok_update`, `enemies_ctiktok_contact`, `enemies_ctiktok_modes`,
  `enemies_cghost_reappear`. Reason for the split: the code has seven separate runs of float constants in `.rodata`, with strings and tables between them.
  Each unit owns its run (and `enemies_blower_push` owns the two function statics with their guards at 0x8031ECAC-0x8031ECBC). The strings, tables and
  vtables stay in the data that dtk extracts.
- What `fn_801E0A08` needed after 197/197 instructions with 4 in another order: the constant 1e-25 must come out of an inline function
  (`NormalizeFlat(Vec3&)`). Written directly in the function, its load is marked as constant (`mem/u` in the dump) and moves above the stores. After
  inlining the mark is gone and the load waits, as in retail.
- What `fn_801E17C4` needed for its constant order (1e-4 before 0.0): the limit as a `const float` at the top of the function.
- INFERRED: the names `Blower`, `Sliph`, `Player` and all field names. "Suck" and "Blow" are in the game's own mode table.
