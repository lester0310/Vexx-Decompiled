# MiniGameCameraBehavior

- **Source:** `src/game/MiniGameCameraBehavior.cpp` (0x801ACDBC-0x801ADE40, 11 functions, `.rodata` 0x80281028-0x80281168), `fn_801ade40.cpp` (the constructor),
  `mini_game_camera_setup.cpp` (0x801ADEB0-0x801AE064, 6 functions, `.rodata` 0x80281170-0x8028117C), `mini_game_camera.hpp`
- **Status:** Matching, 18/18, but still three files. INFERRED: the file name, from the class.

## Attempts

- 2026-12-25: 17 of 18 units written as the class `CMiniGameCameraBehavior` (792 bytes). No exception.
  - `AdjustLineOfSight`: field 752 is a mode, not a flag. `GetDesiredLOSHorz` of the PS2 build tests it for 2 and for 1. A `switch` with an empty case for 2 gives the block boundary behind retail's `fmr f30,f31`.
    `Position(this)` written out twice, not kept in a local, gives `addi r9; mr r28,r9`.
  - The list of the actors is a base class with an `operator delete` and an inline destructor in the derived class: the destructor passes 0, not 2.
  - The five list functions (0x80254298, 0x8025442C, 0x8025462C, 0x802546E0, 0x802547E0) have their PS2 names now.
- 2026-12-25, the constructor (open): about 250 forms compiled as a class member, none exact. The plain initializer list gives 19/28: we load 0.65 before the stores, retail after the store of 0.7.
  Constant from an inline function or a mutable object: 21/28 (the load is late, but its `lis` too). A second base class with both floats: 23/28, but PS2 sets the method table before the floats, which speaks against it.
  The old form in `fn_801ade40.cpp` (extern "C", nested `do { } while (0)`) stays until a real form is found. Then join the three files.
- 2026-12-25, idea for the constructor from `GameMaterial`: a constant of an inlined function loads late. The spare pair 0.7 and 0.65 at 0x80281160 would be the separate copy of such a function. Not tried in all forms.
