# `fn_80193C78` camera and angle setup

The retail listing is `build/GJXP51/asm/game/fn_80193c78.s`, covering `0x80193C78` through `0x80193CC4` (`0x4C` bytes). It passes `self` to `fn_80197AB0`, passes that result to `fn_801AB574`, stores `lbl_8027CD00` at `self + 0x59C`, normalizes `lbl_8027CD04` with `x_ModAngle2__Ff`, and stores the result at `self + 0xE30`.

The source is `src/game/fn_80193c78.cpp`. Configure keeps the unit `NonMatching`; no compiler comparison was run.
