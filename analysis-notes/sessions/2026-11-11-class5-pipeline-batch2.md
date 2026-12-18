# Class-5 pipeline — second batch (2026-11-11)

## Promoted

| Unit | Instructions | Bytes |
| --- | ---: | ---: |
| `handleportalcrossed_13cjinxedcamerafp7cportalp6cactor` | 67/67 | 268 |
| `cplayerobject_moveactivehandclimbing` | 66/66 | 264 |

Both previously failed at the assembler on `::` symbols
(`CLevel::AddMicrophone`, `CFreeFollowCameraBehavior::ZeroPreviousMovementsArray`,
`CWallClimber::Normal`) and now build via safe identifiers plus the fixup table.

`cplayerobject_moveactivehandclimbing` also needed a fixup for its **own**
definition symbol: `MoveActiveHandClimbing__13CPlayerObject` →
`CPlayerObject::MoveActiveHandClimbing`. Definition names with `::` hit the same
assembler limitation as call sites.

## Lost: `player_carry_drop`

It matched in the worktree only because the agent edited the shared header
`src/game/actor_list.hpp`, adding inline `const_iterator::operator++` and
`operator!=`. That definition emits symbols in every translation unit that
includes the header, so the link failed with `L0019` multiply-defined (retail
already defines those operators out-of-line) — and declaring them instead left
them undefined.

The header edit was reverted and the unit returned to `NonMatching`. Its fixup
entries remain in the table for future use.

## Pipeline caveat

`tools/sym_fixups.json` is not a build dependency, so editing it does **not**
trigger a recompile. After changing an entry, delete the affected
`build/GJXP51/src/game/<unit>.o` and rebuild; otherwise the stale object links
with the old name and fails as an undefined symbol.
