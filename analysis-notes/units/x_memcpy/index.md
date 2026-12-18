---
unit: game/x_memcpy
symbol: x_memcpy__FPvPCvi
status: matched
score: 88/88
updated: 2026-12-17
levers: [unsigned-do-while-ctr-loop]
---

# x_memcpy

## Summary

Overlap-safe memory copy (forward or backward, byte prefix, word body, byte
tail). Previously an 88-instruction top-level asm block; now pure C++ with
0 asm.

## Attempts

- 2026-12-17: The host C++ branch with `while (n--)` loops was 408/352 bytes
  and produced compare-and-branch loops. SN GCC emits `mtctr`/`bdnz` only for
  `do { } while (--n)` with an unsigned count. One `unsigned int n` that first
  holds the source address (for `& 3`) and then each loop count reproduces
  retail's CTR use (`mtctr r4` ... `mfctr r11`). OK 88/88 on the first
  candidate of that shape. Host-only guards (negative count throw,
  `game_size_t` pointer casts) do not change the GC code. asmcheck 0,
  DOL SHA-1 OK.

## Sources

- [Asm removal session](../../sessions/2026-12-17-asm-removal-allocators.md)
