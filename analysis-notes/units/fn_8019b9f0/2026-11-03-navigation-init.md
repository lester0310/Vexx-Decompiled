# `fn_8019B9F0` navigation initialization

The retail listing is `build/GJXP51/asm/game/fn_8019b9f0.s`, covering `0x8019B9F0` through `0x8019BA54` (`0x64` bytes).

It first calls `fn_800BCCFC(actor)`. It then checks the pointer at `actor->context + 0x104`. When present, it queries `fn_800767E4` with that node collection and the position data at `actor->field_0x268 + 0x48`, stores the returned index at `actor + 0x2CC`, and fills the 16-byte range `[actor + 0x2D4, actor + 0x2E4)` with `0xFFFFFFFF` through `fn_802526CC`.

The helper listing for `fn_800767E4` shows it returns the nearest navigation node's index or `-1`; `fn_802526CC` copies one 32-bit value across its destination range. The recovered source remains registered as `NonMatching`; no compiler comparison was run.
