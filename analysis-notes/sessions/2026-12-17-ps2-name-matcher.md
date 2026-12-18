# PS2 → GameCube function name matcher (2026-12-17)

`tools/names/match_ps2_gc_functions.py` suggests real names for unnamed GameCube
functions from the unstripped PS2 Vexx ELF
(`tools/ref/vexx_ps2/XXXX_123.45_PS2`, 11,772 named
functions). No other project has decompiled this code (Quagmire engine; see
the reference survey in `docs/reference-projects.md`).

## Result

First version: 3,405 of 9,132 unnamed functions (53% of unnamed code bytes); superseded by the update below.
Order alone (the earlier `archived/tools/map_ps2_gc_symbols.py` approach) gives only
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

## Update: fingerprints and realistic validation (same day)

Added a fingerprint pass: an IDF-weighted cosine over processor-independent
features (field accesses as width+offset, integer and float constants,
already-matched callees), with mutual-best, margin and size checks. PS2-only
names (`sce*`, DMA/VU/GS, `PS2_*`) are excluded as candidates.

Validation changed to the realistic setting: seed with 70% of the known names
and score the hidden 30% (3 seeds). Fingerprints are scored by freeing known
functions after the other passes, since those passes usually claim them first.

| Method | Held-out accuracy | Confidence |
|---|---|---|
| string, order, caller, vtable, global | 96–100% | high |
| callee | 94% | high |
| fingerprint | 93–96% | medium |
| caller-order | 85% | medium |
| order-aligned | about 65% | low |

The earlier 91% figure for `order-aligned` came from a no-seed test and was
too optimistic. It now runs once at the end and never seeds other passes.

Result: 3,725 of 9,132 unnamed functions named (55.5% of unnamed code bytes):
2,768 high, 611 medium, 346 low. The output has a `confidence` column.

Field offsets between the builds often differ (e.g. a `CGame` member at
+849 on GC and +749 on PS2), so the PS2 build's struct layouts are not
identical to GC; true twins have median fingerprint similarity 0.13 vs 0.00
for random pairs.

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
