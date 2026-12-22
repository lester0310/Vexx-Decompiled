---
unit: game/sdk_os_exit
symbol: fn_80035590
status: matched
---

# sdk_os_exit

Dolphin runtime program exit, 0x80035590 - 0x80035624. Split from `sdk_os_reboot`, a separate original file with no asm left in it.

## Attempts

- 2026-12-22: 3/3, promoted. `Exit(int)` needs the unused status parameter and an indexed loop over the destructor table.
