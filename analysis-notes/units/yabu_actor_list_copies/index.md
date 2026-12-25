---
unit: game/yabu_actor_list_copies
symbol: yabu_actor_list_copies
status: matched
score: 17/17
updated: 2026-12-24
levers: []
---

# yabu_actor_list_copies

## Summary

Separate copies of the actor list members that the Yabu bosses use first, 0x80254848-0x80254F64.

## Attempts

- 2026-12-24: 16/17, split from `engine_level_runtime_tail`; the history of the open function is in that note.
- 2026-12-24 (match/linkup): **complete**, 17/17, main.dol SHA-1 OK. `Add`: `Append` in `engine_runtime_tail_types.hpp` writes the linking code in place with a local `position` (as `fn_802232CC`), 2 to 0. The two zeros are read by label (0x80282CE4, 0x80282CF8) into a `const float` local; the label used directly changes the order.

## Blockers

- None.
