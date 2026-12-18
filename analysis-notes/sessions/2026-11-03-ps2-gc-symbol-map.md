# PS2 / GameCube symbol cross-reference — 2026-11-03

`archived/tools/map_ps2_gc_symbols.py` produced
`analysis-notes/runs/root-data/ps2-gc-symbol-candidates.tsv` from the local PS2 inventory and
GameCube `symbols.txt`. It does not edit either input or assign an inferred
name to a GameCube symbol. Output is created exclusively, so an existing
report is not overwritten.

The input contains 11,772 PS2 function entries with recognized bindings and
10,711 GameCube `.text` function entries. There are 865 unique exact-name
anchors. In GameCube address order, 739 of 864 adjacent anchor pairs have
increasing PS2 addresses. This is only an adjacent-anchor statistic; it does
not verify a claimed global 89.3% ordering or establish semantic equivalence.

Among unidentified GameCube functions, 6,660 have increasing neighboring
anchors and an associated PS2 interval. Of those, 74 intervals contain one
PS2 symbol entry, 360 contain 2–10, 6,136 contain more than 10, and 90 contain
none. Another 2,356 rows fall between anchors in reverse PS2 order. Even a
single-entry interval is a research lead, not a verified name or signature.

For the local permuter, an isolated C-linkage harness using the retail
`x_string_data` object compiled with ProDG and produced a zero baseline score;
a bounded single-worker run stopped on zero. The convenience wrapper also
scored zero for `VRAM_GetRenderTargetSuggestedHeight` against its retail
object and refused a second run over the existing session. These are toolchain
smoke checks, not new function matches. Complex C++ suites still require a
reviewed function-specific harness and linked-byte verification. See
`docs/decomp_permuter_guide.md` for the policy and workflow.
