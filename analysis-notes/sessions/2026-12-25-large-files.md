# What joining the very large source files would take (2026-12-25)

A measurement for the decision about step 6 of the [source file plan](2026-12-25-source-file-names.md). No source changed and nothing was joined.

## Result

`python3 tools/search/try_join.py NAME.cpp` glues the units of one original file together in scratch copies and accepts a unit only when all still compile. Then it compares every function with retail.

| File | Units | Together without a change | Functions exact there | Left out because of |
|---|---|---|---|---|
| Formulas (name not known) | 292 | **264** | 266 of 266 | 24 variables declared with two types, 4 types |
| `PlayerObject` | 555 | **328** | 339 of 340 | see below |
| `Sumo` | 179 | **126** | 125 of 126 | 31 declarations, 16 types or helpers, 6 other |
| `Mummy` | 83 | **65** | 65 of 65 | 10 types or helpers, 8 declarations |
| `Yabu` | 112 | 43 | 43 of 43 | 32 types or helpers, 28 declarations, 9 silent stops |
| `GameEvents` | 58 | 20 | 20 of 20 | 32 declarations, 6 types or helpers |
| `PlayerAttack` | 27 | 14 | 14 of 14 | 6 types or helpers, 3 declarations, 4 silent stops |
| `Actor` | 41 | 9 | 68 of 68 | 18 types or helpers, 9 without an object, 5 other |

- **One compiler setting is enough.** Every unit of these files is exact with `-mps-float` alone, also the 389 units of `PlayerObject` that do not use it today (four functions of `Actor` differ). The old reason not to join them is gone.
- **Joining does not change the code.** In no file did a function change because of its neighbours. The two functions that differ are `HandlePlayedSound__13CPlayerObject...`, where retail stores the address and the
  tool compares it literally (it differs in the unit alone too), and `__dt__Q26Bosses6CSumo2Fv` (`fn_801b5570`), which is exact alone and was not looked at.
- The tool masks relocated fields, so it does **not** compare constants, strings or tables. Their order is the open risk of each join.

## `PlayerObject`

- 555 units, 204,252 bytes, 568 functions, no gap from 0x80167840 to 0x8019961C. It is one file: 503 functions have PS2 names, all from one range of the PS2 build, and the 284 small functions at the end stand in PS2 order without
  an exception. The large ones before them stand in four ordered runs.
- 227 units clash (16,970 of the 25,726 lines): 25 have their own version of a class that `player.hpp` has (`vector3` 20, `CActor` 10, `CPlayerObject` 5), and 202 clash with another unit:
  59 types (`Vec3` 21, `matrix4` 10), 54 function declarations, 48 variables (`_g_JinxedGame` 15, the `fPLAYER_...` tuning values), 35 small helpers with the same name (`Zero`, `Abs`, `IsNull`, `PositionOf`), 6 other.
  Most of it is the same few names again and again: one shared declaration settles many units at once.
- 81 of the 227 do not use `player.hpp` at all. They need the rewrite first, and a port wants that anyway.
- Constants: 77 units own 1,772 bytes of the range 0x80279E38-0x8027CDB0 (12,152 bytes). The rest is the mode table, the property list, strings and constants without an owner. This is the largest unknown part.
- **Borders checked with the header strings** ([method](2026-12-25-file-borders-from-header-strings.md)): all 78 units that own constants here (`fn_80167640` to `fn_801955c8`) lie behind one block, 0x80277078, and the next block is
  0x8027CFC8. So it is one file, and its constants can be the whole range 0x80277078-0x8027CFC8 (24,400 bytes), not only the 12,152 bytes above. `fn_80167640` (constant 0x80279E2C) stands before the first function of the row and
  lies behind the same block: it probably belongs to the file too, unless a file without the strings stands between.
- `fn_8018f87c` is exact but cannot be promoted alone. The join solves it.
- The 9 silent stops at the first try came from units with their own `CPlayerObject` or `CActor`: the compiler ends without a message **and reports success with an empty object**. Compare the functions, never the exit code.

## Suggested order

1. Formulas: **done** on the same day, 294 functions in `particle_formula_table.cpp`, written again from the formula texts in the game ([notes](../units/particle_formula_table/index.md)).
2. `Mummy`: **done** on the same day, 84 functions in `Mummy.cpp`, written again on the shared creature classes ([notes](../units/mummy/index.md)).
   `Sumo`: **done** on the same day, 181 functions in `Sumo.cpp`, in the same way ([notes](../units/sumo/index.md)).
3. `PlayerObject`: **done** on the same day, 569 functions in `PlayerObject.cpp`, in steps: shared declarations first, then the units without `player.hpp`, then the join with its constants ([notes](../units/playerobject/index.md)).
4. `Yabu`: **done** on the same day, 365 functions in `Yabu.cpp`, written again on the shared creature classes ([notes](../units/yabu/index.md)).
5. `GameEvents`: **done** on the same day, 61 functions in `GameEvents.cpp`, written again on shared classes ([notes](../units/gameevents/index.md)).
6. `Actor`: joined from 0x800CAB80 to 0x800D6FF0 on 2026-12-26 (`Actor.cpp`, 38 units). The two units before that wait for the four movement functions. The same day they were joined too: 370 functions, `NonMatching` until `MoveWithStepping` is exact (`units/actor/index.md`).
