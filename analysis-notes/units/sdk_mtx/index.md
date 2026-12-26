---
unit: game/sdk_mtx
symbol: fn_8002FE50
status: matched
score: 8/8
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_mtx

## Summary

Dolphin SDK, 3x4 matrices: 0x8002FE4C - 0x8003016C. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: 1/8 functions match. `fn_8002FE50`, `FE7C`, `FEB0`, `FF7C`, `fn_80030044` and `fn_80030078` are paired-single assembly in retail (`psq_l`, `ps_madds0`) and are not written: they need the project owner's approval. `fn_800300A0` has the right 51 instructions; only the place of `mtlr r0` in the epilogue differs (retail puts it between the `lfd` loads). Tried: peephole on and off.
- 2026-12-22 (assembly exception): 7/8. The six paired-single functions match. Open: `fn_800300A0` 45/51. It is exact when compiled with CodeWarrior GC/1.2.5 (also 1.0 and 1.1) instead of 1.2.5n: those schedule `mtlr r0` between the register loads, as retail does. A different compiler version needs a decision by the project owner.
- 2026-12-22 (assembly exception): 8/8. `fn_800300A0` is exact with CodeWarrior GC/1.2.5, which the project owner approved for this file.
- 2026-12-26: `.sdata2` 0x80320A30-0x80320A4C tried as literals (order 0, 1, 0.5, pi/180, -1; retail 1, 0, 2, -2, -1, 0.5, pi/180) and as `extern const float` definitions (CodeWarrior folds them into its own literals; 5 functions fail). Put back.
- 2026-12-26: `.sdata2` 0x80320A10-0x80320A30: the constants 0.5 and 3 of `sqrtf` and `sqrt` in math.h, now from the inline functions in `sdk_math.hpp`. CodeWarrior writes the `static const` locals of an unused inline function into each file that includes it. Data only; `main.dol` OK. The constants behind them (0x80320A30-0x80320A50) belong to removed functions and stay open.
