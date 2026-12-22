---
unit: game/sdk_dvd_queue
symbol: fn_8002412C
status: matched
score: 5/5
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dvd_queue

## Summary

Dolphin SDK, DVD waiting queue: 0x8002412C - 0x80024324. One original file, split from the graphics suite (through the stub unit `platform_dvd_drive_suite`, now removed).

## Attempts

- 2026-12-22: `verify_unit.py` → 5/5, promoted. Exact on the first compile. The strings at 0x802A0E18 - 0x802A0F80 and 0x8031FE88 - 0x8031FEC0 belong to a removed debug function and have no owner yet.
