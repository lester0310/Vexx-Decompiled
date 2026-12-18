# Rescue brief: six remaining units — 2026-11-16

All six are currently NonMatching. Prioritize relocation-aware verification, behavioral equivalence and the project rules: C++98, stock ProDG 3.9.3 `-O2 -G0`, no inline asm, register pins, or empty barriers. `asmcheck` does not detect pins. Source paths below are relative to this evidence directory. Scores are instruction matches only when the verifier reports them; size failures report bytes.

## `fn_80161d70`

- [Current source](../../src/game/fn_80161d70.cpp)
- Current verifier: `FAIL fn_80161D70 57/70 first@0000 reloc=None/None`
- Registry lead: fn_80161d70 | 57/70 | 280/280 | frame 48 vs 56 (+8 B bottom padding, systematic) + int->double magic in local .rodata vs shared lbl_80276530 (constant-pool); inline dynamic_cast body incl. isType r30 already matches

Retail 0x38 frame vs compiled 0x30 shifts 11 words. Bias constant bytes 4330000080000000 match retail at 0x80276530. Isolated split ownership experiment yielded 59/70 with section-symbol mode; compiled linked DOL failed SHA because frame differs. `--allow-section-symbols` does not prove section equivalence. Tested unused float arrays, double/long long locals, references, inline helpers, scopes, warning wrappers, format attributes, pack pragmas: no match. Synthetic extra arguments forced frame 0x38 with extra stores and changed behavior, diagnostic only. [Detailed audit](../units/fn_80161D70/2026-11-16-constant-ownership.md).

## `fn_80196814`

- [Current source](../../src/game/fn_80196814.cpp)
- Current verifier: `FAIL fn_80196814 42/46 first@0064 reloc=None/None`
- Registry lead: `fn_80196814` | 46 | 42/46 words: identical code but `begin` in `r9` vs retail `r4` and length in `r11` vs retail `r9` (value already in `r0`). Permuter best (44/46, first@0x78) uses `selector = *begin` in the condition, which fixes begin=`r4`/count=`r9` but forces the compare value into `r30` (selector is live across the first call). Base-shaped source keeps value=`r0` but the allocator ties begin/count to `r9`/`r11`; no shape found that yields `r4`/`r9`/`r0`.

Base 42/46; known selector-assignment form 44/46 first mismatch 0x78, but loaded value lives in r30 rather than r0. Named begin/count, nested checks, goto and conditional forms yielded 40–42/46 or 188/184. Unconditional dereference experiments are diagnostic only: they can dereference an empty vector. Prior work and known form in [notes](../units/fn_80172058/2026-11-15-match.md). Temporary experiments `/tmp/96814sweep` and `/tmp/96814next`.

## `fn_8019a1c0`

- [Current source](../../src/game/fn_8019a1c0.cpp)
- Current verifier: `FAIL fn_8019A1C0 51/56 first@005c reloc=None/None`
- Registry lead: fn_8019a1c0 | 16/56 (220/224 B) | one short: retail copies obj to a second register (`mr r9,r10`) and schedule

Five differences at 0x5c, 0x64, 0x68, 0x70, 0x74: target uses r11 for this offset, r7 for subfic scratch and r0 for boolean; current uses r0, r9, r11 respectively. 840 dependency-preserving declaration-order candidates produced no match. Ternary null load and declaration reorder stayed 51/56; direct callback argument form 216/224 bytes. Temporary candidates `/tmp/9a-order` and `/tmp/9a1csweep`. Preserve callback, guarded loads and ABI.

## `fn_801a87bc`

- [Current source](../../src/game/fn_801a87bc.cpp)
- Current verifier: `FAIL fn_801A87BC 29/34 first@0024 reloc=None/None`
- Registry lead: FPR f30/f31 allocation priority swap (sister to fn_801a7a48)

29/34 first mismatch 0x24; f30/f31 live-range allocation swap. Pointer-load order, pointer reuse and named product left 29/34; reload or pointer reuse shrank to 128/136, volatile spill 144/136, reassociation 19/34. Arithmetic reassociation and reload across a call may change semantics and were diagnostic only. See [cluster sweep](2026-11-16-cluster-sweep.md) and [FPR rescue](../units/fn_801A7A48/2026-11-13-rescue.md).

## `fn_801a77a8`

- [Current source](../../src/game/fn_801a77a8.cpp)
- Current verifier: `FAIL fn_801A77A8 28/33 first@0024 reloc=None/None`
- Registry lead: FPR f30/f31 allocation priority swap (sister to fn_801a7a48)

28/33 first mismatch 0x24; sister FPR swap. Load order, named product and pointer local retained 28/33; reload/pointer reuse 124/132, volatile spill 140/132, alternative arithmetic 136/132. Reassociation and reload across a call are diagnostic only and may change semantics. See [cluster sweep](2026-11-16-cluster-sweep.md) and [FPR rescue](../units/fn_801A7A48/2026-11-13-rescue.md).

## `fn_80194ca0`

- [Current source](../../src/game/fn_80194ca0.cpp)
- Current verifier: `FAIL fn_80194CA0 31/38 first@0060 reloc=None/None`
- Registry lead: Store of returned vector3 to phys + 0x1c emits words in order +0x1c, +0x24, +0x20 (X, Z, Y) in retail vs X, Y, Z in compiler

31/38 first mismatch 0x60. Retail and source both use aggregate copy producing X/Z/Y ordering, but registers differ: retail r11/r10/r0/r9 versus compiled r10/r9/r11/r0. Explicit field store permutations produced 148/152; address variants 29/38 or size 148/152 and an additional local copy 168/152. Preserve returned vector ABI and zero/null behavior. Temporary candidates `/tmp/94casweep`, `/tmp/94canext`.

## Promotion gates

Verify each candidate with `python3 tools/verify_unit.py game/<unit> --all`, check source for register pins and inline asm, run `python3 tools/asmcheck.py game/<unit>`, then update `configure.py`, rebuild `ninja build/GJXP51/main.dol` and check `sha1sum -c config/GJXP51/build.sha1`. Regenerate `ninja build/GJXP51/report.json` and `python3 tools/generate_dashboard.py`; update the blocker registry and write dated evidence. Review [compiler lever playbook](../evidence/compiler-lever-playbook.md) before new experiments. Temporary paths are ephemeral.
