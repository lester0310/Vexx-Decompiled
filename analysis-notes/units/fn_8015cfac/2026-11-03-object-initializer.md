# `fn_8015CFAC` object initializer

Retail range: `0x8015CFAC`–`0x8015CFDC` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_8015CB8C_text.s` stores `lbl_802B3010` at `self + 0x4C`, then calls `fn_8012FFD8` without changing the incoming `r3` or `r4`. The callee listing in `build/GJXP51/asm/auto_01_801236B8_text.s` uses both registers as inputs. `config/GJXP51/symbols.txt` identifies `lbl_802B3010` as a 0x60-byte data object. The source recovery writes the table pointer and forwards both arguments.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
