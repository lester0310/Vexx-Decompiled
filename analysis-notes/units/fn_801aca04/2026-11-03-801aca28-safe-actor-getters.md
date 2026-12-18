# Embedded safe actor pointer getters

- `fn_801ACA04` (`0x801ACA04`–`0x801ACA28`) applies the safe pointer conversion operator to the member at object offset `0x7A4` and returns the resulting `CActor*`.
- `fn_801ACA28` (`0x801ACA28`–`0x801ACA4C`) applies the same conversion operator to the member at offset `0x7B0` and returns the resulting `CActor*`.
- Supporting evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s` shows the member offsets and calls; `build/GJXP51/asm/game/safe_ptr_access.s` shows the operator loads the target pointer at safe pointer offset `+8`. Both source units remain `NonMatching` pending ProDG compilation and byte comparison.
