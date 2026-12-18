# `fn_801BCCE8` constant false result

- Retail range: `0x801BCCE8`–`0x801BCCF0` (`0x8` bytes).
- The retail body at `build/GJXP51/asm/auto_01_801A4FBC_text.s` loads `0` into the integer return register and returns.
- Source returns integer `0`. The ProDG object emits `38600000 4e800020`,
  exactly matching the retail object text section; both objects have no
  relocations. The unit is now promoted to `Matching`.

Verification:

- `ninja -v build/GJXP51/src/game/fn_801bcce8.o`
- `objdump -s -j .text build/GJXP51/src/game/fn_801bcce8.o`
- `objdump -s -j .text build/GJXP51/obj/game/fn_801bcce8.o`
- `objdump -r` on both objects: no relocations

Handoff:

- Target: `fn_801BCCE8`, promoted from `NonMatching` to `Matching`.
- Result: 8/8 text bytes match (`38600000 4e800020`); no relocations.
