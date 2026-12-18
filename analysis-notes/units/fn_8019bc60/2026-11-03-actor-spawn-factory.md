# `fn_8019BC60` actor spawn factory

The retail listing for `fn_8019BC60` (`0x8019BC60`–`0x8019BCE0`) allocates `0x2F0` bytes, initializes the new actor through `fn_8019AC68`, stores the parent at offset `0x268`, links the safe pointer at `0x2A4` to argument 2, registers the pair with `fn_801936B4`, and spawns it in the parent’s level (`parent + 0x58`) with a null owner. It then removes public setting `4`, copies the parent position at `+0x48` to the new actor, and returns it. Implemented this ordered flow. Unit remains `NonMatching`; no build or byte comparison was performed.
