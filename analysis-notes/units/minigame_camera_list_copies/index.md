---
unit: game/minigame_camera_list_copies
symbol: minigame_camera_list_copies
status: near
score: 11/12
updated: 2026-12-24
levers: []
---

# minigame_camera_list_copies

## Summary

Separate copies of the camera list members of the minigames, 0x80254298-0x80254848.

## Attempts

- 2026-12-24: 11/12, split from `engine_level_runtime_tail`; the history of the open function is in that note.

## Blockers

- `fn_80254298`: 7 of 101 differ (alias base of the new item).
