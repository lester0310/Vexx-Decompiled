# Five largest units near 70% — 2026-11-23

Selected: player_attack_end (444 B), player_water_current (412 B), fn_80166104 (332 B), fn_801b30c4 (320 B), fn_80170598 (312 B).

## Verified promotions

- player_attack_end: strict 28/28 + 50/50 + 30/30 + 3/3. Copy the actor position into a vector temporary, update through a pointer, use nested return guards, and read the mode twice under a shared materialized null flag, as retail does.
- fn_80166104: strict 83/83. Use a top-tested do/while, explicit component temporaries, an upper-bound pointer, and limit the low-vector pointer lifetime by passing the third component from its backing array directly.

Both passed stock rebuild, retail DOL SHA-1, zero asm instructions, and report/dashboard generation. Baselines and isolated probes: analysis-notes/candidates/big-five-2026-11-23/.

## player_water_current — promoted

Strict stock-compiler verification: 103/103; retail DOL SHA-1 passes; zero asm instructions; report/dashboard regenerated. The native probe compiler initially matched but stock compilation reordered typed struct fields. Byte-offset int/float lvalues reproduce retail alias dependencies. Explicit constant addresses preserve GPRs; a local zero and reset store ordering avoid unwanted tail merging. A negated >= guard also preserves the retail unordered-float behavior.

The EndAttack symbol integration uses the audited per-object mapping `fn_80197478` -> `CPlayerObject::EndAttack`; the completed full link verifies this mapping.

## fn_801b30c4 — promoted

Strict stock verification 80/80, retail SHA-1 passes, zero asm instructions, dashboard/report regenerated. Keep the second state switch and original-state switch inside the <=2 branch. In the >2 branch, load the three source components, write the destination components, then assign the state; the stock scheduler reproduces retail's final block. Remove the unnecessary always_inline extension.

## fn_80170598 — unresolved after 133 isolated probes

Production remains NonMatching and unchanged, strictly 304/312 bytes. Candidates restore the retail 312-byte size and persistent `self+0x3880` in r30, but source pointer, delta pointer, and vector operand registers still differ. Best same-sized candidate in this run reaches 56/78; no candidate passes strict verification. Tested pointer lifetimes, scalar load grouping, component orders, output-reference helpers, aggregate returns, and C++98 constructors. Rejected candidates stay isolated. This is not evidence of compiler impossibility.

## Final state

Four of five selected units promoted: **1,424 complete units**, **181,180 complete code bytes**, an increase of **1,508 bytes**. Retail DOL SHA-1 and every promoted unit's strict instruction/relocation and assembly checks pass. Dashboard/report regenerated. The fifth unit remains explicitly unresolved. The native probe toolchain and production stock compiler can differ in alias-sensitive scheduling; always require production verification before promotion.
