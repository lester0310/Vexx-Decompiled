---
unit: game/sdk_os_alloc
symbol: fn_8003120C
status: matched
score: 6/6
updated: 2026-12-21
levers: [fixed order pointer compare]
---

# sdk_os_alloc

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: written from the retail disassembly and promoted, 6/6, DOL SHA-1 OK. In `fn_80031440` the arena start is added and aligned in two statements; compare cells as pointers, not integers, in `fn_8003120C`.
