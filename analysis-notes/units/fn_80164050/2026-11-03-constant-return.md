# `fn_80164050` constant return

- Target: `0x80164050`, 8 bytes
- Retail instructions: `li r3,1; blr`
- Source: `src/game/fn_80164050.cpp`
- Recovered behavior: return integer value `1`.

This is a source-level reconstruction from the retail DOL bytes. The current
object/report predates the source edit; keep the unit `NonMatching` until a
fresh ProDG compile confirms the 8-byte output.
