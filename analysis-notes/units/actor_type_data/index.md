---
unit: game/actor_type_data
symbol: actor_type_data
status: in progress
score: 13/29 exact, 11 more equal except for constant addressing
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

## Blockers

- `fn_800D9878` (destructor) 256/260: r20 and r21 are exchanged between the addresses of `morphs` (156) and `animationFiles` (76). No variant tried.
- `ParseVariables` 185/189: retail has `addi r3,r1,8` for the first `append` in the loop and `mr r3,r30` for the later ones.
  Inline `+=` for all: 184. `append(1, '*')` for the first: 185. `+=` that returns `*this`: 184 and 185. A local for the name: 185.
- `ParseBounds` 620/596 bytes: the eight corner sums must be locals, computed before the first `max` (708 bytes as arguments). Retail keeps
  the half size in registers (frame 144, ours 160). Next: scalar half sizes, and `low` through a `Set` member (retail stores y and z through r24).
- `ParseTransitions` 1456/1460 and `ParseAnimations` 1616/1620: retail keeps the index (`slwi` by 2), ours reduces it to a byte offset.
  Read the `-dL` dump: the test compares the benefit with the number of instructions in the loop. Moving `++index` after the inner loop is not tried.
  In `ParseAnimations` retail also has the temporary `CAnimationStreamFileNames` first in the frame (r1+8), ours at r1+32: try a named local.
- `.rodata` is not equal to retail. Missing: the string "  Collision part: type=%i pos=[...] size=[...]\n" (0x802680FC, inside
  `ParseCollisionParts`, no code uses it; perhaps a removed debug print, which could need an exception), and after the 0.0f of `ParseEventList`
  the unread "Blocking on an async load for CRC=%x.\n" with the floats 0, 1, 0, 0. The 0.0f and 1.0f of `CModeAnimation` need a check too.
