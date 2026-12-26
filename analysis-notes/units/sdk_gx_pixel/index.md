---
unit: game/sdk_gx_pixel
symbol: fn_8002E71C
status: matched
score: 12/12
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_pixel

## Summary

Dolphin SDK, graphics pixel output and fog: 0x8002E71C - 0x8002EE64. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 12/12, promoted. All 12 functions match (SHA-1 OK, asmcheck 0, lint 0). The fog function converts to u32 through the runtime helper named in `tools/sym_fixups.json`; its register words must be built in the order 1, 2, 3, 0, color, and every named local counts in the frame.
- 2026-12-26: `.sdata2` 0x80320978-0x80320998: the constants 0.5 and 3 of `sqrtf` and `sqrt` in math.h, now from the inline functions in `sdk_math.hpp`. CodeWarrior writes the `static const` locals of an unused inline function into each file that includes it. Data only; `main.dol` OK.
