---
unit: game/lightning_navlink_quaternion
symbol: lightning_navlink_quaternion
status: matched
score: 52/52
updated: 2026-12-21
levers: []
---

# lightning_navlink_quaternion

## Summary

Promote lightning_navlink_quaternion (52/52)

## Attempts

- 2026-12-21: Adds x_vector insert/resize and x_list push_back. Levers: insert keeps a separate fill count only when tail is not mentioned later in the source (the last branch uses length - index - count); link insertion as its own inline keeps the sentinel load after the value stores. Result: matched, 52/52.
- 2026-12-21: Adds resource_table.hpp, the resource tables and counted handles. Levers: a free helper that clears its pointer afterwards gives mr. r3 before the null test; int index = handle.index keeps the index in a saved register; assigning a whole entry through a reference orders stwx as base, index. Result: matched, 52/52.
