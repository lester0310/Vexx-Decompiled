# `fn_80195054` player state initializer

The retail listing in `build/GJXP51/asm/game/fn_80195054.s` shows three constant stores through `r3` followed by a return:

```text
li r9, 1
li r0, 5
stw r9, 0xB10(r3)
stw r0, 0xA6C(r3)
stw r9, 0xB14(r3)
blr
```

The source now writes those same 32-bit values at the corresponding byte offsets. `0xA6C` is also written by the adjacent `fn_80195070` setter and is used as a player state/flag word by other recovered routines. This object remains `NonMatching`; no byte comparison or dashboard regeneration was done.
