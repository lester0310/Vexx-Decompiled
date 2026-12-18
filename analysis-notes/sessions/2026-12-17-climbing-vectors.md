# Climbing vectors, 2026-12-17

All three units passed full relocation-aware verification, zero-assembly checks and the retail DOL SHA-1. Each promotion also regenerated the report and dashboard.

| Unit | Commit | Instructions |
| --- | --- | --- |
| fn_8016d960 | bd119de | 258/258 |
| fn_801752f4 | b324d76 | 139/139 |
| fn_801744cc | a03d91b | 117/117 |

## Direction and mode checks

The inline copy and normalization pattern from player_cliff_swing also works at +1472. Reusing the guarded mode temporary for the flags at +2668 moves the zero initialization after the comparison. Reusing the guarded elapsed-time temporary for the subsequent threshold keeps the fallback move in its own branch.

## Climber normals and positions

For fn_801752f4, save the second normal's destination before the switch, reread the active hand after fetching the first normal and keep the two scaled components in local floats before computing the cross product. The reference vector lives in writable BSS. Declaring it mutable and reading the threshold through a volatile-qualified pointer places the load after the vector operands.

For fn_801744cc, return the result by value. Compute all three components of the translated midpoint before reusing the first position's storage. This recovered the matrix scheduling and the saved destination register.

The project symbol table maps the two safe C identifiers to CWallClimber::Normal and CWallClimber::Position. The position mapping applies to both units.
