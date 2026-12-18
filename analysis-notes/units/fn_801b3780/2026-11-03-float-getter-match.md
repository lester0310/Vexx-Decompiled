# `fn_801B3780` exact float getter match

- Retail range: `0x801B3780`–`0x801B3788` (`0x8` bytes).
- Source returns the float at object offset `0x5AC`.
- ProDG emits `c02305ac 4e800020`, exactly matching the retail object text.
- Candidate and retail objects have no relocations.
- The unit is promoted to `Matching`.

Verification: `ninja -v build/GJXP51/src/game/fn_801b3780.o`, `objdump -s
-j .text` on both objects, and `objdump -r` on both objects.
