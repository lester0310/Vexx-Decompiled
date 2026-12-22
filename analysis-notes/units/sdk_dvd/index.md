---
unit: game/sdk_dvd
symbol: fn_80021CF4
status: matched
score: 40/40
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dvd

## Summary

Dolphin SDK, DVD drive commands: 0x80021CF4 - 0x8002412C. One original file, split from the graphics suite (through the stub unit `platform_dvd_drive_suite`, now removed).

## Attempts

- 2026-12-22: `verify_unit.py` → 40/40, promoted. 39 of 40 functions were exact after the first two compiles. `fn_80023E54` needed volatile reads of the command's state and code (0.851 without). `lint_fakes.py` reports that volatile local (1 blocking). Kept: `fn_8002473C` runs from the drive interrupt and its callbacks change the command during the wait. The names of the dump function that retail removed are not in this unit.
