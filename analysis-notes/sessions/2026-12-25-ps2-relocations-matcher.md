# The relocations of the PS2 prototype in the name matcher (2026-12-25)

**Question:** does `match_ps2_gc_functions.py` suggest better names when it reads calls and references from the program's own
relocations (`orig/PS2/prototype-2002-11-02/relocations.tsv`) and not from the instructions?

**Answer: no.** The matcher stays as it is. `relocations.tsv` was used and not its summary `uses.tsv`, because the passes need the order of the calls.

The scan of the instructions finds 97% of the calls already. The relocations add about 1,060, mostly jumps at the end of a function.
12 runs with the same hidden names (4,452 in all) for each form:

| Form | Right | Wrong | Right of those found | Unnamed functions with a suggestion |
|---|---:|---:|---:|---:|
| As it is | 3,840 | 204 | 94.96% | 252 |
| Calls from the relocations | 3,840 | 204 | 94.96% | 266 |
| References replaced | 3,842 | 209 | 94.84% | 266 |
| References added | 3,840 | 205 | 94.93% | 252 |
| Calls and references replaced | 3,846 | 208 | 94.87% | 282 |

The differences are too small to mean anything.

**What it gave:** 32 suggestions for functions that had none. Each was checked with `verify_names.py`, and the accepted ones were read. 17 names are in `names.tsv`: nine of
`CHealthMeter`, five of `CCompiledTextPart::Get`, `CreatePredefinedCause`, and `Render` of `CInventoryCounter` and `CDialogBackground`.

- The matcher had the last two swapped (`caller-order`, medium). Swapped back, all callees agree.
- `LockOn__12CHealthMeterFv` was not a suggestion. It follows from its place behind `Show` and from what it does.
- `0x8022F1F8` is no `SetColor`: it returns the smaller of two numbers.
- The other suggestions are start-up code of files, copies of container templates, or have too little to compare.
