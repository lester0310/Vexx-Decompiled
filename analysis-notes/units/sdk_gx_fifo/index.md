---
unit: game/sdk_gx_fifo
symbol: fn_8002817C
status: matched
score: 19/19
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_fifo

## Summary

Dolphin SDK, graphics fifo: 0x8002817C - 0x80028C90. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 19/19, promoted. 14 of 19 on the first compile. `fn_800289D8` needs the write address built as register fields (21 bits at 5). `fn_800288CC` needs the byte count as a named local of `fn_80028324`, which it inlines, and the base address through a getter. `__sync()` is a compiler intrinsic, as in `sdk_os_cache`; there is no asm. `lint_fakes.py` reports `(void*)(address + 0x80000000)` (1 blocking). Kept: it turns a physical address into a cached one, not a member offset.
