# VexxAI

- **Source:** `src/game/VexxAI.cpp`, with `state_machine.hpp`, `state.hpp`, `state_list.hpp` and `minigame_referee.hpp` (`CBaseVexxAI`). The file name is from the PS2 build.
- **Range:** 0x8019A564-0x8019C024, 31 functions; `.rodata` 0x8027D470-0x8027D59C; `.bss` 0x8031E748-0x8031E768
- **Status:** Matching, 31/31

## Attempts

- 2026-12-26: joined from 31 units (`fn_8019a564` to `fn_8019bff8`) on real classes. No exception.
  - **Layout.** Retail has large functions, the static initializer, small functions and `_GLOBAL_.I`. A real static object makes both initializer functions. The small
    functions are `inline` and stand at the top, in the order of retail: GCC writes them behind the static initializer in the order of their definition.
  - `CStateMachine` and `CState` have only inline functions here, so their headers have `#pragma interface` and this file `#pragma implementation`.
    `CStateList` has a header of its own without it: GCC would emit its two functions, and retail has them only inside others.
  - The build compares six method tables with retail. INFERRED: the names `CVexxJumpingCinemaAI` and `CVexxYabuCinemaAI`.
  - `Update`: a small `Front(m_steps)` at each use, no local reference.
  - **Destructors.** `~CStateMachine` is a real one. Those of `CBaseVexxAI` and the three opponents are written out for the GameCube build (`Destroy`), and are real
    destructors for a port. Retail has the result of `for_each` at `r1+9` in `~CStateMachine` and at `r1+16` in the four others, with the functor at `r1+8` in all five.
    A functor by reference gives the first, by value the second, and the four contain `~CStateMachine` as an inline copy. About 60 forms tried, `-finline-functions` as a test too.
  - `MoveTo` reads named constants: behind its two is one of a removed function, and literals of an inline function would come after it.
