# Four XZ normalization matches, December 16, 2026

All four passed relocation checks, zero-assembly checks and the retail DOL SHA-1 check. The report and dashboard were regenerated.

| Unit | Instructions | Commit |
| --- | --- | --- |
| `fn_801bae68` | 159/159 | `7a5f62d` |
| `fn_801af40c` | 124/124 | `e4d5c41` |
| `fn_801b7978` | 166/166 | `532db61` |
| `fn_801b9e0c` | 265/265 | `db31ee4` |

## Vector copies and loads

All four reuse the zero and epsilon pointers from `fn_801b67fc`. Accessing X directly and Y/Z through a pointer retained the expected stack accesses. For `fn_801af40c`, compute the three component differences before writing them back. For `fn_801bae68`, copy velocity as three words and use the same animation symbol mapping as `fn_80172190` in `tools/sym_fixups.json`.

In `fn_801b7978`, caching the height as a word preserves it across the region test. Keeping the random bounds as ordinary external floats lets the compiler reload them after calls. The function never writes those bounds.

## The final two loads in fn_801b9e0c

At offsets 0x230 and 0x234, the timer must load before zero. Reading both through volatile-qualified lvalues preserved this order and took the candidate from 263/265 to 265/265. The qualifiers express load ordering here and do not imply hardware registers.

The branch at 0x84 enters the early action if the timer exceeds its threshold. Otherwise a nonzero `fn_80198354` result enters the same action. The branch at 0x114 skips the zero return. Commit `d13bfe3` aligns `fn_801BA230` with this return path. Both caller and callee verified again at 265/265 and 53/53.
