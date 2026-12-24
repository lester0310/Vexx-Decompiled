---
unit: enemies_csliph_ctiktok_combat
status: near-match
updated: 2026-12-24
---

# enemies_csliph_ctiktok_combat

Behavior of several enemies (0x801E0134-0x801E1B98), 85 functions.

## Attempts

- 2026-12-24: `fn_801E0F0C` and `fn_801E0F68` exact, finished from an uncommitted draft. The test of the enemy's state needs an inline accessor that asks
  another inline function whether there is a state (`hasNoState() ? 0 : state->id`), and three calls of it joined with `||`. The random choice needs the
  chosen state in a local variable, with the test written as `== 0 ? 20 : 19`.
