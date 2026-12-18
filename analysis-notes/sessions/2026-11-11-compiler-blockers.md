# Compiler-level blocker investigation — 2026-11-11

Two recurring blockers were investigated before Wave 3. One has a working
source/topology fix; the other appears to be a compiler-build difference.

## 1. `.rodata` bias constant vs named label — solved

Affected units: `fn_801a40f0`, `fn_801a98c4`.

### Cause

GCC 2.95 emits the unsigned-int-to-float bias constant as a local `.rodata`
section. The retail split assigns the same 8 bytes to a named label
(`lbl_8027FA68`, `lbl_80280540`) owned by an auto-generated rodata unit.
The text instructions are identical; only the relocation target differs
(section symbol `.rodata` vs the named data symbol).

### Fix

Move the constant into the unit's own split:

```
game/fn_801a40f0.cpp:
	.text       start:0x801A40F0 end:0x801A4140
	.rodata     start:0x8027FA68 end:0x8027FA70

game/fn_801a98c4.cpp:
	.text       start:0x801A98C4 end:0x801A9928
	.rodata     start:0x80280540 end:0x80280548
```

Both units were then configured `Matching`. The source objects now provide the
exact 8 bytes at the same addresses, so the linked DOL is unchanged and
ObjDiff reports `100.0%` / `complete: true`.

`tools/verify_unit.py` gained `--allow-section-symbols` for this case. It only
accepts a section-symbol/named-symbol difference when the split `.rodata` /
`.sdata2` / `.data` bytes are identical.

Verification:

