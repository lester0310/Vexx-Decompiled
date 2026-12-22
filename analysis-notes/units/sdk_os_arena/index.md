---
unit: game/sdk_os_arena
symbol: fn_8003151C
status: matched
score: 4/4
updated: 2026-12-21
levers: [data ownership]
---

# sdk_os_arena

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: written from the retail disassembly and promoted, 4/4, DOL SHA-1 OK. `lbl_80320508` is 4 bytes, not 0x18; the rest of the gap is unowned.
