---
unit: game/actor_list_init
symbol: __ct list<safe_ptr<CActor>>
status: blocked
score: asm source 14/14; pure C++ 6/14
updated: 2026-12-17
levers: [empty-class-byte-copy]
---

# actor_list_init

## Summary

List constructor. Still uses inline asm (11 instructions); no pure C++ form matches yet.

## Attempts

- 2026-12-17: About 150 candidates. Best pure C++ is a volatile char copy at 6/14 (all instructions present, register and store order differ). Kept the asm source; see blocker notes.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
