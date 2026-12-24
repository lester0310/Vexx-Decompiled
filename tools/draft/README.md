# Draft translator

Writes C++98 drafts for the open functions of a unit, compiles them with the unit's own command, and keeps the ones whose
instructions equal the retail object. It changes no source file unless you pass `--write`.

```bash
python3 tools/draft/draft.py enemies_subterranean_stalkers
python3 tools/draft/draft.py enemies_subterranean_stalkers --show fn_801DC514
python3 tools/draft/draft.py UNIT --write   # writes src/game/UNIT.cpp, refuses files with code by hand
python3 tools/draft/draft.py --all
```

Run it from the root of the repository, after a full build. It needs `build/GJXP51/obj`, `build/GJXP51/main.elf`, `report.json` and
the compilers. The first run takes about 30 seconds more, because it finds the argument registers of all functions
(`build/draft/world.pkl`; delete it after a change of splits).

| File | Work |
|---|---|
| `retail.py` | reads retail objects, control flow, live registers and argument registers |
| `translate.py` | runs a function symbolically into a statement tree; makes the small variations for the search |
| `emit.py` | prints the tree as C++ with its structs and declarations |
| `draft.py` | compiles several forms, compares, searches near matches, writes `build/draft/<unit>.json` |
| `write.py` | `--write`: one source file with one set of declarations |
| `run_all.py` | all incomplete units |
| `score.py` | instructions of an object with relocations as types only |

## What a match means here

"Match" is equality of instructions. Names of relocated symbols are not compared, and the unit gates are not run. Before a result goes into
`src/`, put it in the unit, then use the normal gates in `AGENTS.md` (`lint_fakes.py`, `verify_unit.py`, `main.dol` SHA-1, `asmcheck.py`, report).

- `ps_float` in the JSON tells whether the drafts were compiled with `-mps-float`. If it differs from the unit's setting in `configure.py`,
  check the evidence for that flag (playbook, "Frame is 8 bytes larger per saved FPR") before you add it.
- Each form has its own declarations. Functions of different variants cannot simply be joined.
- Names such as `field324`, `Slot76` and `Argument1_...` are places, not recovered names. Give them real names where the evidence allows it.
- `sym_...` stands for a retail symbol that is not a C++ identifier. It needs an entry in `tools/sym_fixups.json`.

## Not translated yet

Indexed updates, jump tables, some nested loops and loop exits, and functions of 500 or more instructions.

## State on 2026-12-24

The runs over all incomplete units found about 650 new functions (instructions only). `--write` put 542 of them in `src/` on the same day. Known problems:

- `actor_hierarchy_behavior_suite` and `scene_particles_link_events_suite` give no result within the 90-second limit.
- `scene_level_management_suite` runs, but finds 0 functions. An earlier version of the tool found 41, so this is a regression.
