# Luna low-completion sweep — 2026-11-17

Two attempts per unit with `gpt-6-luna`; promotion enabled. Dashboard fuzzy scores were used only for selection. No unit was promoted or achieved a verified whole-unit score gain. The [full run report](../runs/agent-runs/2026-11-17_154355.md) includes candidate source diffs, per-function verifier output, assembly comparisons, and prompt logs.

## Results

### collision_subspace
Baseline reported `unavailable`; best reported `unavailable`; promoted `False`.

- Attempt 1: `unavailable`; FAIL SetActors__18CCollisionSubspaceFRC6CLeveli size 68/60; FAIL fn_80122884 size 8/344
- Attempt 2: `unavailable`; FAIL SetActors__18CCollisionSubspaceFRC6CLeveli size 52/60; FAIL fn_80122884 size 8/344

### engine_safe_ptr_bridge
Baseline reported `unavailable`; best reported `unavailable`; promoted `False`.

- Attempt 1: `unavailable`; FAIL fn_80251BB4 size 64/136; FAIL fn_80251C3C size 4/172; FAIL fn_80251CE8 size 4/56; FAIL fn_80251D20 size 4/84
- Attempt 2: `0/0`; Validated candidate duplicates an earlier candidate; compilation skipped

### collision_part_test
Baseline reported `5/7`; best reported `5/7`; promoted `False`.

- Attempt 1: `5/7`; FAIL Initialize__14CCollisionPartFv 5/7 first@0000 reloc=None/None; FAIL fn_801227C0 size 32/76; FAIL fn_8012280C size 32/60
- Attempt 2: `5/7`; FAIL Initialize__14CCollisionPartFv 5/7 first@0000 reloc=None/None; FAIL fn_801227C0 size 32/76; FAIL fn_8012280C size 32/60

### collision_part_ctor
Baseline reported `1/2`; best reported `1/2`; promoted `False`.

- Attempt 1: `1/2`; FAIL fn_80122640 1/2 first@0000 reloc=None/None; FAIL __ct__Q214CCollisionPart9CPartInfoFv size 88/92; FAIL __ct__14CCollisionPartFQ214CCollisionPart8KindType size 108/156; FAIL fn_80122740 size 88/100
- Attempt 2: `1/2`; FAIL fn_80122640 1/2 first@0000 reloc=None/None; FAIL __ct__Q214CCollisionPart9CPartInfoFv size 56/92; FAIL __ct__14CCollisionPartFQ214CCollisionPart8KindType size 76/156; FAIL fn_80122740 size 88/100

### cylinder_collision_part
Baseline reported `2/2`; best reported `2/2`; promoted `False`.

- Attempt 1: `2/2`; OK fn_801229DC 2/2; FAIL __ct__22CCylinderCollisionPartFv size 76/64; FAIL fn_80122A24 size 96/108; FAIL fn_80122A90 size 4/8; FAIL fn_80122A98 size 112/144; FAIL fn_80122B28 size 36/84; FAIL fn_80122B7C size 4/8; FAIL fn_80122B84 size 4/8
- Attempt 2: `2/2`; OK fn_801229DC 2/2; FAIL __ct__22CCylinderCollisionPartFv size 76/64; FAIL fn_80122A24 size 96/108; FAIL fn_80122A90 size 4/8; FAIL fn_80122A98 size 112/144; FAIL fn_80122B28 size 36/84; FAIL fn_80122B7C size 4/8; FAIL fn_80122B84 size 4/8

## Interpretation

Several units contain multiple functions. The current agent sums only verifier rows containing instruction ratios, so its displayed aggregate can omit functions with size mismatches. For example, `cylinder_collision_part` shows `2/2` for one function while seven other functions fail size checks; the unit is not a match. `collision_part_test` and `collision_part_ctor` likewise have partial scores. Compare every verifier row and size result, and do not interpret these aggregates as whole-unit completion. The promotion check also requires the full verifier to return success, so these partial scores did not cause promotion.

The shared `--context` option configures Ollama, not the Codex backend. The script bounds long assembly context and playbook excerpts before both local and cloud requests. Codex model limits and server-side behavior are separate; this run did not capture Codex prompt token counts.
