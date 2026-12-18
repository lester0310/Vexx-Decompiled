# `fn_80195070` player state setter

The retail listing in `build/GJXP51/asm/auto_01_80195054_text.s` shows three instructions:

```text
li r0, 1
stw r0, 0xA6C(r3)
blr
```

This is a one-argument C++ member-style setter: it writes `1` to the 32-bit field at object offset `0xA6C`. The neighboring initializer `fn_80195054` writes `5` at the same offset, and other recovered player routines treat `0xA6C` as a bit/state word. The C++ stub now performs the observed store. The object remains `NonMatching`; no byte comparison or dashboard regeneration was done.
