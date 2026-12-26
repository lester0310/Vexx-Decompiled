# MiniGameCameraBehavior

- **Source:** `src/game/MiniGameCameraBehavior.cpp`, with `mini_game_camera.hpp`. INFERRED: the file name, from the class.
- **Range:** 0x801ACDBC-0x801AE064, 18 functions; `.rodata` 0x80281028-0x80281180
- **Status:** Matching, 18/18, one file. The constructor is an approved exception, **to be reviewed again**.

## Exception: the constructor (0x801ADE40), approved by the project owner on 2026-12-26

**1. Levers tested.** About 250 forms on 2026-12-25 and 122 on 2026-12-26 as a class member: at most 23 of 28 (table below). The approved form gives 28 of 28. Each part was taken out alone:

| Without | Exact instructions |
|---|---:|
| the outer `do { } while (0)` | 24/28 |
| the inner `do { } while (0)` | 20/28 |
| `minimum`, the unread pointer to the second limit | 18/28 |
| `Minimum`, the name without `const` for 0x8028116C | 21/28 |
| `no`, the variable for the 0 | 24/28 |

**2. Earlier approvals.** Blocks that run once: `GC_VRAM` (2026-12-22) and two functions of `PlayerObject` (2026-12-25). Like them, the blocks only change the order. Unlike them, this function also needs an unread
pointer, a constant read under a second name, and its own store of the method table, because the compiler sets that at another place in a real constructor. The form itself is older than the rules: it matched as `fn_801ade40.cpp` without an approval.

**3. What it does, and a port.** It makes the camera of a mini game: two limits for how near to the border of the screen the actors may be (0.7 and 0.65), no line of sight yet, an empty list of actors, and `Initialize`.
It runs once for each such camera. Nothing in the exception changes the result. A port must use the ordinary constructor, which stands in the comment in the source.

**At the review, try:** the scheduler dumps (`-dS`) of the 21/28 form with `Same(kMin)`; a second constructor in the class header (the unread pair at 0x80281160 is a trace of one); `CActorsToFollow` as a template class.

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
- 2026-12-26, the constructor again (open, the three files are not joined): 122 more forms, compiled inside the whole joined file with `-mps-float`. None exact. No source changed.

  | Form | Best | What differs |
  |---|---:|---|
  | Two plain members, literals | 19/28 | Both constants are loaded at the top |
  | Second value through `static inline const float& Same(const float& v)` with a named `static const float` | 21/28 | The load is late as in retail, but its `lis` too. The same for a member class with two arguments and for a member class with one value |
  | Member class whose own constructor has the literals | 17/28 | |
  | Second base class with both values | 23/28 | The first 14 instructions are exact; only the store of the method table comes too late |

  - Retail needs both `lis` before the `lis` of the method table, but the stores of the values after that. In this compiler only the base classes are set up before the method table.
  - The base class is not the original form: the PS2 constructor (0x00103820) sets the method table first, then 0.7, 0.65 and the 0 of `m_hasLineOfSight`.
  - The unread pair 0.7 and 0.65 (0x80281160) stands between the destructor and the constructor. So a function of the class header with these literals was compiled there and removed by the linker, perhaps a second constructor.
  - `fn_801ade40.cpp` has nested `do { } while (0)` blocks, and `lint_fakes.py` reports 5 blocking findings for it. It has no exception in `AGENTS.md`. It needs a real form or a decision.
  - Not tried: reading the scheduler dumps (`-dS`) of the 21/28 form, to see why the second `lis` gets a lower priority than the method table.
- 2026-12-26 (later): the project owner approved the exception. The three files are one, 18/18. The constructor uses the real fields now, not byte offsets, and one constant fewer by label.
- 2026-12-26: the file owns more of its data: .rodata 0x80281028-0x80281198 (was 0x80281028-0x80281180). `verify_unit.py` -> 18/18 functions, `main.dol` identical.
