---
unit: game/sdk_os_context
symbol: sdk_os_context
status: matched
score: 13/13
updated: 2026-12-22
levers: []
---

# sdk_os_context

## Summary

Contexts (0x80031E38-0x800325F4). Register saves and restores need asm; `fn_80032280` (context dump) is plain C. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 2/13.
- 2026-12-22 (second pass): 4/13. fn_80032280 (170 instructions) and fn_800325AC are exact with owned strings and the `__cvt_fp2unsigned` name fix. The other nine are asm in retail.
- 2026-12-22 (assembly exception): 13/13. The hand-written functions are now `asm` functions, listed in `docs/asm-exceptions.md`.
