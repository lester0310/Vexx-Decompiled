# `fn_80193FE8` actor public setting

Retail listing: `build/GJXP51/asm/game/fn_80193fe8.s` (`0x80193FE8`–`0x80194028`, `0x40` bytes).

The function clears bit `0x2` in the actor word at `+0x44`, sets bit `0x20` at `+0x40`, and calls `AddPublicSetting__6CActorFQ26CActor17PublicSettingType(actor, 0x40000)`. The `rlwinm` mask `31..29` clears only the `0x2` bit.

`src/game/fn_80193fe8.cpp` expresses those flag changes and the public-setting call. It remains `NonMatching`; no compiler comparison was run.
