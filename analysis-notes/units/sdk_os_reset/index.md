---
unit: game/sdk_os_reset
symbol: sdk_os_reset
status: matched
score: 5/5
updated: 2026-12-22
levers: []
---

# sdk_os_reset

## Summary

Reset (0x80033578-0x8003395C). `thunk_FUN_80033600` needs asm. CodeWarrior GC/1.2.5n. Levers: "CodeWarrior SDK units" in the [playbook](../../evidence/compiler-lever-playbook.md).

## Attempts

- 2026-12-22: moved out of `platform_dolphin_sdk_suite` with its code unchanged. Result: open, 2/5.
- 2026-12-22 (second pass): 3/5. fn_800336B4 is 153/158: only the frame differs (64 bytes against 48). fn_800335FC (thunk_FUN_80033600) is asm in retail.
- 2026-12-22 (assembly exception): 4/5. `thunk_FUN_80033600` matches. Open: `fn_800336B4` 153/158, frame only.
- 2026-12-22 (assembly exception): 5/5. The frame of `fn_800336B4` comes from a pointer to the queue in each of the two inline helpers (reset functions and threads).
