---
unit: game/wall_climber_move
symbol: fn_801E8C94
status: matched (joined into wall_climber)
score: 3/3
status: near-match
score: 2/3
updated: 2026-12-24
levers: []
---

# wall_climber_move

## Summary

Moves of an enemy that climbs walls. Earlier attempts are in [enemies_wallclimber_dialog_countdown](../enemies_wallclimber_dialog_countdown/index.md).

## Attempts

- 2026-12-24: `fn_801E87E0` 6 to 3 differences: `CanHold(hit)` tests material and face in two `if` statements.

- 2026-12-24 (match/leftovers): **`fn_801E894C` 210/210** (1 of 3 exact). `length > 0.0f` has its own arm that scales, and the `else` arm (cross product) tests and scales again: the compiler merges both scalings.
  With `if (!(length > 0.0f)) {...} if (length > 0.0f)` cse sees through and drops a copy of the address and a `result = 0`. `result` is declared after the position is set.
- 2026-12-24: `fn_801E87E0` still 3 of 91, about 150 more forms. New: retail's `r3` means that the comparison lives in a variable that the allocator treats as global (used in more than one block) with a copy to
  `result`. `int ok; if (normal) ok = <test>; else ok = 1; result = ok;` gives `mfcr r3; clrlwi r3; ...; mr r11,r3` but the other arm then also goes through `r3` (4 differ: `li r3,1` in place of `li r11,1`). Missing: a
  form in which only the second arm writes `result` directly.
- 2026-12-24: `fn_801E8C94` still 11 of 393, about 60 more forms. Exact cause: address of `hit` (pseudo 286) 6 uses / 131 instructions, address of `normal` in the last part (507) 3 uses / 33. Retail needs 507 first: one
  instruction less between `fn_801E87E0(self, probe.collision, &normal, &step)` and the last `fn_801E894C`, or two more in the life of `hit` (from the constructor of `probe` on).
- 2026-12-24: `fn_801E8C94` still 11 of 393 (`fn_801E87E0` is exact since a3516c37). 42 more forms of the last part (inline functions for the place and the test, `hit` before `place`, place in two steps, three forms of the fraction test): 11 to 63.
  Next: the middle part between `fn_801E87E0(self, probe.collision, ...)` and the last `fn_801E894C`, one instruction less.

## Blockers

- `fn_801E87E0` (3 of 91): retail makes the last comparison in `r3` and copies it to `r11`; ours has it in `r11` at once. An inline function for the comparison with reference parameters gives the copy, but reads the
  vectors again (30 differ). Tried: 45 forms (inline test with `bool` and `int`, limit first, named result). Best idea: the comparison is the return value of an inline method that also makes both products.
- `fn_801E8C94` (11 of 393): `r26` (`hit`/`place` at 280) and `r27` (`normal` at 24) are exchanged, and one store is later. Tried here: 12 forms of `step` and `place`, all worse. Best idea: one more use of the normal, or one instruction
  less in the life of the other address (allocator priority).

**Closed on 2026-12-24:** exact, and joined into [`wall_climber`](../wall_climber/index.md). See there for the solution.
