---
unit: game/allocator_context_release
symbol: fn_801599E0
status: matched
score: 23/23
updated: 2026-12-17
levers: [split-lwzu]
---

# allocator_context_release

## Summary

Context release to the pool or delete[]. Pure C++, 0 asm.

## Attempts

- 2026-12-17: Removed inline asm and register pins; typed header view keeps lwz and addi apart. verify_unit OK 23/23, asmcheck 0, DOL SHA-1 OK.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
