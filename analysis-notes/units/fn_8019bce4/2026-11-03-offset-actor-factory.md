# `fn_8019BCE4` offset actor factory

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019BCE4`–`0x8019BD74`, allocates and initializes a `0x2F0` actor, stores the parent at `+0x268`, links a null actor into the safe pointer at `+0x2A4`, and copies the 12-byte input vector to `+0x294`. It registers the new actor with `fn_801936B4`, spawns it in the parent’s level (`parent + 0x58`) with null owner, sets its position from the parent’s vector at `+0x48`, and returns it. Recovered this flow; unit remains `NonMatching` and has not been compiled or byte-compared.
