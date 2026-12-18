# `fn_801B3778` zero return

- Target: `0x801B3778`, 8 bytes
- Retail instructions: `li r3,0; blr`
- Source: `src/game/fn_801b3778.cpp`
- Recovered behavior: return integer value `0`.

The ProDG object emits `38600000 4e800020`, exactly matching the retail object
text section; both objects have no relocations. The unit is now promoted to
`Matching`.

Verification:

- `ninja -v build/GJXP51/src/game/fn_801b3778.o`
- `objdump -s -j .text build/GJXP51/src/game/fn_801b3778.o`
- `objdump -s -j .text build/GJXP51/obj/game/fn_801b3778.o`
- `objdump -r` on both objects: no relocations

Handoff:

- Target: `fn_801B3778`, promoted from `NonMatching` to `Matching`.
- Result: 8/8 text bytes match (`38600000 4e800020`); no relocations.
- Commit: `77be02d` (`Match fn_801B3778 constant return`).
- Blocker: the report rebuild reached unrelated `fn_80196720.cpp`, which fails ProDG's C++98 conversion from `void *` to `const char *`; the selected unit itself compiled successfully.
- Next step: apply the same evidence-first workflow to the next queued constant/accessor unit, starting with `fn_801B023C` or `fn_801BCC18`.
