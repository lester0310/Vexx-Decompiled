# `fn_80196258` rotation and physics reset

Retail listing: `build/GJXP51/asm/game/fn_80196258.s` (`0x80196258`–`0x801962C4`, `0x6C` bytes). `lbl_802A7A3C` is `0.36f`; `lbl_8027CDEC` is `0.0f`.

The routine first calls `fn_80196F8C(actor, 1, 0.36f, 0.36f)`. It then creates actor physics with `AddPhysics__6CActorFv(actor)` if actor `+0x114` is null and clears the three floats at physics `+0x1C`, `+0x20`, and `+0x24`.

`src/game/fn_80196258.cpp` now expresses this sequence in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
