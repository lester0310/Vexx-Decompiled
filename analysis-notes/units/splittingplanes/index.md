---
unit: game/splitting_planes
symbol: CSplittingPlanes::Load
status: matched
score: 4/4
updated: 2026-12-22
levers: []
---

# Splitting plane loader and ownership

The loader constructs 36-byte plane records and reads two index arrays per plane. The retail code assumes trusted input, including a name length that fits its 1024-byte buffer. The destructor walks the array backwards using the count stored eight bytes before the first record.

## Attempts

- 2026-12-22: Stock ProDG 4/4 exact (312 instructions). Inline chunk helpers and a loop limit reloaded after each chunk reproduced the loader schedule. asmcheck 0, lint 0, retail SHA-1 OK. Report, dashboard and pending list regenerated.

The source file was `splitting_planes.cpp` until 2026-12-26; it is `SplittingPlanes.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x8026B028-0x8026B0D8 (was 0x8026B070-0x8026B0D8). `verify_unit.py` -> 4/4 functions, `main.dol` identical.
