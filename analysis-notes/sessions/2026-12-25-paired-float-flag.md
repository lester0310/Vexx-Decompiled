# The paired-float flag (`-mps-float`) and the fake padding (2026-12-25)

**Result:** 123 units moved to `-mps-float` and lost their fake stack padding. Every one is still exact. Only `game/crt_format` differs with the flag, and it is C library code.

## The question

One original file seemed to need two settings: `PlayerObject` had 129 units that match only with the flag and 36 that match only without it. That blocked 18 joins.

## What the flag does

It makes the compiler reserve 8 more stack bytes for each saved float register (`f14`-`f31`) that keeps a value across a call. Nothing is written there, and the code stays the same.
A function that keeps no float across a call gives the same code with and without it. So 1,612 of the 1,736 units without the flag do not react.

## The answer

The 124 others held fake locals that somebody added to reach the size of the retail stack: `char stack_pad[6]`, `float pad[2]`, unused vectors, a `spacer` with a dead sum, or a buffer that was too large.
They stood for the bytes that the flag reserves. Twins showed it: `Formula_1TsinB100TtAeirT0C` had the flag, and `Formula_1TcosB100TtAeirT0C` had `stack_pad[6]`. The code of both is the same.

| How the unit became exact with the flag | Units |
|---|---:|
| Unused local or struct member removed (first script) | 80 |
| Smaller array, one local removed, or a struct split into plain locals (scripts) | 33 |
| Dead `spacer` sums removed | 5 |
| By hand: `player_invuln_timer` (the 24-byte "position" is a `vector3`), `fn_801ad12c`, `fn_801b13b0`, `fn_8018a40c` (four unused vectors), `collision_octree_query` | 5 |

## What follows

- The exception of `enemies_cyabuguard` (a collision record that was too large) is withdrawn: a plain `CCollision` is exact with the flag.
- The other approved exceptions for unused stack bytes stay. `player_respawn_point`, `enemies_creature_contact`, `enemies_creature_update` and `game_controllers_front` were tested again with the flag and without the unused local: all four still differ.
- `fn_8016f340` still has one unused `radian3`, marked INFERRED. It had 48 unused bytes before.
- The flag no longer blocks any join of source files. All units of a joined file can use it.
- **Rule:** before adding a local that only fills the stack, try the flag. If a unit "refuses" the flag, look for padding in it first.

## A test that does not work

"The reserved bytes lie just below the saved registers, so a function that uses them was built without the flag" is wrong: 184 functions that are exact with the flag use those bytes.

## Retest of the unfinished functions (2026-12-25)

Measured for the 14 unfinished game functions: size of the stack frame and saved registers, compared with retail. No source changed.

- All seven units already use the flag. Without it, five functions get worse, five do not change, and `portal` and `enemies_world_combat_tail` do not compile.
- In 11 of 14 the frame and the saved registers equal retail. **No missing or fake padding is left there**; what differs is register choice and order.
- `CLevel::Render`: retail's frame is 880 bytes larger, and everything else is nearly equal. This is not an effect of the flag, because the function saves no float register. It is the known open question of the two `View` objects.
- `PostRender` and `PostRenderAfterOverlays` (`shimmer_effect_draw`): ours saves 10 float registers and `r15`, retail 9 and `r16`. The frame is 792, retail 760. One float value and one other value too many live across a call.
  The cause was known already (the 1.0 that is shared over the branch at the material manager), see `units/shimmer_effect_draw/index.md`.
