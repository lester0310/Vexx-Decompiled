# `fn_80196A78` identity return

- Target: `0x80196A78`, 8 bytes
- Retail instructions: `mr r3,r4; blr`
- Source: `src/game/fn_80196a78.cpp`
- Recovered behavior: return the second pointer argument unchanged; `r3` on
  entry is unused and `r4` is copied to the return register.

The unit remains `NonMatching` pending a ProDG object comparison.
