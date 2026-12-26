# AnimTimer

- **Source:** `src/game/AnimTimer.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800F9D24-0x800FA318; `.rodata` 0x8026AAF0-0x8026AB80
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`anim_timer.hpp`, on `CAnimLinkToken` and `CGameClassAllocator`); the method table (0x802AF390, 40 bytes) comes from our source. All functions exact, no exception. `AddLink` makes a `CAnimTimer` where a `CAnimLink` belongs: an error of the original. It has the constructor expanded; a private inline constructor with the same list gives that, because an inline default constructor goes to the end of the object. `Init` and `AddLink` are declared virtual here, so the table is right also while `anim_link.hpp` does not say so.
- 2026-12-26: the file owns more of its data: .rodata 0x8026AAA8-0x8026AB80 (was 0x8026AAF0-0x8026AB80). `verify_unit.py` -> 10/10 functions, `main.dol` identical.
