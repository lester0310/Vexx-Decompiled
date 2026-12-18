# Actor flag bit helpers at `0x224`

- `fn_801B0A98` (`0x801B0A98`–`0x801B0AA8`) clears bit `0x8` in the 32-bit field at object offset `0x224`.
- `fn_801B0AA8` (`0x801B0AA8`–`0x801B0AB8`) sets bit `0x8` in that field.
- The retail listing shows the corresponding load, mask/OR, store, and return instructions in `build/GJXP51/asm/auto_01_801A4FBC_text.s`. Both source units remain `NonMatching` pending ProDG compilation and byte comparison.
