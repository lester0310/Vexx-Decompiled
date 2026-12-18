# Round 17A results — /tmp/vexx-r17a-4

Worktree link gate baseline: `sha1sum -c config/GJXP51/build.sha1` => OK after
`ninja build/GJXP51/main.dol`.

| unit | verify | asmcheck | link | classification |
|---|---|---|---|---|
| fn_80161c30 | FAIL size 292/320 | 0 | OK | register matrix + merged bool mask (retail `andi. 1` / `andi. 256`, ours `andi. 257`) — stop-on-sight |
| fn_8016c50c | FAIL size 4/320 | 0 | OK | 0x140 un-reversed stub, no experiments left |
| fn_8016d41c | FAIL size 4/320 | 0 | OK | 0x140 un-reversed stub, no experiments left |
| fn_80172d98 | FAIL size 4/320 | 0 | OK | 0x140 un-reversed stub, no experiments left |
| fn_80177690 | FAIL size 316/320 (79/80 insns) | 0 | OK | block placement / branch offsets differ at +0x80/+0x74/+0xb8 — stop-on-sight |

## Notes

- `verify_unit.py` targets `build/GJXP51/obj/game/<unit>.o` and compares against
  `build/GJXP51/src/game/<unit>.o`; the unit objects must be built explicitly
  (`ninja build/GJXP51/src/game/<unit>.o`), they are not emitted by the
  `main.dol` target.
- Retail branch targets are section-relative; the fn_80177690 diff is purely
  basic-block ordering (same instruction sequence), a stop-on-sight class.
- fn_80161c30 also folds `flags & 1` + `flags & 0x100` into one test; retail
  emits two separate `andi.` tests.
- No symbol fixups were needed; no class-5 symbol appeared.
- Shell-call cap (10) reached before any second experiment could be run.
