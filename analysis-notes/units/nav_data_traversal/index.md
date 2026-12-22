---
unit: game/nav_data_traversal
symbol: nav_data_traversal
status: matched
score: 24/24
updated: 2026-12-21
levers: []
---

# nav_data_traversal

## Summary

Vector members and one named-object destructor.

## Attempts

- 2026-12-21: Vector template in x_vector.hpp. Levers: clear() is erase(0, size()); a global wrapped in a one-field struct keeps its load after an earlier member store. Split on 2026-12-21: fn_8022B8E0 owns constants at 0x8025C6A8, which belong between much earlier files, so linking it here is a circular order (the build stops). It is now unit fn_8022b8e0, byte exact but not linkable; the destructors after it are link_event_destructors. Result: matched, 24/24.
- 2026-12-21: Adds x_vector insert/resize and x_list push_back. Levers: insert keeps a separate fill count only when tail is not mentioned later in the source (the last branch uses length - index - count); link insertion as its own inline keeps the sentinel load after the value stores. Result: matched, 24/24.
- 2026-12-21: Adds resource_table.hpp, the resource tables and counted handles. Levers: a free helper that clears its pointer afterwards gives mr. r3 before the null test; int index = handle.index keeps the index in a saved register; assigning a whole entry through a reference orders stwx as base, index. Result: matched, 24/24.
