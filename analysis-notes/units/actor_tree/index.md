---
unit: game/actor_tree
symbol: actor_tree
status: matched
score: 11/11
updated: 2026-12-22
levers: [inline-accessor-copy, reused-local]
---

# actor_tree

## Summary

0x80126BEC-0x80127114, 11 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `10/11`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: **matched**, `11/11`. `__pp__Q210CActorTree18CConstDeepIteratorFv`: "parent, or the alternate parent" is an inline accessor used twice, whose returned copy gives `mr. r9,r9`; the `sibling` local is reused inside the climbing loop, which gives it `r0`.
- 2026-12-22: the constructor clears the actor list members in declaration order. No `volatile` is needed. Still `11/11`.
- 2026-12-26: real `CActorTree` on the shared `CActor`, with `CNamedItemSearchTree` (12/12, `named_item_search_tree.hpp`). `Languages` is a file of its own now. The iterators of `RemoveActor` stand in one struct: about 25 forms with ordinary variables give the same code, but two stack slots the other way round (22 lines). No raw offsets are left.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
