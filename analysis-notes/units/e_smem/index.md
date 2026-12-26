---
unit: game/smem
symbol: smem
status: matched
score: 7/7
updated: 2026-12-21
levers: []
---

# smem

## Summary

Per-frame scratch memory: two buffers, a marker stack and three overlay statistics.

## Attempts

- 2026-12-21: Rewrote on a Statistic struct with Set and Add. Lever: the empty string literal sits between two functions' constants because an inline allocate helper is defined there. .rodata 0x802588A0-0x802588D8. Result: matched, 7/7.

The source file was `smem.cpp` until 2026-12-26; it is `E_SMem.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x802587C0-0x802588E8 (was 0x802587C0-0x802588D8). `verify_unit.py` -> 7/7 functions, `main.dol` identical.
