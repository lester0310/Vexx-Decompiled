# Timers and player collision, December 16, 2026

All three units passed strict instruction and relocation verification, zero-assembly checks and the linked retail DOL SHA-1 check.

| Unit | Instructions | Commit |
| --- | --- | --- |
| `fn_801b8a18` | 103/103 | `7ca305d` |
| `player_spin_cutoff` | 76/76 | `a0cc990` |
| `player_suit_revert` | 106/106 | `96100ac` |

The two timer resets in `fn_801b8a18` use the helper boundaries from `fn_801ba86c` and two slots in a four-float local array. The literal zero owns the four bytes at 0x80282930.

The retail function in `player_spin_cutoff` tests a sphere sweep and applies backward movement on collision. The collision record occupies 104 bytes. Literal zero at 0x8027BFB4 preserves the division branch. Reassigning the output pointer in the zero-length arm keeps the pointer move before the comparison.

For `player_suit_revert`, access velocity Y and Z through a local pointer. Load pi before testing the rotation flag and copy all three angle words explicitly. The zero symbol uses an ordinary external declaration so it reloads across calls.
