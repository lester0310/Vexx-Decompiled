---
unit: game/sdk_gx_perf
symbol: fn_8002F458
status: matched
score: 3/3
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_perf

## Summary

Dolphin SDK, graphics performance counters: 0x8002F458 - 0x8002FE4C. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 3/3, promoted. All 3 functions match (SHA-1 OK, asmcheck 0, lint 0). The unit owns its three jump tables in `.data`. In `fn_8002FCF0` the named halves of the first two counters, and their declaration order, decide the registers; declaring only the counters gives the right instructions with the wrong registers.
