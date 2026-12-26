# x_std_string

- **Source:** `src/game/x_std_string.cpp` and `x_std_string.hpp`: `x_std::string`. The original file is `x_string.cpp`; that name is used here by the C text functions (0x801398F0).
- **Range:** 0x80014AC8-0x80016A84, 45 functions; `.rodata` 0x80258DCC-0x80258DD4 (`npos`, `""`); `.bss` 0x802E7E8C
- **Status:** Matching, 45/45

## Attempts

- 2026-12-26: joined from 18 units as the real class, without raw offsets. `x_strings.cpp` was not part of it: it is SDK debugger code.
  - Everything from `set_string_allocator` (0x80015C1C) on is an inline function that the compiler wrote behind the others. So the constructors, `Delete` and most methods were inline in the header or below the others in the file.
  - Order in the class decides what is expanded: `Delete` stands behind the destructor and `Grow`, which call it, and before the constructors.
  - `npos` has its value in the class (`static const uint npos = 0xFFFFFFFF;`); with the value in the file, the functions load it from memory.
  - INFERRED names: `x_remove_end` (0x80015358), `x_left` (0x8001542C), `x_right` (0x80015648), and the private helpers.
  - The bare pair `#pragma implementation` / `#pragma interface` before the inline methods in the `.cpp` writes out only those. `#pragma implementation "x_std_string.hpp"` also wrote 16 helpers of the class that retail does not have.
- 2026-12-26: the file owns more of its data: .rodata 0x80258D64-0x80258DE0 (was 0x80258DCC-0x80258DE0); .data 0x8029CB68-0x8029CB78. `verify_unit.py` -> 45/45 functions, `main.dol` identical.
- 2026-12-26: the first two strings (0x80258D64-0x80258D98) moved to the new unit `x_std`: retail has the pair twice, so two source files.
