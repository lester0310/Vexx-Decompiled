---
unit: game/VexxAllocator
symbol: VexxAllocator
status: matched
score: all
updated: 2026-12-26
levers: []
---

# VexxAllocator

## Attempts
- 2026-12-26: CVexxGameAllocator is a real class (vexx_allocator.hpp), with its five methods in the allocator_context_* files and allocator_flush; the compiler writes its method table (0x802B21A0, 56 bytes, unit VexxAllocator_table). The retail symbol is called __vt__14CGameAllocator, but all five slots are CVexxGameAllocator.
