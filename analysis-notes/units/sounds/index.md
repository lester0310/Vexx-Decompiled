# Sounds

- **Class:** `CSounds`, the sounds of an actor, a particle or a level
- **Range:** 0x8007F0F4-0x80082434, 65 functions; `.rodata` 0x80261DE0-0x80262148

## Attempts

- 2026-12-26: `SoundsA` and `sounds_tail` are one file, `Sounds.cpp`, on the real class in `sounds.hpp` (it was in `actor_components.hpp`, without its fields). `verify_unit.py` -> 65/65; `.rodata` identical (872 bytes).
  - The file now also owns 0x80262020-0x802620B0 (144 bytes), which no file had: the texts and numbers of `Pitch`, `SetModulatorValues` and `SetCategoryValue`.
  - `ChangeVolume`, `ChangePan` and `ChangePitch` take (value, isRelative, seconds), as the PS2 names say. The flag had the name `isAbsolute`, but 1 adds to the old value. The callers in `PredefinedLinkEvents` stay exact.
  - The searches are inline members: retail holds the list in one register and reads the end again through `this`.
  - The structures of the audio driver need plain vectors. A `vector3` has a constructor, and then the address of the structure stays in a register (`SetOffset` 43 instead of 42 instructions).
  - `SetModulatorValues` has one argument here, two in the PS2 build.
- 2026-12-26: the file owns more of its data: .data 0x802A4B28-0x802A4B30. `verify_unit.py` -> 65/65 functions, `main.dol` identical.
