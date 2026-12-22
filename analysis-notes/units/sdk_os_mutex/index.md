---
unit: game/sdk_os_mutex
symbol: fn_80035624
status: matched
---

# sdk_os_mutex

Dolphin OS mutexes, 0x80035624 - 0x80035694. Split from `sdk_os_reboot`; the linker kept only the function threads call when they end.

## Attempts

- 2026-12-22: 1/1, promoted on the first compile with `long` types and one named `next`.
