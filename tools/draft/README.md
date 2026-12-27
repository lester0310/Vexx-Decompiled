# Draft translator

**Not needed for Vexx any more:** all functions match since 2026-12-26. Kept for reference.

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

`--write` made the sources of 19 suites (735 more functions equal in `report.json`). A unit can be written again after a change of the tool:
matched functions are never lost, because the write is refused.

- `actor_hierarchy_behavior_suite`: almost nothing matches yet; its functions need forms that the tool does not try.
- Units with code by hand (`engine_audio_render_context_suite`, `enemies_csliph_ctiktok_combat`, `enemies_cghost_cyabuguard_combat`): the drafts find
  about 40 more functions there, which must be moved by hand from `build/draft/<unit>.json`.
- Before you write a unit again, delete its table in `tools/sym_fixups.json`, build the object, then make the table from the
  `rename` list in `build/draft/<unit>.write.json`.

## Files with code by hand

`python3 tools/draft/draft.py UNIT --merge` puts new matches into a file that has code by hand (`merge.py`). It replaces only empty stubs, keeps every declaration of the
file, and stops if a matching function would be lost. Run it once per file: a second run would add a second block of types.
