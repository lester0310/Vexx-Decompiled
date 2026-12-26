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
- 2026-12-26: real template `CTakeAwayUserControlAI` (`take_away_control_ai.hpp`) in place of `StageActor` and the untyped functions; 70/70. The file writes all six method tables (802B61D8-802B6828 and 802B6C30-802B7030). The functions are explicit specializations, so they stay in `.text`; `extern template class` in `Referee.cpp` keeps the compiler from writing the tables twice.

## Blockers

- None.
