---
unit: game/sdk_os_memory
symbol: sdk_os_memory
status: matched
score: 6/6
updated: 2026-12-22
levers: []
---

# sdk_os_memory

## Summary

Memory protection (0x80033298-0x80033578). `fn_80033340` and `fn_800333C0` need asm. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 0/6.
- 2026-12-22 (second pass): 2/6. fn_80033298 and fn_800332D4 are exact with the peephole pass on. fn_80033458 is 63/72: only the frame differs (72 bytes against 24). Helpers with locals and a loop did not change it. The other three are asm in retail.
- 2026-12-22 (assembly exception): 5/6. The BAT functions match. Open: `fn_80033458` 63/72, frame only.
- 2026-12-22 (assembly exception): 6/6. The frame of `fn_80033458` comes from inline accessors for the two memory sizes that convert the physical address through an inline helper; their parameters and locals take stack words although none is stored. The size is read again for each comparison. Lint reports `offset-cast` for the helper: it is the physical to cached address conversion of the SDK, not a hidden struct member.
