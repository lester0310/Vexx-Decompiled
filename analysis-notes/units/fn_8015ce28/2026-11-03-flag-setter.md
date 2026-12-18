# `fn_8015CE28` flag setter

- Target: `0x8015CE28`, 12 bytes
- Retail instructions: `li r0,1; stw r0,0x88(r3); blr`
- Source: `src/game/fn_8015ce28.cpp`
- Recovered behavior: set the field at object offset `0x88` to `1`.

The unit remains `NonMatching` until ProDG confirms the 12-byte output.