- `verify_unit.py ... --allow-section-symbols`: `OK` for both units.
- `asmcheck`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` + `sha1sum -c`: `OK`.
- Dashboard: 1,122 → **1,124 complete units**; complete code 98,696 → 98,876 B.

### Wave 3 guidance

For a near-match with a local `.rodata` constant, add the constant's address
range to the unit's split, rebuild, and verify with
`--allow-section-symbols`. Do not add a linker alias or an assembly symbol.

## 2. Redundant `mr` after booleanized null test — unresolved

Affected units include `fn_8019ed20`, `fn_8017fd6c`, `fn_80177690`,
`fn_80196b10`, `player_interact_push`, `player_swim_stroke`, and
`player_water_dampening`.

Retail contains one extra pointer copy:

```
subfic  rX, rP, 0
adde    r0, rX, rP
mr      rQ, rP          # missing in our output
cmpwi   cr7, r0, 0
```

### Tests performed

- **Compiler versions:** 3.7 (v1.46), 3.8.1 (v1.54/1.55), 3.9.3 (v1.76). All
  produce the same output without the copy. No v1.79 compiler is present in the
  workspace or reference trees.
- **Optimization flags:** `-O1`, `-O2`, `-O3`, `-Os`, `-fno-gcse`,
  `-fno-cse-follow-jumps`, `-fno-cse-skip-blocks`, `-fno-rerun-cse-after-loop`,
  `-fno-strength-reduce`, `-fno-inline`, `-fno-expensive-optimizations`,
  `-fno-schedule-insns`, `-fno-schedule-insns2`, `-fno-omit-frame-pointer`,
  `-fno-caller-saves`, `-fno-regmove`, `-fno-optimize-register-move`,
  `-fno-function-cse`, `-fno-force-addr`, `-fno-force-mem`,
  `-fno-default-inline`, `-fno-reg-struct-return`,
  `-fno-branch-count-reg`. None produced the exact sequence.
- **Source shapes:** plain/const/register copy, `void*` and integer casts,
  pointer arithmetic, indexed forms, self-assignment, type-punned copy,
  conditional selects, `if/else` copies, inline identity helpers, pointer
  wrappers, copy constructors, reference members, conversion operators,
  `volatile` copies, and extra live temporaries. Only a reference member or a
  conditional select produced `mr`, and both also added a stack store or an
  extra branch.

### Conclusion

The extra copy is not reproducible with the installed SN ProDG v1.76
front-end. It is most likely a retail compiler build (v1.79) or optimization
pass difference, not an unrecovered source idiom. Further per-unit work on
this class is low-value until a matching compiler build or patch is available.
Wave 3 should skip this class.

## Named-constant class — probed, closed (Wave 5 follow-up)

Eleven Wave 5 units failed on one cause:

`fn_801a53d0`, `fn_801a8fb4`, `fn_801a900c`, `fn_801a9064`, `fn_801a4228`,
`fn_801a5428`, `fn_801a5fc0`, `fn_801a7358`, `fn_801a78d0`, `fn_801a68c0`,
`fn_801a9934`.

Symptom: 20/22 words match; the two differing words are the load of a magic
double (`2^52 + 2^31`, the u32→f64 bias). Retail loads it from a named global
(`lbl_8027FExx` / `lbl_80280xxx`); MWCC emits a local `.rodata` literal.

### What the probe established

- The retail objects for these units contain **no `.rodata` section**. The
  constant is a single shared 8-byte object in the orphan `.rodata` region.
- No unit in `splits.txt` owns those addresses, so the split-ownership fix
  used in Wave 4 (`--allow-section-symbols`) cannot apply.
- Promoting `fn_801a7358` as-is **links successfully** but produces a DOL
  SHA-1 mismatch: our constant is placed at a different address than
  `0x80280108`, so the `lis` displacement differs. There is no content
  deduplication that would rescue it.

### Conclusion — corrected 2026-11-14

This is a linker/constant-pool difference, not a source idiom: the retail build
resolved identical per-TU literals to one address, ours does not. No source
shape can express it, because the sequence is compiler-generated.

**Correction:** the class is not permanently blocked. `fn_801a5484` matched by
adding the 8-byte bias range (`0x8027FD18`–`0x8027FD20`) to its unit split and
verifying with `--allow-section-symbols`; reconfiguring shrank the surrounding
auto-rodata blobs, the constant landed at the retail address, and the DOL SHA
stayed valid. See
[`fn_801a5484-match-2026-11-14.md`](../units/fn_801A5484/2026-11-14-match.md).

The split-ownership fix applies when the named label is a single 8-byte bias
constant that can be owned by one unit's split without overlapping another
split. For each such unit, try the split range first and keep the DOL SHA gate;
do not skip the unit on class alone.

## Frame-size class — probed, closed (pre-Wave 7)

Thirteen units across Waves 5–6 failed with an identical body and a larger
retail frame. Probe unit: `fn_801a530c` (target frame 32, ours 24).

The two objects differ only in the prologue/epilogue:

| | retail | ours |
| --- | --- | --- |
| frame | `stwu r1,-32` | `stwu r1,-24` |
| saved `f31` | `24(r1)` | `16(r1)` |
| saved `r31` | `20(r1)` | `12(r1)` |
| LR slot | `36(r1)` | `28(r1)` |

The save slots shift by 8, leaving 20 unused bytes at the bottom of the retail
frame where ours has 12. No instruction in the body uses the difference.

### What the probe established

- Experiment 1: replacing the trailing constant with a `double` temporary
  (`double c = (double)lbl_8027FCE0; ... (float)c`) folds away completely and
  the frame stays at 24. No stack store appears.
- Stack alignment is not the cause: **106 `Matching` units already use 24-byte
  frames**, including non-leaf functions with 2–3 calls (`fn_8019787c`,
  `fn_801b4898`, `fn_801bd018`, `fn_80163f44`). There is no 16-byte frame rule
  and no ABI outgoing-argument-area rule.
- The delta is a constant +8 across the cluster (32/24, 16/8), with identical
  saved-register sets, so it is not register pressure or a missing local.

### Conclusion

The extra slot is a per-function compiler allocation artifact (reserved local
area with no generated access). It cannot be expressed in source without adding
instructions or stores. **The frame-size class is permanently excluded**, like
the redundant-`mr` and named-constant classes. Affected units: `fn_801673d4`,
`fn_801a530c`, `fn_801a91d0`, `fn_801a9328`, `fn_801a4300`, `fn_801a97e0`,
`fn_801a9394`, `fn_801a9850`, `fn_801a92c8`, `fn_801ac764`, `fn_801ac7c4`,
`fn_801991e4`, `fn_80189190`.
