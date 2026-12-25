---
unit: game/minigame_camera_list_copies
symbol: minigame_camera_list_copies
status: matched
score: 12/12
updated: 2026-12-24
levers: []
---

# minigame_camera_list_copies

## Summary

Separate copies of the camera list members of the minigames, 0x80254298-0x80254848.

## Attempts

- 2026-12-24: 11/12, split from `engine_level_runtime_tail`; the history of the open function is in that note.
- 2026-12-24 (match/linkup): **complete**, 12/12, main.dol SHA-1 OK. `fn_80254298`: `Append` with a local `position`, 7 to 0. The zero of `PlaceInfo` is read by label (0x8028115C), declared as an array; as a plain float 5 instructions differ.

## Blockers

- None.
