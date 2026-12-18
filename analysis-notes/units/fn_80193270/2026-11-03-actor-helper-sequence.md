# `fn_80193270` actor helper sequence

The retail listing is `build/GJXP51/asm/game/fn_80193270.s`, covering `0x80193270` through `0x801932A4` (`0x34` bytes). It forwards the actor in `r3` to `fn_800BCCFC`, then forwards the same actor in `r3` to `fn_80184420`, and returns without additional work.

The `fn_80184420` listing initializes its own subsequent call arguments, supporting the one-argument call from this wrapper. Source is in `src/game/fn_80193270.cpp`; configure leaves it `NonMatching`. No compiler comparison was run.
