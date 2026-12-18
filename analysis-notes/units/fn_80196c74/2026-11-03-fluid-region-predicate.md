# `fn_80196C74` fluid region predicate

Retail listing: `build/GJXP51/asm/game/fn_80196c74.s` (`0x80196C74`–`0x80196CE0`, `0x6C` bytes). The local offset constants are `(0.0f, 0.35f, 0.0f)`.

The routine transforms that local offset to world space with `WorldPosition__6CActorCFRC7vector3`, using the actor as the transform source. It queries `FluidRegionContaining__6CLevelCFRC7vector3` on the level pointer at actor `+0x58` and returns `1` when the result is nonnull, otherwise `0`. The level-query signature is also used in `src/game/player_water_exit.cpp`.

`src/game/fn_80196c74.cpp` now expresses this flow in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
