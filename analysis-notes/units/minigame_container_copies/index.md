---
unit: game/minigame_container_copies
symbol: minigame_container_copies
status: matched
score: 70/70
updated: 2026-12-24
levers: []
---

# minigame_container_copies

## Summary

Separate copies of container and inline members that the binding, text message and minigame files use first, 0x80251E30-0x80254298. No constants of its own (read by label).

## Attempts

- 2026-12-24: 70/70, complete. Split from `engine_level_runtime_tail`. The boundary comes from the first callers: the copies stand in the order of the source files that use them. File name INFERRED.
- `fn_80253ECC` reads its constants from labels: a second extern name for `lbl_80280FD4` (`noLevel`) keeps the two loads of retail apart.

## Blockers

- None.
