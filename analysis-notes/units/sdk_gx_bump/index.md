---
unit: game/sdk_gx_bump
symbol: fn_8002D614
status: matched
score: 9/9
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_bump

## Summary

Dolphin SDK, graphics indirect textures: 0x8002D614 - 0x8002DCE4. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 9/9, promoted. All 9 functions match (SHA-1 OK, asmcheck 0, lint 0). `#pragma dont_inline` surrounds the two small callers of `fn_8002D614`, because retail calls it and the compiler would inline it. `fn_8002D6B0` keeps its six fixed-point values in an array (frame size).
