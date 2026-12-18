# `fn_8019BF50` related actor spawn

The retail listing is `build/GJXP51/asm/game/fn_8019bf50.s`, covering `0x8019BF50` through `0x8019BFF8` (`0xA8` bytes).

It allocates `0x300` bytes, constructs the actor with `fn_8019B570`, stores the parent at `+0x268`, links the supplied target into the safe pointer at `+0x2A4`, and calls `fn_801936B4(parent, actor)`. It spawns the actor in the parent's level (`parent + 0x58`) with null owner, then copies the parent's position at `+0x48` via `SetPosition__6CActorFRC7vector3`. Finally it dereferences the global safe pointer `lbl_8031EB58` and copies the three words at the resolved actor's `+0x5A4` into the new actor at `+0x2F4`.

The source is in `src/game/fn_8019bf50.cpp`. The raw safe pointer accessor symbol uses a declaration-only alias; the function remains `NonMatching`, and no compiler comparison was run.
