---
unit: game/sdk_dvd_fst_load
symbol: fn_800244BC
status: matched
score: 2/2
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dvd_fst_load

## Summary

Dolphin SDK, DVD file table loader: 0x800244BC - 0x800246FC. One original file, split from the graphics suite (through the stub unit `platform_dvd_drive_suite`, now removed).

## Attempts

- 2026-12-22: `verify_unit.py` → 2/2, promoted. Exact on the first compile. Split lbl_802A0FC8 at 0x802A1038.
