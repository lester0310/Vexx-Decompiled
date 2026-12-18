# Structural batch B — 2026-11-11

## accum_timer — MATCHED (functions), link gate external failure

- `verify_unit --all`: all 5 OK
  - fn_8000D390 12/12 (ctor)
  - fn_8000D3C0 10/10 (deleting dtor)
  - fn_8000D3E8 17/17 (Clear)
  - fn_8000D42C 13/13 (StartTiming)
  - fn_8000D460 31/31 (EndTiming)
- `asmcheck`: `TOTAL asm instructions: 0`
- 332 bytes / 83 instructions
- Fix: the 5th symbol is a MWCC deleting destructor, not a virtual
  destructor (retail ctor has no vtable store). Replaced `delete self` with
  `__builtin_delete(self)` in `fn_8000D3C0`, matching the project pattern
  (`src/game/fn_80167440.cpp`). This corrected the 40-byte wrapper and
  restored all downstream function offsets.
- Link gate: `ninja build/GJXP51/main.dol` fails on an unrelated unit:
  `handleportalcrossed_13cjinxedcamerafp7cportalp6cactor.cpp`:
  undefined symbol `safe_interlevel_portal`. `sha1sum -c` therefore cannot
  run (main.dol not produced). This is outside this batch's units.

## collision_part_ctor — BLOCKED

Recovered split: fn_80122640 (set radius), `CPartInfo::CPartInfo`,
`CCollisionPart::CCollisionPart(KindType)`, fn_80122740 (deleting dtor).

- fn_80122640 2/2 OK after adding the missing 4-byte class pad (CPartInfo
  is embedded at 0x04).
- `CPartInfo::CPartInfo` size 88/92 (one instruction short).
- `CCollisionPart` ctor size 148/156 (two instructions short).
- fn_80122740 16/25, first divergence at 0x114.
- Blocker: constructor init sequence / store order. Retail uses a distinct
  zero literal (`lbl_8026E214` vs `lbl_8026E218`) and interleaves the
  vtable store; ours reorders. Store-order class (stop-on-sight).
- 1 codegen experiment used.

## collision_subspace — BLOCKED

Recovered split: `SetActors`, fn_80122884.

- `SetActors` 12/15, first divergence at 0x1c (extra argument moves around
  the 0x18->0x1c copy; call target is `fn_8004FE84`, not the stub's
  `fn_80050E60`).
- fn_80122884 size 336/344 (two instructions short). Reconstructed as a
  radius/y/xz-distance test using `x_sqrt`, `min<float>` (`fn_0x8022DBB4`)
  and `lbl_8026E304` / `lbl_8026E308`.
- Blocker: register matrix / float scheduling around the two `min` call
  sites and stack-slot allocation (stop-on-sight).
- 1 codegen experiment used.

## engine_safe_ptr_bridge — BLOCKED

Recovered all four functions: find-by-id (64-byte entries, 0x3c key
offset), 16-byte element erase, 8-byte element clear, 16-byte element
reset.

- fn_80251BB4 124/136, fn_80251C3C 156/172, fn_80251CE8 52/56,
  fn_80251D20 80/84.
- Blocker: loop lowering / frame — retail keeps counted-loop guards
  (`mr.` + `beqlr` + empty `bdnz`) and a `min(1, remaining)` erase
  sequence; ours collapses them by 1–9 instructions. Register
  matrix/redundant-`mr` class (stop-on-sight).
- 1 codegen experiment used.

## Symbol changes

None. No `tools/sym_fixups.json` edits were required; all relocations
(`__builtin_delete`, `fn_8004FE84`, `x_sqrt__Ff`, `fn_0x8022DBB4`,
`lbl_8026E304/308/214/218`, `lbl_802B1040`, `lbl_8027CFC4`) matched the
retail names directly.
