# `fn_801A7D04` float constant getter

Retail range: `0x801A7D04`–`0x801A7D10` (`0xC` bytes).

Both generated copies of the retail listing (`build/GJXP51/asm/auto_01_801A7BDC_text.s` and `build/GJXP51/asm/auto_01_801A4A48_text.s`) show `lis`/`lfs` loading `lbl_80280214` into `f1`, followed by `blr`. The symbol map identifies `lbl_80280214` as a 4-byte `.rodata` float object. The recovered implementation returns that constant directly from `src/game/fn_801a7d04.cpp`.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
