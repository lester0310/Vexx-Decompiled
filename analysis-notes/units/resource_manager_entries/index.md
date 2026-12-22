---
unit: game/resource_manager_entries
symbol: resource_manager_entries
status: matched
score: 53/53
updated: 2026-12-21
levers: []
---

# resource_manager_entries

## Summary

Promote resource_manager_entries (53/53)

## Attempts

- 2026-12-21: Adds resource_table.hpp, the resource tables and counted handles. Levers: a free helper that clears its pointer afterwards gives mr. r3 before the null test; int index = handle.index keeps the index in a saved register; assigning a whole entry through a reference orders stwx as base, index. Result: matched, 53/53.
