---
unit: game/allocator_context_debug
symbol: fn_80159970
status: matched
score: 28/28
updated: 2026-12-17
levers: [record-form-mr]
---

# allocator_context_debug

## Summary

Debug allocate that falls back to fn_8013890C(total, tag, detail). Pure C++, 0 asm.

## Attempts

- 2026-12-17: Removed inline asm and three register pins; fresh local for the null test; dropped the unused __nwa__ alias. verify_unit OK 28/28, asmcheck 0, DOL SHA-1 OK.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
