# `fn_8015F238` vector reset

- Retail range: `0x8015F238`–`0x8015F254` (`0x1C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, instructions at `0x8015F238`–`0x8015F250`.
- The function takes the object pointer in `r3` and stores `lbl_80275A7C` into float fields at offsets `+0x2DC`, `+0x2E0`, then `+0x2D8`. The DOL value at `lbl_80275A7C` is `0x00000000` (`0.0f`), so the routine resets three consecutive floats.
- Source reproduces the observed store order and remains `NonMatching`; it has not been compiled or byte-compared with ProDG.
