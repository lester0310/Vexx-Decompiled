# `fn_80189190` cliff edge dispatch

Retail listing: `build/GJXP51/asm/game/fn_80189190.s` (`0x80189190`–`0x801892EC`, `0x15C` bytes).

The function first calls an indirect query through the object returned by `fn_800D2ACC`; a true result dispatches player callback event `0x2E` and returns. If `fn_8018F064(self)` is true, it also returns. Otherwise it reads the player's position, updates cliff-relative position using the first `lbl_802A7AD8` value (`0.4f`), and calls `OrientPlayerOnCliff`.

It then checks the physics value at `self + 0x144`'s `+0x10` (or zero when physics is absent) against `0.5f`. Above that threshold, it examines fields `+0x5A8` then `+0x5A4` against `-0.5f` and `0.5f`, dispatching callback events `0x2A` through `0x2D` for out-of-range values. Any chosen callback exits the function. If no event is dispatched and `self + 0x37FC` is nonzero, it calls `fn_801EE2D0(self + 0xF68)`.

The C++ preserves the order and the unordered comparison paths (`!(x <= upper)` / `!(x >= lower)`) used by the retail branches. The unit remains `NonMatching`; no compiler comparison was run.
