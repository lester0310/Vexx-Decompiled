# Matching Wave 2 summary — 2026-11-11

Five token-limited agents worked 30 near-match units in isolated worktrees.
Base commit `993aed1`; final integration `d5c393c` plus W2-E.

## Result

| Metric | Wave 2 start | Wave 2 end |
| --- | ---: | ---: |
| Complete units | 1,108 | **1,122** |
| Matched functions | 1,675 | **1,690** |
| Matched code bytes | 132,612 | **134,428** |
| Matched code | 5.43% | **5.51%** |

Fourteen units and fifteen functions were recovered. The retail DOL SHA-1
verifies after every batch.

| Batch | Matched | Units |
| --- | ---: | --- |
| W2-A | 4 | `fn_80193ad4`, `fn_8019b6e4`, `fn_801a7e98`, `fn_801a95f4` |
| W2-B | 6 | `fn_801a9588`, `fn_801a9bfc`, `fn_801a8f48`, `fn_801adeb0`, `fn_80193490`, `fn_801a6420` |
| W2-C | 3 | `fn_801a3fcc`, `fn_8019cb10`, `fn_801965b8` |
| W2-D | 0 | — |
| W2-E | 1 | `actor_class_name` (2 functions) |

## Token-saving measures that worked

- A checked-in `tools/verify_unit.py` replaced five independent verifier
  implementations.
- A shared brief let the agent prompts stay short.
- Pre-configured worktrees removed bootstrap output.
- Seeded Wave 1 partial recoveries in W2-C/W2-E saved reconstruction work.
- Capped diffs and a fixed reply format kept agent outputs small.

## Effective source levers

- `volatile int dummy[2]` to pin the retail stack layout (five units).
- Single-assignment booleans for allocation/merging (`fn_8019cb10`).
- Source-order and operand-order changes for scheduling
  (`fn_801adeb0`, `fn_801a3fcc`, `fn_801965b8`).
- Inlining constants instead of naming locals (`fn_801a6420`).

## Blockers

1. **Redundant `mr` after a booleanized null test.** Now confirmed in roughly
   a dozen units. It is not reproducible with the installed compiler and
   should be investigated as a compiler-build/front-end difference.
2. **Compiler-generated `.rodata` bias constant.** `fn_801a40f0` and
   `fn_801a98c4` differ only because retail references a named label; GCC emits
   a local `.rodata` section. Needs a compiler/constant-pool solution.
3. **Haifa scheduling ties and allocation rotation.** Remaining near-match
   units differ by one or two instruction slots.
4. **Symbol work is no longer a blocker for the renamed units.** Eight retail
   `::`/`@` names now use compiler spellings and link cleanly.

## Recommendation for Wave 3

1. Investigate the two compiler-level blockers (redundant `mr`, `.rodata`
   bias) before assigning more units in those classes.
2. Run a symbol-rename-only pass on the rest of `symbols.txt` so future units
   are immediately comparable.
3. Assign the remaining 129 leaf units ≤128 B and the near-match backlog with
   the same token-limited setup.
4. Keep the verifier and brief; add a `--aliases` file if more linker aliases
   are accepted.
