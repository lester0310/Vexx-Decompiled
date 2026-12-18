# Player turning and movement, December 16, 2026

Each unit passed strict relocation verification, the retail DOL SHA-1 check and the zero-assembly check.

| Unit | Instructions | Commit | Source detail |
| --- | --- | --- | --- |
| `fn_8017e50c` | 117/117 | `2be5896` | Wrap BuildAngles, reuse the temporary for position and velocity, and reload the held actor after calls. |
| `fn_8016f5fc` | 155/155 | `f219de2` | Reuse applyTurn from fn_8016f340 and materialize the acceleration delta. |
| `fn_8017a108` | 121/121 | `641db30` | Compute negative speed between X and Y initialization. |
| `player_glide_turning` | 114/114 | `e4ac879` | Read the pending angle and zero in order through volatile-qualified lvalues. |
| `player_cliff_reach` | 106/106 | `30a0db0` | Use separate angle and magnitude locals after the speed call. |
| `player_swim_dive` | 87/87 | `789e644` | Use one missing-pointer flag for both state comparisons and a fresh validity flag at the end. |
| `player_death_sequence` | 89/89 | `e9cf1f3` | Follow player_shadow_energy for the scale pointer and first index, with the opposite clamp comparisons. |

The historical player filenames are retained for compatibility with the existing splits. The verified instructions determine the behavior.
