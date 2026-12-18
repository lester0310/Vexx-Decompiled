# Round 17A — results (worktree `/tmp/vexx-r17a-1`)

All five units were reconstructed from the retail split objects
(`build/GJXP51/obj/game/<unit>.o`) and compiled once. Every first build
landed in a stop-on-sight class, so no second experiment was spent per the
brief. No unit reached the three-gate bar.

| unit | retail | compiled | gate 1 (`verify_unit --all`) | gate 2 (`asmcheck`) | classification |
|---|---|---|---|---|---|
| fn_8015c578 | 76 insns / 304 B | 73 / 292 B | FAIL 292/304 | 0 | store order + missing `lbl_80275450` constant-pool load (block placement) |
| fn_801a3a8c | 76 / 304 B | 77 / 308 B | FAIL 312/304 | 0 | register matrix: retail saves f28 + r28, compiled does not |
| player_spin_cutoff | 76 / 304 B | 76 / 304 B | FAIL 6/76 first@0 | 0 | frame size 176 vs 160 (same saved set) + retail `subfic`/`adde` bool idiom |
| fn_8016e194 | 77 / 308 B | 72 / 288 B | FAIL 288/308 | 0 | frame size 64 vs 56 (same saved set) + retail `mfcr`/`rlwinm` bool idiom |
| fn_8016f20c | 77 / 308 B | 78 / 312 B | FAIL 312/308 | 0 | frame size 48 vs 40 (same saved set) |

## Notes

- Gate 2 (`asmcheck`) reported `TOTAL asm instructions: 0` for all five, but
  gate 1 failed, so gate 3 (link + sha1) was not claimed for any unit.
- `fn_8015c578`: body matches through the vtable/arg setup. Retail loads one
  extra pool constant (`lbl_80275450` plus `fmr f2,f1`, dead at the call site)
  and emits the constant stores in a different order than the natural
  ascending-field source.
- `fn_801a3a8c`: formula reconstructed as
  `a = (d-t)/d + C1`, `b = C2 - (d-t)/d`, `b *= C0 if t >= C3`,
  result `b+a` or `a*C0+b`. Compiled structure is close but the allocator keeps
  zero in a temp instead of f30 and drops the f28/r28 pair.
- `player_spin_cutoff`: real body is the backward-blocking-collision recoil
  (`FindClosestBlockingCollisionFromSphere` -> `BackwardInWorld` -> `x_sqrt` ->
  `fn_8019945C`), not the stale comment in the stub. Only the local-declaration
  order (collision buffer before direction vector) and the early-return shape
  differ from retail; the final `hit != 0` is retail's `subfic`/`adde` idiom.
- `fn_8016e194`: tail matches the matched `fn_80193E64` pattern
  (`a != 0 || b != 0`), but retail materialises the conjunction via
  `mfcr`/`rlwinm`; compiled uses branches. Rentail frame is 8 B larger.
- `fn_8016f20c`: angle setup, vtable dispatch, `fn_801AC824`, mode-0x40 guard
  and swim-cam path all reproduced; retail reserves 8 B more local space.

## Symbol changes

None. Retail symbol names already match (`fn_8015C578`, `fn_801A3A8C`,
`fn_80181D9C`, `fn_8016E194`, `fn_8016F20C`); no `tools/sym_fixups.json`
entries were needed.
