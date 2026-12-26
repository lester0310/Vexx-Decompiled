---
unit: game/swoosh
symbol: swoosh
status: matched
score: 29/29
updated: 2026-12-23
levers: []
---

# swoosh

## Summary

`CSwoosh` and `CSwooshSystem`: the trails behind moving objects. 0x800A6174-0x800A9EDC, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `2/29`. The project report counts 27/29, because it ignores constants that the unit does not own yet.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-swoosh.md).
- 2026-12-23: **retail order without `-finline-functions`.** The nine functions after the static initializer are defined `inline`, after `#pragma implementation` and
  `#pragma interface`, as in `particle.cpp`. `range_check.py` 11 EXACT, 16 CONST, 2 FAIL, nothing out of order. The request for the flag is withdrawn.
  The pragma stands after the last type of the file; before the types it also writes out their inline members.
- 2026-12-23: `fn_800A8834`, 8 forms (member read again in the loop, place of the local, reference to the second list): best 105/136 with the local set after `end()`. Not solved.
- 2026-12-23: `fn_800A9158`, 11 forms (shared or local play type, local definition pointer, place of `current`): none better than 155/181. Retail loads the play type of the first
  `switch` into the register of the definition pointer (r6), ours into r0. Next: `-dg` dump, why r0 is not free there.
- 2026-12-23: **constants equal, no exception needed.** `.rodata` 0x80266090-0x802661D0 is split and equal (320 bytes). The string of the resource wait and the unread pair 0.0, 1.0
  (0x802661B8) are named constants at the end of the file: named data is written before the constants of the late inline functions, which is retail's order. `verify_unit.py` 27/29,
  DOL SHA-1 OK. The symbol sizes at 0x8026618C and 0x802661C8 are corrected.
- 2026-12-23: `fn_800A9158`, 19 more forms with the lever of `fn_80095FD0` (type first, pointer assigned again at five places): no gain. 169/181 now that the constants are equal. In
  retail the play type is in r6, the register of the definition pointer, although r0 is free: both act as one value. Next: find what makes one pseudo of them.
- 2026-12-23: `fn_800A8834`, 7 wrapper and helper forms (playbook: wrapper over an inline helper): all worse than 105/136, and the size changes. Retail makes a second value of the two things
  that the loop uses (`mr r27,r4` for the address of `otherPoints`, `mr r28,r10` for `useHotpoint`). Not tested: `useHotpoint` as a `const` member, which needs a constructor that sets it.
- 2026-12-23: **`fn_800A9158` 181/181 EXACT, first form.** The debug print has `%s` in its format but our call passed no name. With `self->definition->name` (offset 0 of the definition) the pointer
  itself is the fourth argument. That gives it a preference for r6, the copy `mr r6,...` disappears, and the play type takes over the preference where the pointer dies (`expand_preferences` in `global.c`).
  The missing argument was an error in our source, so no form of the `switch` could have solved it.
- 2026-12-23: `fn_800A8834` 105 to **107/136**: `totalLength` is changed before `textureDistance`, and the definition is read in the order rate, start size, end size, fade time. Both orders are those of
  the PS2 function (`AdvanceSegments__7CSwooshFf`). The loop body now equals retail except for register numbers.
- 2026-12-23: **cause of the second values in `fn_800A8834`.** At the time of `gcse.c` retail had a block boundary after `++next`, and nothing of it is left in the code.
  - PRE computes `&self->otherPoints` again at the end of the block that has it, and `cse2` turns that into a copy. In our source that is the block in front of the loop, so the copy stands behind
    `NOTE_INSN_LOOP_BEG`, which is a barrier for `sched1` (`mr r28,r30` after the call). With the boundary it stands before the calls (`addi r4` / `mr r27,r4`).
  - `useHotpoint` is read once on each side of the boundary. PRE makes the second read a copy (`lwz r10` / `mr r28,r10`), and `combine` cannot join them across blocks.
  - Copies written in the source (local, reference, pointer, accessor, 60 forms) do not survive: `cprop` in `gcse.c` replaces them.
- 2026-12-23: **136/136 EXACT, NOT APPLIED: needs the owner's approval** (code that has no effect). After `++next;`:
  `if (self->useHotpoint) { PointList::iterator otherNext = other; ++otherNext; }`, then `int useHotpoint = self->useHotpoint;`. `range_check.py` on that copy: 29 of 29 functions EXACT. No DOL build.
  - Without the block 107/136. Results of the other forms (a size means that the function is not 544 bytes):
    | Form | Result |
    |---|---|
    | No condition, only the dead iterator; dead copy without `++`; dead read of a member or of `*other`; empty inline call | 107/136 |
    | Local set through `? :` with the same value; flag read twice; through a reference; before `++next` | 107/136 |
    | `? 1 : 0`, `!= 0` as `bool`, `&& 1`, `if` that sets a local, inline helper with two returns | 552-556 bytes |
    | `x ? x : self->useHotpoint` | 540 bytes, 4 lines differ |
    | `other` set only when the flag is set (two places) | 532, 536 bytes |
    | `otherNext` used by the loop | 556 bytes |
    | `otherNext` also advanced in the loop, never read | 536 bytes |
    | Second early return `next == end` | 572 bytes |
    | Flag read in the loop, at one or both places | 81/136, 33/136, 548 bytes |
    | Loop with `goto`; `if` and `do`; `for (;;)` with `break` | 540 bytes; 548 bytes; 107/136 |
    | Dead iterator from `next` instead of `other`; dead call of an inline `After(other)` | 136/136, same kind of block |
  - What is known: there was a test of the flag after `++next` with a body that compiled to nothing. What is a guess: the body. The likeliest one is the `next` of the second list, which the loop never needs.
  - The PS2 function has no trace of it.

- 2026-12-23: **test build with the requested block and the unit linked: `verify_unit.py` 29/29, DOL SHA-1 OK.** The first link failed (ngcld code 99) for two reasons that have nothing to do with the
  block: `.bss` 0x803093D4-0x803097F4 was not split, and `fn_800A9EB0` (the static initializer's entry) was local. Both are fixed (`splits.txt`, `"ctor"` in `sym_fixups.json`). The block was
  taken out again: it waits for the project owner's decision.
- 2026-12-23: **Matched, 29/29, DOL SHA-1 OK.** The project owner approved the inferred block without effect in `fn_800A8834` for this unit only (recorded in `AGENTS.md`).

## Blockers

- None.

The source file was `swoosh.cpp` until 2026-12-26; it is `SwooshSystem.cpp` now.
