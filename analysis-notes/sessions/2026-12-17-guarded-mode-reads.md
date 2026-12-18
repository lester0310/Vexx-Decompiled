# Guarded mode reads, 2026-12-17

Each promotion passed the full unit verifier, the rebuilt DOL SHA-1 check and asmcheck with zero assembly instructions.

| Unit | Commit | Match |
| --- | --- | --- |
| fn_8017a524 | 34cbd30 | 152/152 |
| fn_8018f658 | 1ea54a2 | 137/137 |
| fn_8017738c | 65eba77 | 193/193 |

## Repeated tests

In fn_8017a524, two grouped predicates introduced extra branches. An inline function reads the pointer at 0x144, computes an integer null flag and conditionally reads the word at +4 into a zero-initialized result. Calling it separately in each operand of the OR chain reproduces the repeated loads and both cr7 comparisons. Modes 10, 31 and 29 share the earlier virtual call, as in fn_8017a3e4. Mode 28 shares only the return.

In fn_8018f658 the field is at +0. The first and last tests use r8. For 43 through 48 retail copies the pointer to r9. Initialize the second result before assigning the temporary, clear that pointer at the final test and reuse it for the virtual table. Reusing it for the world vector instead forced r7 and displaced the material manager load.

## Switch and shared call

In fn_8017738c the saved mode and the switch selector each call the same inline reader. Grouping cases 230 through 234 with 1 through 3 reproduces the comparison tree. The mode-37 test breaks on a failed comparison before jumping to the shared check. A single-pass loop around the assignment of the selected mode keeps the argument move after the table load.

## Reuse across several groups

`fn_801b8bb4` passed 264/264 in `c861a19` with the retail SHA-1 and zero assembly instructions. A single temporary carries the pointer at +324 in the opening flag test and the dead-player check, then the timer at +1664. Reassigning it during the second comparison against mode 19 and again before the player lookup preserved the copy into r11. For the squared distance, loading the actor's Z and X followed by the player's X and Z put the final two loads in retail order.
