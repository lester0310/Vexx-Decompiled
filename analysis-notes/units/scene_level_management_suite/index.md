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
- 2026-12-24: split. These files have their own units now, checked by `verify_unit.py` and the report: game_controllers_front (0x80044584-0x80044618); game_controllers (0x80044618-0x80044A4C); save_files_front (0x80044A4C-0x80045EFC); history (0x80045EFC-0x80046F80); level_tail (0x80050620-0x80052340). This unit keeps the rest.
  `game_controllers` is 17/17; only its constants stop it: retail has the unused message "Blocking on an async load for CRC=%x." at 0x80259A24, from code that was removed.
