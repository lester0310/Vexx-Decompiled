---
unit: game/scene_level_management_suite
symbol: scene_level_management_suite
status: pending
score: 7/227
updated: 2026-12-23
levers: []
---

# scene_level_management_suite

## Summary

Level, histories, controllers and file manager (0x80044584-0x80052340). The suite holds many original files, so splitting by file is the route to promotion. The score above is the suite
source in the build. The sources below are written but not split and not in `configure.py`, so they do not count yet.

## New sources, compared with the retail suite object (2026-12-23)

CONST means equal except that constants are addressed through the new file's own `.rodata`, which a split should fix.
Measure again with `python3 tools/diff/range_check.py <suite> src/game/<source>.cpp -mps-float`. It also compares the constants' values. The notes call an earlier copy of it `rangecheck.py`.

| Source in `src/game/` | Exact | CONST | Not exact | Details |
|---|---|---|---|---|
| game_controllers, history | 30 | 8 | 3 | [note](2026-12-23-level_front.md) |
| level_tail | 80 | 0 | 4 | [note](2026-12-23-level_tail.md) |

Not written: 0x80046F80-0x80050268 (`CLevel`), and the gaps listed in the notes.

## Attempts

- 2026-12-23: ten agents wrote the sources above, one address range each, until the usage limit stopped them. Suite score by `verify_unit.py --all`: 7/227.
