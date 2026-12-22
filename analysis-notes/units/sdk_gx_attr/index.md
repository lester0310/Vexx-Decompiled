---
unit: game/sdk_gx_attr
symbol: fn_80028C90
status: matched
score: 15/15
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_attr

## Summary

Dolphin SDK, graphics vertex attributes: 0x80028C90 - 0x8002A5B4. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 15/15, promoted. All 15 functions match (SHA-1 OK, asmcheck 0). Levers: the list functions need `attribute` to be an enum, so the loop test and the switch read it separately; `fn_80029520` reuses one signed local for the format word, the flag and the normal count, and takes the flag with `(value & 0x200) >> 9`; `#pragma dont_inline` keeps the call in `fn_800294CC`.
