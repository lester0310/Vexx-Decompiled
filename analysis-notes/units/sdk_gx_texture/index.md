---
unit: game/sdk_gx_texture
symbol: fn_8002C5F4
status: matched
score: 19/19
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_texture

## Summary

Dolphin SDK, graphics textures: 0x8002C5F4 - 0x8002D614. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 19/19, promoted. All 19 functions match (SHA-1 OK, asmcheck 0, lint 0). Levers: `fn_8002C87C` takes `void*` and copies it to a typed local; `fn_8002D18C` reads the shadow registers again for each field instead of using a local; `fn_8002D258` keeps the stage map id in its own local (frame size). `fn_8002D18C` uses `#pragma dont_inline`: without it the compiler inlines it into `fn_8002D258`, which retail does not (also tried non-static).
