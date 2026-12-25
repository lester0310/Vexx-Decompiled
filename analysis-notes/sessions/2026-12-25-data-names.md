# Names for data from the PS2 build (2026-12-25, proposals only)

Research after the mode tables ([`2026-12-25-disc-survey.md`](2026-12-25-disc-survey.md)). **No data name was applied.** That belongs to step 5b, which needs the project owner's go-ahead.
Builds on [`2026-12-25-data-survey.md`](2026-12-25-data-survey.md).

Files, only on the owner's computer in `analysis-notes/runs/data-pairing-2026-12-25/` (git-ignored): `proposals.tsv` (1,023 rows) and the scripts `pair.py`, `follow.py`, `out.py` (they need `db.py` of the data survey next to them).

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

## What `rename.py` needs for data

- Accept rows for objects, not only functions, and check the address against the section.
- 78 names are no C identifiers (templates, `@unnamed@`, `$` numbers of static variables). They need a pair in `tools/sym_fixups.json` like the function templates have, in both directions, because most sources only read the symbol (`extern`).
- `"rodata"` entries of `sym_fixups.json`, `config.yml` and comments mention `lbl_` names too.
- Method tables: GCC spells them `_vt.6CActor`. The name in `symbols.txt` can be the PS2 one now; a class that emits its table later needs a pair.
- Two PS2 names are used twice (`ActorCreationTable`, `__clz_tab`): they are static in two files. `symbols.txt` needs `scope:local` there.
