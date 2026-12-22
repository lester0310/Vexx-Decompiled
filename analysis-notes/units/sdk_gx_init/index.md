---
unit: game/sdk_gx_init
symbol: fn_8002708C
status: matched
score: 4/4
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_init

## Summary

Dolphin SDK, graphics initialization: 0x8002708C - 0x8002817C. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 4/4, promoted. All 4 functions match, including `GXInit` (499 instructions) and `__GXInitGX` (545); SHA-1 OK, asmcheck 0, lint 0. The unit owns the shadow state, the main fifo and the `gx` pointer. Retail shows no peephole pass in this file, hence `#pragma peephole off` at the top. In `GXInit` the register numbers are named locals: that sets the frame size and keeps the loops from being unrolled completely.
