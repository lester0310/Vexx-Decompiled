---
unit: game/TransformBox
symbol: TransformBox
status: matched
updated: 2026-12-26
levers: []
---

# TransformBox

## Summary

One function at 0x802088D4-0x80208A08, and `.rodata` 0x80289B94-0x80289C34. File name and borders are INFERRED.

## Attempts

- 2026-12-26: split off from `Blending` (evidence: `units/blockpool/index.md`). No code reads the 22 floats; they are left from functions that the original linker removed, and what those did is not known.
