# `fn_80196F8C` vector update behavior

Retail listing: `build/GJXP51/asm/game/fn_80196f8c.s` (`0x80196F8C`–`0x80197030`, `0xA4` bytes).

The function first calls `fn_800C2D8C(self)`. When its integer flag is nonzero, it follows `self + 0x20C` to a nested pointer at `+0x8` and stores the first float argument at nested offset `+0x8`, the second at `+0xC`, then the first again at `+0x10`. The retail code checks the `+0x20C` pointer before loading the nested pointer; it does not check the nested pointer before the stores. The source preserves that behavior and repeated lookup order.

`src/game/fn_80196f8c.cpp` now expresses these operations in C++. The object remains `NonMatching`; no compiler comparison was run.
