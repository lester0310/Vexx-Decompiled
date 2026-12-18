# `fn_801968CC` player float setter

- Target: `0x801968CC`, 8 bytes
- Retail instructions: `stfs f1,0xA74(r3); blr`
- Source: `src/game/fn_801968cc.cpp`
- Recovered behavior: store the float argument at player offset `0xA74`.

The source uses explicit C linkage and a C++98 pointer/offset expression. The
unit remains `NonMatching` until a fresh ProDG compile confirms the 8-byte
output.
