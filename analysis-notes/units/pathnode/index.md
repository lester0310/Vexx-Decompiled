---
unit: game/path_node
symbol: path_node
status: matched
score: 16/16
updated: 2026-12-24
levers: []
---

# path_node

## Summary

The nodes of a path (CPathNode). 0x800796C4-0x80079CE0, owns `.rodata` 0x80261274-0x802614EC. Built with `-mps-float`.

## Attempts

- 2026-12-24: split out of `scene_paths_physics_suite`, because each original file has its own run of constants. `verify_unit.py --all` 16/16, main.dol SHA-1 OK. `fn_800796C4` and `fn_800797D4` have a removed function with the same four constants between them (0x80261280, a named constant).

## Sources

- [History of the suite](../scene_paths_physics_suite/index.md)

The source file was `path_node.cpp` until 2026-12-26; it is `PathNode.cpp` now.
