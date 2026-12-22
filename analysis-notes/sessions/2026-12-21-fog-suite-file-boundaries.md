# Real file boundaries inside fog_debug_fonts_spatial_trees_suite

**Finding.** Retail `.rodata` for this unit's address range holds 11 copies of the header string
"Blocking on an async load for CRC=%x." (one copy per including source file, see the playbook). The first
copy sits before the first constant the unit uses, so it probably belongs to the previous file. The unit therefore covers about ten or more original source files.

Function numbers are the order in the retail object, from 0. The exact edges between groups are not proven:
functions that use no constants could belong to either neighbour. "Code-identical" means only pooled literals fail.

| Functions | First .. last function that uses constants | Strict | Code-identical | Open |
|---|---|---|---|---|
| 0-4 | `fn_801236B8` .. `fn_80123C10` | 4 | 0 | `fn_80123C10` |
| 11 | `fn_801240EC` | 0 | 1 | none |
| 12-50 | `fn_80124208` .. `fn_8012658C` | 33 | 5 | `fn_80125E54` |
| 58-61 | `fn_80126960` .. `fn_80126BEC` | 4 | 0 | none |
| 72-104 | `CreateByParsing__9CHotPoint...` .. `fn_80129A44` | 28 | 1 | `fn_80127D08`, `fn_801282E4`, `fn_801288DC`, `fn_80129590` |
| 108-118 | `fn_80129BD0` .. `Spawn__7CEffect...` | 9 | 0 | `fn_80129C90`, `Spawn__7CEffect...` |
| 121-122 | `Clear__7CEffectFv` .. `fn_8012AEDC` | 2 | 0 | none |
| 124-131 | `fn_8012B010` .. `fn_8012B6A8` | 8 | 0 | none |
| 140-216 | `Clear__14CSpawnParticleFf` .. `fn_8012F884` | 74 | 2 | `fn_8012F884` |
| 219-337 | `fn_801300AC` .. `x_DumpHeapInfo2` | 96 | 13 | ten, including all four assembly functions |

The last group has no header strings between its functions, so it may be several files too (bitmap, math, memory).
Open but outside the table: `__pp__Q210CActorTree18CConstDeepIteratorFv`.
`fn_801288DC` became code-identical later the same day (308 strict, 23 code-identical, 19 open).

**Why it matters.** `verify_unit.py` accepts a literal only when the unit's whole `.rodata` is byte-identical. As one unit,
that needs every constant, string and table of all these files in order. Split along these lines, each file only needs its own.

**Not done.** No split was made. It changes `config/GJXP51/splits.txt` and `configure.py`, and it redefines the unit.
The four assembly functions stay open in whichever file holds them.
