---
unit: game/sdk_mtx44
symbol: fn_8003016C
status: matched
score: 1/1
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_mtx44

## Summary

Dolphin SDK, 4x4 matrices: 0x8003016C - 0x80030204. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 1/1, promoted. The one function (orthographic projection) matched on the first form: one `scale` local reused for the three axes. It is a leaf function, so it has no prologue to prove the compiler; the files on both sides are CodeWarrior.
- 2026-12-26: `.sdata2` 0x80320A50-0x80320A70: the constants 0.5 and 3 of `sqrtf` and `sqrt` in math.h, now from the inline functions in `sdk_math.hpp`. CodeWarrior writes the `static const` locals of an unused inline function into each file that includes it. Data only; `main.dol` OK.
