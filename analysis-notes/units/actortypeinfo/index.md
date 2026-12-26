---
unit: game/actor_type_data
symbol: actor_type_data
status: matched
score: 29/29
updated: 2026-12-23
levers: [empty base class takes 4 bytes, late inline functions, named locals before new]
---

# actor_type_data

## Summary

`CActorTypeInfo`: the description of an actor type, read from an .atr file. 0x800D94D0 - 0x800DC15C, 29 functions. All are written.

## Attempts

- 2026-12-23: first source. `verify_unit.py --all` → 13 of 29 `OK`. `range_check.py` → EXACT 13, CONST 11, FAIL 5.
  CONST functions differ only in how they address constants, because `.rodata` does not yet equal retail.
  - `CGameClassAllocator` is an empty base class. It takes the first 4 bytes of each derived object, which explains the unused word at 0.
  - The functions from 0x800DBD40 on are inline functions, in the order of their definitions (`#pragma implementation` / `#pragma interface`,
    as in `actor_type_list`). The order of the strings shows where each one is defined.
  - `fn_800DA540`: locals for the mesh name and `animationFiles` before the `new` (size 212/216 without them).
- 2026-12-23: **Matched, 29/29, DOL SHA-1 OK.** What closed each function (differing lines, relocated operands masked):
  - `ParseTransitions` and `ParseAnimations`: `++index` after the inner loop, not before it (25 to 0, and 117 to 54). Before it, the compiler turns the index into a byte offset.
  - `ParseAnimations`: the empty entry in its own block before `push_back`, a reference for the list (16 to 2), and `field4 = 0` in the body of the `CModeInformation` constructor (2 to 0).
  - `ParseVariables`: `string& line = text` after the first `append`; the later calls go through it (4 to 0).
  - `ParseBounds`: half sizes as three floats, `size` and `center` as references, `low` and `high` through the constructor (0). Reading `bounds[1].x` directly: 60.
  - Destructor: `while (!list.empty())` in place of `end() > begin()` for the three lists (22 to 0).
  - `.rodata`: the unused format string is a local `static const char[]` where the print was; the message and four floats at the end are named data, as in `actor_type_list`. No stand-in code, no exception.
    `target.animation = &lbl_8026808C[0]`: with the plain name the compiler writes a second empty literal.

## Blockers

- None.

The source file was `actor_type_data.cpp` until 2026-12-26; it is `ActorTypeInfo.cpp` now.
