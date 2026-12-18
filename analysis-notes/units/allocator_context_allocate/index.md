---
unit: game/allocator_context_allocate
symbol: fn_80159910
status: matched
score: 24/24
updated: 2026-12-17
levers: [record-form-mr]
---

# allocator_context_allocate

## Summary

Context allocate (unused context argument). Pure C++, 0 asm.

## Attempts

- 2026-12-17: Removed inline asm and register pin; fresh local for the null test. verify_unit OK 24/24, asmcheck 0, DOL SHA-1 OK.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
