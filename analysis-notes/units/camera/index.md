---
unit: game/camera
symbol: camera
status: pending
score: 0/14
updated: 2026-12-23
levers: []
---

# camera

## Summary

`CCamera`, 0x800DCD78-0x800DDBA4. Not written yet: the source is empty.

## Attempts

- 2026-12-23: disassembly read only, no code. Ready parts for the large functions: `InvertSRT` in `fn_8018d5ec.cpp`, `setEulerRotation` in `prop.cpp`,
  `Normalize` in `swoosh.cpp`. The `view` starts at offset 616, the shake offset is at 1056.
