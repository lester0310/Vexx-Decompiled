---
unit: game/sdk_dvd_error
symbol: fn_80024324
status: matched
score: 2/2
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_dvd_error

## Summary

Dolphin SDK, DVD error numbers: 0x80024324 - 0x800244BC. One original file, split from the graphics suite (through the stub unit `platform_dvd_drive_suite`, now removed).

## Attempts

- 2026-12-22: `verify_unit.py` → 2/2, promoted. `fn_80024324` needs `#pragma dont_inline`: seven natural forms (loop type, `while`, nested test, `switch`, no `static`, prototype first) were all inlined into `fn_80024440` (0.382). Precedent: `sdk_vi`, `sdk_os_thread`.
