---
unit: game/fn_80160b68
symbol: fn_80160B68
status: near-match (text exact; needs .rodata split + sym fixups)
score: 306/314
updated: 2026-12-18
levers: [switch-case-6-dead-node, kindof-flag-single-assign, type-ptr-local-after-call, int-inrange-inline-blocks-range-fold, float-inrange-inline-loads-bounds-first, explicit-element-pointer-indexed-store, string-copy-ctor-blkmode-slot]
---

# fn_80160b68

Suggested PS2 name `CSpecialCaseLinkEvent::Apply(CActor*, CActor*, CActor*) const`
(high). Switch on `m_type` (0..14) dispatching link events. Confirmed by code:
narrates the link, then hint text / dynamic casts / calculator-memory writes /
actor-tree range loops / gate_beta level unlock.

## Summary

All 314 instructions match retail (opcodes, registers, frame, branch targets).
The only verify failures are relocations: `.rodata` constants (magic double,
`-1.0f`, `0.0f`) resolve against our `.rodata` section rather than retail
`lbl_80276270/78/7C`. Our `.rodata` is byte-identical to retail
0x80276270..0x80276280 (`43300000 80000000 bf800000 00000000`).

To promote:
1. `config/GJXP51/splits.txt`, under `game/fn_80160b68.cpp:` add
   `	.rodata     start:0x80276270 end:0x80276280`
   (start is 8-aligned; the strings before it are 4 mod 8 and also referenced
   only here, but they cannot be owned standalone because the double would
   shift by 4 — keep them as extern labels).
2. `tools/sym_fixups.json`, add `"fn_80160b68.o"`:
   `DeterminePauseMenuHintText` → `CSpecialCaseLinkEvent::DeterminePauseMenuHintText`,
   `__Q25x_std6stringPCc` → `__ct__Q25x_std6stringFPCc`,
   `Delete__Q25x_std6string` → `Delete__Q25x_std6stringFv`,
   `_Q25x_std6string.m_EmptyData` → `m_EmptyData__Q25x_std6string`.
3. Rebuild, `verify_unit.py --all` (or `--allow-section-symbols`), DOL SHA.

No `-mps-float` needed (no FPRs saved).

## Attempts

- 2026-12-18: full rewrite (old source 1188/1256 B, ~295/314 mismatched).
  Levers, in order: (a) switch tree only matched after adding an empty
  `case 6: break;` — GCC's balance_case_nodes counts it (root 7, left root
  [3-4]); jump opt deletes its compare. (b) `CorrectWorldAndHeartCounters(self,
  source, m_type == 3)` reuses the switch compare (mfcr/rlwinm). (c) dynamic
  cast: template on the type-info address, a `bool result=false` assigned once
  under `type == info || (info && in_hierarchy(...))`, and the type address
  copied into a local *after* `GetInfo()` (gives `lis` after `blrl` and
  `cmpw r9,r3`; a param/hoisted pointer is CSE'd into a saved reg). Single
  assignment of the flag fixed the slot/flag r31/r30 swap in case 2.
  (d) `slot >= 1 && slot <= 10` inside `static inline bool InRange(int,int,int)`
  keeps the `cror`/`mfcr` bool (written inline, fold makes `addi -1; cmplwi 9`).
  (e) Float `InRange(float,float,float)` loads both bounds before the first
  fcmpu. (f) calculator store through `static inline SetCalculatorMemory(level,
  slot, value) { float* p = *(float**)(level+424) + slot; *p = value; }` —
  `base[slot]` gives index-first `stfsx`. (g) Frame: real `x_std::string` class
  with inline dtor; declaring `string(const string&)` makes it BLKmode so its
  slot is rounded to 8 bytes → iterators at 16/20 as retail (without it they
  land at 12/16). (h) float literals `-1.0f`/`0.0f` (not extern labels) produce
  retail's pool order double,-1,0. Result: `FAIL fn_80160B68 306/314
  first@0218` with only `.rodata` relocs left (scored with local objcopy
  renames for the 4 fixup symbols). asmcheck 0.

## Blockers

- Needs the `.rodata` split line and sym_fixups entries above (not editable by
  the unit agent).

## Sources

- `analysis-notes/evidence/compiler-lever-playbook.md` rows: inline-argument
  bounds (fn_8016ef28), indexed operand order (`float* p = base + i`),
  `.rodata` ownership (§3.3).
