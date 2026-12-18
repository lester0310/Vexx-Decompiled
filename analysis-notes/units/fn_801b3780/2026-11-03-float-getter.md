# `fn_801B3780` float getter

- Target: `0x801B3780`, 8 bytes
- Retail instructions: `lfs f1,0x5AC(r3); blr`
- Source: `src/game/fn_801b3780.cpp`
- Recovered behavior: return the float stored at object offset `0x5AC`.

The unit remains `NonMatching` until a fresh ProDG compile confirms the
8-byte output.
