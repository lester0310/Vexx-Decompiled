# Matching Wave 15 summary — final leaf wave — 2026-11-11

Base commit `2dc8433`. Third and last wave at the `<= 300 B` band.

## Result

| Metric | Wave 15 start | Wave 15 end |
| --- | ---: | ---: |
| Complete units | 1,213 | **1,215** |
| Matched functions | 1,780 | **1,782** |
| Matched code bytes | 147,288 | **147,812** |
| Matched code | 6.04% | **6.06%** |
| Byte-complete code | 111,736 | **112,260** |

Two units recovered (7%) — the lowest yield of any wave.

| Batch | Matched | Units |
| --- | ---: | --- |
| W15-A | 0 | — |
| W15-B | 0 | — |
| W15-C | 1 | `fn_80199878` |
| W15-D | 0 | — |
| W15-E | 1 | `fn_801bca50` |

## The pattern is now unambiguous

Across 30 units this wave:

- **11 units reconstructed to within 1–4 instructions** and were stopped by
  closed classes: `fn_80199780` (61/62), `fn_801a389c` (61/62),
  `fn_801a3994` (61/62), `player_attack_recovery` (60/62), `fn_801a37a0`
  (61/63), `fn_801b21e0` (61/63), `fn_801607fc` (64/65), `fn_8019e1fc`
  (62/64), `fn_801abf44` (62/64), `fn_8017283c` (56/66), `fn_801b2fcc` (57/62).
- **7 units were unbuildable** on class 5 — ProDG emits no object for `::` or
  `<` labels (`fn_801b7874`, `fn_801ad12c`, `player_carry_drop`,
  `cplayerobject_moveactivehandclimbing`, `handleportalcrossed_...`,
  `player_invuln_timer`, `fn_801ad038`).

Class 5 has overtaken every other single cause and doubles each wave, because
larger functions call template instantiations and `::`-qualified methods.

## Project state

| Metric | Value |
| --- | --- |
| Complete units | 1,215 / 1,936 |
| Matched functions | 1,782 / 10,715 |
| Matched code | 147,812 B (6.06%) |
| NonMatching units | 721 |
| — still stubs (`< 20%` fuzzy) | 657 |
| — 50–80% fuzzy | 15 |
| — 80–99% fuzzy | 28 |
| — near-perfect | 1 |

The 44 units between 50% and 99% fuzzy are the accumulated near-miss stock: they
are reconstructed but unpromotable.

## Yield history

| Wave | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Yield | 30% | 17% | 27% | 17% | 20% | 17% | 7% |

Mean of the last seven waves: **19%**. The trend is down and the reason is
structural, not procedural.

## Why continuing this way is no longer the best option

1. **The addressable pool is nearly gone.** 54 units remained at `<= 300 B`
   before this wave; 24 remain. The 657 remaining stubs are either larger
   functions, multi-function units, or class-5/class-2 on sight.
2. **Reconstruction is not the bottleneck.** Agents produced correct bodies
   within 1–4 instructions in 11 of 30 cases and could not promote them.
3. **The blockers are toolchain-level, not source-level.** Frame reservation,
   register allocation, bool materialisation, constant-pool emission, and the
   `::`/`<` label limitation are all properties of the compiler build. No amount
   of source-shape search has moved them in five waves.

## Options for the next approach

Ranked by expected yield per unit of effort:

**A. Obtain or build a matching compiler.** The retail DOL was built with a
different SN ProDG build (v1.79 suspected) than the installed v1.76. Every
closed class except class 5 is a codegen difference that a matching build would
resolve. Payoff: the ~44 near-miss units and much of the 657 stub backlog become
promotable. Cost: acquisition is uncertain; this is the only option that
addresses the root cause.

**B. Patch or wrap the assembler for class-5 labels.** Independent of A. The
`::` and `<` label failures are deterministic and reproduce on tiny inputs; if
ProDG's assembler can be patched, or a preprocessing step can rename such labels
in the source objects, 7+ units unblock immediately and more follow each wave.
Cost: medium, well-scoped, testable in isolation.

**C. Accept documented partial credit.** Record the ~44 near-miss units as
reconstructed with residual codegen deltas. Zero new bytes matched, but stops
the leak and makes the backlog visible as evidence rather than failure.
Cost: near zero. Value: honest reporting, not progress on the metric.

**D. Continue leaf waves.** 7–20% yield, ~5 units per wave, with the pool
draining. Viable only as background while A or B is pursued.

Recommendation: **B first** (bounded, testable, unblocks real units), **A in
parallel** as a search, **C as the bookkeeping default**, and **D only if A and
B both stall**.
