---
unit: game/spatial_partition_trees
symbol: spatial_partition_trees
status: matched
score: 73/73
updated: 2026-12-21
levers: []
---

# spatial_partition_trees

## Summary

Destructors of link events and one vector reserve.

## Attempts

- 2026-12-21: Generated from the retail patterns: base destructor calls and released strings; container member from x_vector.hpp. Result: matched, 73/73.
- 2026-12-21: Adds x_vector insert/resize and x_list push_back. Levers: insert keeps a separate fill count only when tail is not mentioned later in the source (the last branch uses length - index - count); link insertion as its own inline keeps the sentinel load after the value stores. Result: matched, 73/73.
- 2026-12-21: Adds resource_table.hpp, the resource tables and counted handles. Levers: a free helper that clears its pointer afterwards gives mr. r3 before the null test; int index = handle.index keeps the index in a saved register; assigning a whole entry through a reference orders stwx as base, index. Result: matched, 73/73.
