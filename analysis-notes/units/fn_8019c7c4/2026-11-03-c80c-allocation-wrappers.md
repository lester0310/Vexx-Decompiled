# `fn_8019C7C4` and `fn_8019C80C` allocation wrappers

The retail listings show two allocation wrappers. `fn_8019C7C4` allocates `0x280` bytes and passes the allocation plus its three incoming arguments to `fn_8019CA94`; `fn_8019C80C` does the same with a `0x268` allocation and `fn_8019CCBC`. In both cases, the wrapper returns the initializer’s r3 result. Implemented both call sequences; units remain `NonMatching`, with no build or byte comparison run.
