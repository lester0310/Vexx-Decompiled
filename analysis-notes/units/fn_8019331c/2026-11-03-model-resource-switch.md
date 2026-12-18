# `fn_8019331C` model resource switch

Retail listing: `build/GJXP51/asm/game/fn_8019331c.s` (`0x8019331C`–`0x801933F0`, `0xD4` bytes).

The routine copies up to `0x7F` bytes from its second argument into a 128-byte stack buffer, terminates it, uppercases it, then searches for the rodata string `JINX_MODEL.ATF` (`lbl_80279EC0`). If found and `self + 0xCB0` contains a resource, it calls `fn_800D18A0(self, resource)` and clears that slot. If the marker is absent and the slot is empty, it moves the pointer from `self + 0x90` into `self + 0xCB0` and clears `self + 0x90`. It always finishes by calling `fn_800D25F8(self, arg2, arg3)`.

`src/game/fn_8019331c.cpp` expresses the filename check and both resource state paths. It remains `NonMatching`; no compiler comparison was run.
