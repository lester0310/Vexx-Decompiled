---
unit: game/collision_octree_load_nodes
symbol: fn_8011E8DC
status: matched
score: 241/241
updated: 2026-12-21
levers: [array new, inline format readers, int-returning memcpy, symbol fixups]
---

# fn_8011E8DC

## Attempts

- 2026-12-21: rewritten with `new COctreeNode[count]`, a temporary node assignment and inline readers
  for the packed format. The empty call to `fn_80247754` comes from an inline that builds a 32-byte
  local before returning 4. The packed size must be stored before the copy, and declaring
  `x_memcpy_pointer` as returning `int` puts `mr r4` before `addi r3`.
  `tools/sym_fixups.json` maps the node destructor and `operator new[]`. This commit also adds the
  table entries for `player_carry_align` and `setglobalfingertoselectedheartactor`.
  `verify_unit.py` → `241/241`.

## Blockers

- None (resolved 2026-12-21).
