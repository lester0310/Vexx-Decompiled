# PS2 → GameCube function name matcher (2026-12-17)

`tools/match_ps2_gc_functions.py` suggests real names for unnamed GameCube
functions from the unstripped PS2 Vexx ELF
(`tools/ref/vexx_ps2/XXXX_123.45_PS2`, 11,772 named
functions). No other project has decompiled this code (Quagmire engine; see
the reference survey in `docs/reference-projects.md`).

## Result

3,405 of 9,132 unnamed functions (53% of unnamed code bytes) get a PS2 name.
Order alone (the earlier `tools/map_ps2_gc_symbols.py` approach) gives only
about 300 names at that accuracy, because only 861 names match exactly and
the two builds link files in a different order.

Accuracy, from a run with no name seeds scored on functions whose real name
is known:

| Method | What it uses | Accuracy |
|---|---|---|
| string | a string referenced by exactly one function in each build | 97% |
| caller / caller-order | the unmatched callers of a matched pair | 95–97% |
| callee | callees of a matched pair, split at already-matched callees | 94% |
| vtable | function tables referenced by a matched function | 100% (small sample) |
| global | a global referenced by exactly one unmatched function on each side | 100% (small sample) |
| order / order-aligned | link order between matched neighbours, with size checks | 91–93% |

## Notes

- Game strings are few (749 GC functions reference one); most data refs are
  globals in `.bss`. PS2 reaches small globals through `$gp` (`_gp` =
  0x3D81F0), so global ref lists rarely line up between builds.
- The unmatched 5,700 functions are all in `game/`. Many are likely
  platform-specific (GC rendering, `GAMECUBE_*`) with no PS2 counterpart.
- Example: `fn_80141890` → `AudioInstance::GetModulatorValue(AAA_PARM_NAME, float *)`.
- Next levers if more coverage is needed: pair `.bss`/`.data` objects by
  layout order per unit, and use the Red Star Xbox map (`default.map`), which
  names the object file of every function.
