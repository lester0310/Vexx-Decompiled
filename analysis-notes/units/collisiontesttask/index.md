---
unit: game/blocking_collision_timer
symbol: fn_80218D2C
status: matched
score: 4/4
updated: 2026-12-22
levers: []
---

# blocking_collision_timer

## Summary

Timed test for a blocking collision between two points, each on an actor or fixed in the world (0x80218D2C-0x8021914C). Cut from post_processing_effects on 2026-12-22 along the source-file boundary shown by its own `.rodata` group (0x8028AF1C). Built with `-mps-float`.

## Attempts

- 2026-12-22: written from the disassembly. 3/4 match; `fn_80218DE8` is 150/155.
- 2026-12-22: matched, 4/4. `Advance` always ends with `Stop()`: both the early "actor is gone" case and the case without debug drawing jump to that call, so it stands after
  the `if`/`else`. The call was inside the debug block before, which also explained the `r9`/`r11` difference: retail has a block boundary there.
- 2026-12-22: the class is in `blocking_timer.hpp` with `#pragma interface`. In the `.cpp`, the compiler emits a second virtual table (56 bytes) once the unit is linked.
  `verify_unit` does not see this; only the `main.dol` checksum does.

The source file was `blocking_collision_timer.cpp` until 2026-12-26; it is `CollisionTestTask.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x8028AEAC-0x8028AF48. `verify_unit.py` -> 4/4 functions, `main.dol` identical.
