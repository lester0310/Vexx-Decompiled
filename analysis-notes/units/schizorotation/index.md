---
unit: schizo_rotation
status: matched
score: 3/3
updated: 2026-12-24
---

# schizo_rotation

`CRealTimeProfiler::Install` and `Remove` (only an empty class is left in the release) and `CSchizoRotation::BuildAngles`, which turns a quaternion
into three angles (0x800B680C-0x800B69FC). Compiled with `-mps-float`.

## Attempts

- 2026-12-24: 3/3 from nothing. The products with `w` come first, and two matrix elements are computed only after the sine is limited.

The source file was `schizo_rotation.cpp` until 2026-12-26; it is `SchizoRotation.cpp` now.
