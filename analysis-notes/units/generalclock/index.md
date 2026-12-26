---
unit: general_clock
status: matched
score: 12/12
updated: 2026-12-24
---

# general_clock

`CGeneralClock` (0x800B2C2C-0x800B3150), a clock with its own units and speed. Method names and argument types come from the PS2 release; field names and `CTime` are guesses.
Compiled with `-mps-float` (the frame of `AddSeconds` is 8 bytes larger per saved float register).

## Attempts

- 2026-12-24: 12/12. The time is a nested struct whose fields are read and written through small inline methods (gives the `addi rN,r3,16` pointer). `Set` must stand before the constructor of `CTime`, or it is called instead of expanded.
  The pool has two zeros that no instruction reads (0x80266FD8, 0x80266FF0); they are written as `extern const float`, the known form for constants of functions that the original linker removed.

The source file was `general_clock.cpp` until 2026-12-26; it is `GeneralClock.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x80266F58-0x80266FF8 (was 0x80266F68-0x80266FF8). `verify_unit.py` -> 12/12 functions, `main.dol` identical.
