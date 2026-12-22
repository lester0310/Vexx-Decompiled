---
unit: game/sdk_dvd_low
symbol: fn_800246FC
status: matched
score: 20/20
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dvd_low

## Summary

Dolphin SDK, DVD drive registers: 0x800246FC - 0x80025550. One original file, split from the graphics suite (through the stub unit `platform_dvd_drive_suite`, now removed).

## Attempts

- 2026-12-22: `verify_unit.py` → 20/20, promoted. 19 of 20 on the first compile; `fn_80024CB4` needed `||` in the cache test. `lint_fakes.py` reports `driveInterface[1] = driveInterface[1]` (1 blocking). Kept: writing the cover register back acknowledges its interrupt. Split lbl_8031FED0 at 0x8031FED8.
