# `fn_80167504` two-field setter

- Target: `0x80167504`, 12 bytes
- Retail instructions: `stw r4,0x5C(r3); stw r4,0x3C(r3); blr`
- Source: `src/game/fn_80167504.cpp`
- Recovered behavior: copy the second argument to object offsets `0x5C` and
  `0x3C`, in that order.

The unit remains `NonMatching` until the ProDG object is checked against the
12 retail bytes.
