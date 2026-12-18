# `fn_801B4C20` exact field predicate match

- Retail range: `0x801B4C20`–`0x801B4C34` (`0x14` bytes).
- Source returns whether the word at object offset `0x5D0` equals `3`.
- ProDG emits `806305d0 68630003 20030000 7c601914 4e800020`,
  exactly matching the retail object text.
- Candidate and retail objects have no relocations.
- The unit is promoted to `Matching`.

Verification: `ninja -v build/GJXP51/src/game/fn_801b4c20.o`, `objdump -s
-j .text` on both objects, and `objdump -r` on both objects.
