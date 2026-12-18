# `fn_80193CC4` physics and collision setup

The retail listing is `build/GJXP51/asm/game/fn_80193cc4.s`, covering `0x80193CC4` through `0x80193D54` (`0x90` bytes). It ensures actor physics exists, writes `lbl_8027CD08` to the three float components at physics offsets `0x1C`, `0x20`, and `0x24`, enables collision with `SetCollides__6CActorFi(actor, 1)`, and sets bit `0x20` in the actor word at `+0x40`.

It then calls `fn_80182754(actor)` and, if the result is non-null, calls it a second time and clears bit `0x2` in the returned object's word at `+0x5C4`. The source in `src/game/fn_80193cc4.cpp` retains this call order. It remains `NonMatching`; no compiler comparison was run.
