---
unit: game/sdk_gx_light
symbol: fn_8002BCE8
status: matched
score: 12/12
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_light

## Summary

Dolphin SDK, graphics lights: 0x8002BCE8 - 0x8002C5F4. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 12/12, promoted. All 12 functions match (SHA-1 OK, asmcheck 0, lint 0). In `fn_8002C410` the order of the first two register fields (enable, then material) decides the whole schedule.
- 2026-12-26: `.sdata2` 0x803208B8-0x803208D8: the constants 0.5 and 3 of `sqrtf` and `sqrt` in math.h, now from the inline functions in `sdk_math.hpp`. CodeWarrior writes the `static const` locals of an unused inline function into each file that includes it. Data only; `main.dol` OK.
