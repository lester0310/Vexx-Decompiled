---
unit: game/Blending
symbol: Blending
status: matched
updated: 2026-12-26
levers: []
---

# Blending

## Summary

`Blending::ConstantBlend` at 0x80208828-0x802088D4, and `.rodata` 0x80289B40-0x80289B94.

## Attempts

- 2026-12-26: `BlockPool` and `TransformBox` became files of their own (evidence: `units/blockpool/index.md`). The PS2 build also has nothing of those two next to `ConstantBlend`. No code reads the constants pi, 1 and 0.5.
