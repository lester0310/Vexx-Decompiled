---
unit: game/sdk_os_cache
symbol: sdk_os_cache
status: open
score: 5/18
updated: 2026-12-22
levers: []
---

# sdk_os_cache

## Summary

Caches (0x800317D0-0x80031E38). Nearly all functions are cache and register instructions, which need asm. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 1/18.
- 2026-12-22 (second pass): 5/18. The four C functions besides fn_80031A04 are exact; the unit now owns its strings (`.data`). Everything else is asm in retail (`dcbf`, `dcbz_l`, `mthid2`).
