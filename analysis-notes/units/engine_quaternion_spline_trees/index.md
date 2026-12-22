---
unit: game/engine_quaternion_spline_trees
symbol: engine_quaternion_spline_trees
status: matched
score: 298/298
updated: 2026-12-22
levers: []
---

# engine_quaternion_spline_trees

## Summary

Container members: red-black trees, lists, vectors, resource tables, and the quaternion constructor from three angles. Shared templates are in x_tree.hpp, x_list.hpp and x_vector.hpp.

## Attempts

- 2026-12-22: Rewrote the unit on shared container templates; compiled with -mps-float like its neighbours. The constants 0x80267B9C and 0x80267BA0 belong to an earlier file, so the unit names them as extern and owns no .rodata. Key findings (tree insert, table constructor, 52-byte erase) are in the playbook. Result: matched, 298/298.
