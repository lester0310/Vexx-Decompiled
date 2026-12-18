# New candidate batch — 2026-11-23

Nine confirmed units; player_ground_friction in the prior response did not exist and is excluded.

## player_carry_pickup — promoted

Strict stock 47/47; retail SHA-1 passes; zero asm instructions; report/dashboard regenerated. Copy the velocity through a vector pointer, then overwrite the backing object's Y field directly before the early guard. This forces the retail Y reload in the norm calculation.

Candidates and baselines: analysis-notes/candidates/new-nine-2026-11-23/.

## player_jump_transitions — promoted

Strict stock checks: 36/36 + 32/32 + 41/41 + 1/1 + 6/6. Named constant relocations replace literals; use the audited AddPhysics spelling, explicit state stores, and a materialized stopped flag. Retail list removal is triggered by a zero first word, correcting the previous inverse condition. Stock alias behavior requires the zero constant declaration to permit conservative accesses, while a local scalar preserves it across calls. JumpExit export mapping is recorded in sym_fixups.json. Retail SHA-1, zero asm instructions, and refreshed report/dashboard pass.

## player_glide_landing — promoted

Strict stock 105/105; retail hash and zero asm instructions pass; dashboard/report regenerated. Preserve the fallback copy's separate source-base address; group landing mode calls in explicit branches; calculate the speed threshold before sqrt. Two unused volatile scalar floats preserve the retail 48-byte frame without shifting the vector or adding instructions.

## Assembly-confirmed corrections kept without promotion

- fn_8019cdcc: loop entry offset corrected from -0x70 to retail -0x90. Production stays 240/244 bytes; register/materialization and initialization scheduling remain open.
- fn_801a389c: second timing test now uses `!(time < threshold)` and final sum arm uses ordered `time >= threshold`, as the retail branches show. The previous final sum arm was inverted. Production remains 244/248 bytes; constant-address materialization and FPR allocation remain different.

Both remain NonMatching. Their rebuilt source objects contain zero asm instructions; the fallback retail DOL hash passes. No unsuccessful probe was promoted.

## Remaining work

All nine confirmed candidates were reviewed. Six still require exact source solutions:

| Unit | Production strict result | Main residual |
| --- | --- | --- |
| fn_8019cdcc | 240/244 bytes | separate vector-base materialization and constructor scheduling |
| fn_801bc018 | 288/284 bytes | scratch-pointer lifetimes, constructor stores |
| player_air_scale | 200/252 + 264/336 bytes | stack vector/scale layout, named constant relocation and register webs; reconstructed candidate reaches 256/252 + 332/336 |
| fn_8019ac68 | 216/220 bytes | initializer scratch layout and pointer/store scheduling |
| fn_80196a84 | 124/140 bytes | materialized flag, shared result register and pointer-copy retention |
| fn_801a389c | 244/248 bytes | extra global-address materialization, f28/f29 allocation |

Native candidate results and a production-stock compiler pass over every saved candidate for these six found no further exact matches. This batch is not complete: six promotions remain unresolved. Further work should inspect RTL allocation and scheduling at the recorded residuals rather than repeat the tested syntactic variations.

## Verified totals

This batch promoted three units, adding **1,072 complete code bytes**. The refreshed shared-workspace report contains **1,432 complete units** and **183,152 complete code bytes**, including other concurrent progress. All three promoted units pass strict production checks, retail SHA-1, and zero asm checks; dashboard/report regenerated.
