---
unit: game/sdk_gx_framebuffer
symbol: fn_8002AF8C
status: matched
score: 15/15
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_framebuffer

## Summary

Dolphin SDK, graphics frame buffer copies: 0x8002AF8C - 0x8002BCE8. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 15/15, promoted. All 15 functions match (SHA-1 OK, asmcheck 0, lint 0). `fn_8002B150` needed a signed `int depth` local for the `format & 0x10` test. First unit to claim `.sdata2`: `lbl_803208B0` was split so the 8-byte conversion constant ends the unit. The u32 conversion helper is named by an entry in `tools/sym_fixups.json`.
