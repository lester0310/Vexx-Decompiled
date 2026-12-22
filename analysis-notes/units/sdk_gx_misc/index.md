---
unit: game/sdk_gx_misc
symbol: GXSetMisc
status: matched
score: 19/19
updated: 2026-12-22
levers: [codewarrior-sdk]
---

# sdk_gx_misc

## Summary

Dolphin SDK, graphics synchronization and pixel engine: 0x8002A5B4 - 0x8002ABAC. One original file, split from `platform_gx_pipeline_hal_suite`.

## Attempts

- 2026-12-22: `verify_unit.py` → 19/19, promoted. 17 of 19 on the first compile. `fn_8002A8E0` needs the two bytes joined in one expression, not as two fields.
