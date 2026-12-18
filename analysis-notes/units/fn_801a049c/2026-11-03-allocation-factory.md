# `fn_801A049C` allocation factory

Retail range: `0x801A049C`–`0x801A04C4` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_8019A048_text.s` calls `__nw__FUi` with size `0x2E8`, passes the returned pointer to `fn_801F0E60`, then returns with `r3` unchanged. The initializer listing in `build/GJXP51/asm/auto_01_801CD790_text.s` preserves that same pointer in `r3` through its return. The C++ recovery in `src/game/fn_801a049c.cpp` allocates, initializes, and returns the object; it adds no allocation null check, matching retail control flow.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
