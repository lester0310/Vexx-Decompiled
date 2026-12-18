# Register-matrix probe — `player_target_search` (2026-11-11)

**Question:** can a source idiom collapse the register-matrix class, the way
source shape closes other gaps? Unit starts at 93/94 instructions with the
prologue differing (`frame 80` vs retail `128`, fewer saved registers).

## Experiments

| # | Change | Result |
| --- | --- | --- |
| 1 | Hoist the four `x_cos` results into locals shared by both calls | 300 bytes (vs 372), frame 64 — compiler CSE'd the second set of `x_cos` calls, much worse |
| 2 | Separate `c1..c4` / `d1..d4` locals per call | 372 bytes, frame **88**, saves `f26`–`f28` |
| 3 | Add `float a0 = lbl_802A7A84;` hoisted across both calls | 372 bytes, frame 88, saves `f26`–`f29`; 103 differing instructions |

## What retail actually does

Retail keeps the scale constant in `f31`, the base angle in `f27`, three
`x_cos` results in `f28`–`f30`, and the fourth in `f5`, then copies them into
argument registers with `fmr`. Frame is 128 bytes with `f27`–`f31` and
`stmw r23` (nine GPRs).

## Conclusion

Source shape **does** move register allocation (frame 80 → 88, saved FPRs
3 → 4), so this class is unlike frame-size and constant-pool, which were fixed
by the toolchain. But the response is not monotone or predictable: hoisting
results *reduced* the function to 300 bytes through common-subexpression
elimination, and the remaining gap (retail's 128-byte frame, nine saved GPRs,
five saved FPRs) never appeared.

**Verdict: not a repeatable idiom.** There is no rule to apply across the
cluster; each unit would be an open-ended search. The class stays on
stop-on-sight.

## What is still worth doing

A **one-instruction sweep** is different from the general class. Seven units
sit one instruction from matching with a *deterministic* difference — a swapped
operand or a single base register:

| Unit | Matched | Deterministic difference |
| --- | --- | --- |
| `player_attack_air` | 44/45 | phys-pointer reload at `0x3c` |
| `player_swim_surface` | 73/74 | store order / missing base `addi` |
| `player_cliff_climb_up` | 75/76 | `f30`/`f31` swap |
| `player_water_current` | 104/103 | `f30`/`f31` caching vs `r29`/`r30` reloads |
| `fn_8019508c` | 52/49 | `r30` holds `&angles` vs `&direction` |
| `player_swim_input` | 62/64 | `bgt` vs `cror/bns` |
| `player_angle_smoothing` | 1 of 2 fns | frame 0x30 vs 0x50 plus one instruction |

Each of these can be attacked by swapping the two operands of the one
offending expression — cheap, bounded, and testable in a single build per
candidate. That is a better use of the next batch than another band sweep.
