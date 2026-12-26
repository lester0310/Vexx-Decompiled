---
unit: game/BlockPool
symbol: BlockPool
status: matched
updated: 2026-12-26
levers: []
---

# BlockPool

## Summary

`BlockPool`, 5 functions at 0x8020860C-0x80208828, and `.rodata` 0x80289AF8-0x80289B40. The file name is INFERRED, from the class.

## Attempts

- 2026-12-26: split off from `Blending`, together with `TransformBox`. Between `MemoryBucket` and `Backdrop` retail has three copies of the strings of `x_debug.hpp`, so three source files, and the code there has three unrelated parts. That each part has one copy is INFERRED: a file without code left could also own one. The same bytes come out with any border, so `main.dol` proves nothing about them.
