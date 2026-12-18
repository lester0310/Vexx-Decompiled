# `fn_801B3644` exact constant match

- Retail range: `0x801B3644`–`0x801B364C` (`0x8` bytes).
- ProDG emits `38600001 4e800020`, exactly matching the retail object text.
- Candidate and retail objects have no relocations.
- The unit is promoted to `Matching`.

Verification: `ninja -v build/GJXP51/src/game/fn_801b3644.o`, `objdump -s
-j .text` on both objects, and `objdump -r` on both objects.
