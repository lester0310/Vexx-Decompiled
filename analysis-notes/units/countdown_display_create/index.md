---
unit: game/countdown_display_create
symbol: fn_801E6F30
status: matched
score: 1/1
updated: 2026-12-24
levers: []
---

# countdown_display_create

## Summary

Constructor of the countdown display. Earlier attempts are in [enemies_wallclimber_dialog_countdown](../enemies_wallclimber_dialog_countdown/index.md).

## Attempts

- 2026-12-24: `verify_unit.py --all` -> `OK fn_801E6F30 264/264`. `CSlide::Init` sets `time`, `state`, `part` in this order, and `rate > 0` is compared after it. Both changes are needed together; alone, 12 to 30 instructions differ.

## Blockers

- None.
