---
unit: game/sdk_mtx
symbol: fn_8002FE50
status: open
score: 1/8
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_mtx

## Summary

Dolphin SDK, 3x4 matrices: 0x8002FE4C - 0x8003016C. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: 1/8 functions match. `fn_8002FE50`, `FE7C`, `FEB0`, `FF7C`, `fn_80030044` and `fn_80030078` are paired-single assembly in retail (`psq_l`, `ps_madds0`) and are not written: they need the project owner's approval. `fn_800300A0` has the right 51 instructions; only the place of `mtlr r0` in the epilogue differs (retail puts it between the `lfd` loads). Tried: peephole on and off.
