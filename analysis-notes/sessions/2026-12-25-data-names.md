# Names for data from the PS2 build (2026-12-25)

Research after the mode tables ([`2026-12-25-disc-survey.md`](2026-12-25-disc-survey.md)). **796 names were applied on the same day**, see the next section. Moving data into the source is still step 5b and needs the project owner's go-ahead.
Builds on [`2026-12-25-data-survey.md`](2026-12-25-data-survey.md).

Files, only on the owner's computer in `analysis-notes/runs/data-pairing-2026-12-25/` (git-ignored): `proposals.tsv` (1,023 rows) and the scripts `pair.py`, `follow.py`, `out.py` (they need `db.py` of the data survey next to them).

## Applied: 796 names

`rename.py --data` reads `tools/names/data_names.tsv`. 453 rows are high and 343 medium. 981 of the 14,123 objects have a name now.

**Medium rows: each was checked before use, 346 of 411 held.**

| Check | Rows |
|---|---:|
| Method table: holds methods of its own class, or the constructor of the class stores it | 136 |
| Variable: the only partner in a function that reads it, or the same place in the same order | 142 |
| Property table that only its own class reads | 15 |
| The only partner of its size and way of access. The texts behind the pointers fit (`PLAYER_BROKE_FREE_CAUSE_NAME` -> "PlayerBrokeFree") | 36 |
| Same text in both builds | 7 |
| Read by hand in the source | 10 |

Two of the 346 had a name already. The first two checks were done by a script over all rows; the last one by reading.

**Not applied**

- The 130 low rows and 65 medium rows without such evidence.
- `ActorCreationTable` (0x80259884, 0x802734BC) and `__clz_tab` (four copies): static in several files. They need `scope:local` names, which `rename.py` refuses for now.
- `Debug` (0x80309C00) and `DebugGameLoad` (0x80309C16): the sources use these words for something else.
- 48 symbols had a real name before; those names stay.

**Settled**

- 0x8031E3C0 is the position of the head sphere and 0x802A7A28 its radius (`InitializeCollisionSpheres`). Only the radius has its name: the position is a low row.
- 0x802B4548 is the method table of `CPlayerProxy`. The table 0x802CF268 belongs to the actor type "AutoAdmin", which the PS2 build does not have. The source class in `enemies_respawner_tracker_proxy.cpp`
  is still called `CPlayerProxy`, and so are 0x801E5FA4 and 0x801E6008 in `symbols.txt` (names with `::`, which `rename.py` does not correct).

## Result

| Route | High | Medium | Low |
|---|---:|---:|---:|
| Content: a table holds the same texts and functions in both builds | 358 | 147 | 1 |
| Code: the same named functions read it, with size, value and order as a check | 87 | 193 | 113 |
| Only in the data survey, kept from there | 37 | 71 | 16 |

899 symbols without a name (205,303 bytes) get one from the two routes. 352 of them are method tables. 333 have no suggestion in the data survey.

Examples: `m_ModeTable__...`, `MemberProperties__...`, `PredefinedCauses`, `fPLAYER_MAX_STEP_HEIGHT`, `fPLAYER_CLIMB_DOWN_VELOCITY`, `LIGHTNING_DAMAGE_RADIUS_SQRD`.

## How

1. Every block of data gives a list: the texts it points to and the functions it points to, by name. The PS2 blocks give the same list, and the functions there have symbols. A pair counts only when it is the best one in both directions.
2. For the rest: 6,857 functions have the same name in both builds. A variable is paired when the same functions read it. Names of method tables go only to method tables. Rounds repeat, because each pair makes the next ones clearer.

## Tests

| Test | Result |
|---|---|
| Hide tables with certain names, find them again by the code route | 172 right, 0 wrong, 24 not found (of 196) |
| Data that had a real name before, not used by the method | 68 paired, 67 right |
| Agreement with the data survey (other method, partly the same evidence) | 564 of 566 |

The first test uses tables, which are easier than single variables. The one wrong pair is an overlay table of `CFlymbee` (one reader, other size); such pairs are "low".
Where the survey disagrees (0x802B20E0, 0x8031E3C0), the row is "low". For 0x8031E3C0 the survey is probably right: the code uses it as a position, `vPLAYER_COLL_SPHERE_HEAD_POS`.
A medium row for a single variable should be read before it is used.

## What `rename.py` still needs for data

- `scope:local` names that occur twice.
- A class that emits its method table later needs a pair from GCC's spelling (`_vt.6CActor`) to `__vt__6CActor`.
