# `fn_801A2EEC` and `fn_801A3278` pair-float setters

The retail listings in `build/GJXP51/asm/game/fn_801a2eec.s` and `fn_801a3278.s` are identical:

```text
stfs f2, 0x278(r3)
stfs f1, 0x274(r3)
blr
```

With `r3` as the object pointer, the first float argument in `f1` is stored at byte offset `0x274`, and the second float argument in `f2` is stored at `0x278`. Both source stubs now implement these two stores. Their objects remain `NonMatching`; no byte comparison or dashboard update was performed.
