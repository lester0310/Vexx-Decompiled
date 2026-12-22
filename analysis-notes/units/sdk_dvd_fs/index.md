---
unit: game/sdk_dvd_fs
symbol: fn_800215C8
status: matched
score: 8/8
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dvd_fs

## Summary

Dolphin SDK, DVD file system table: 0x800215C8 - 0x80021CF4. One original file, split from the graphics suite.

## Attempts

- 2026-12-22: `verify_unit.py` → 8/8, promoted. The entry name needs a named local in `fn_80021600`. `lint_fakes.py` reports the `char*` view of the entry table (1 blocking): the names follow the last entry in the disc file, so it is a file format, which the rule excepts. Messages of removed functions from 0x802A0A44 are not in this unit.
