# Round 18B — large single-function player units — 2026-11-11

8 units, 2 agents × 4 units, 2 experiments per unit. **0 promoted, 0 banked.**

## Result

| Unit | Current | Retail body | Outcome |
| --- | ---: | --- | --- |
| `player_interact_switch` | 10/1111 insns | 4,444 B state switch (`x_atan2`/`x_sqrt`/`x_sin`, ~30 branches) | full-body reconstruction needed |
| `player_damage_hazard` | 32/692 | 2,768 B paired-single SIMD physics (`psq_l`/`lq`/`vextd*`, 36 `fmuls`) | full-body reconstruction needed |
| `player_ledge_grab` | 38/690 | 2,760 B multi-call state evaluator (46 `bl`) | full-body reconstruction needed |
| `player_portal_teleport` | 31/641 | 2,564 B constructor-like state reset (193 `stfs`, 102 `stw`, 4 zero-fill loops) | full-body reconstruction needed |
| `player_claw_slash` | 124/2096 B | stub | agent never built the object; no analysis |
| `player_ground_pound` | 124/1616 B | stub | same |
| `player_health_drain` | 56/1440 B | stub | same |
| `player_dive_strike` | 112/1224 B | stub | same |

## Premise error

These were category-B **fresh** units (stubs), not partial reconstructions. The
"large partially-matched" label came from the earlier fuzzy scan, where the
matched bytes were stub prologues. Every unit needs a full-body reversal of
1.2–4.4 KB, which is not tractable inside a 2-experiment wave slot.

The second agent also lost its budget to a procedural error: it ran
`verify_unit` before building, so a missing `.o` was misread as a blocker for
all four units. The units compile normally in the main tree.

## Consequence

Large single-function units are the same class of work as the 18C suites:
they need dedicated single-unit sessions, not wave slots. Wave rotation should
restrict itself to units whose source is already a substantial body.
