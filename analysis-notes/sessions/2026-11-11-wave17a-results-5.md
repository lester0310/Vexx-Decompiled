# Round 17A — worktree /tmp/vexx-r17a-5

All five units rebuilt from reconstructions (build succeeded, command 6/6 OK).
None reached the three gates; each first build landed in a stop-on-sight class,
so each unit was classified and stopped per the brief. No unit was linked
(link gate only applies to MATCHED).

| unit | target bytes | compiled bytes | first-build class |
|---|---|---|---|
| fn_8017a3e4 | 320 | 284 | block placement / branch layout (9 insns short; prologue matches, branch targets shifted from 0x18) |
| fn_8017dfc0 | 320 | 304 | bool idiom + frame size (retail `li/bne/li/cmpwi` bool temp; frame 56 vs 48) |
| fn_801b30c4 | 320 | 312 | block placement (switch-on-second-call lowered differently, 2 insns short) |
| fn_80189048 | 328 | 324 | frame size + bool idiom (stmw r30 / frame 64 vs stw r31 / 48; retail `cror so,eq,lt;bns`) |
| fn_80166104 | 332 | 308 | store order + register matrix (stmw r27 vs r29; out[5] store scheduled early; frame 64 vs 56) |

## Reconstruction notes

- `src/game/fn_801b30c4.cpp`: two `FindHistoryItem(...54) + fn_80043CC8` calls
  (state for the `>2` guard, second inside `switch`), then the 0x590–0x5C0 pose
  table and 0x5C0 overrides (49 / 99 / 99).
- `src/game/fn_8017dfc0.cpp`: CActorTree::CIterator over
  `*(level+0x58)+0xAC`, flag bit 0x1000, pick first actor accepted by
  `fn_8017E100`, then nearest by `|fn_800D5650|`; finish with `fn_8017E210`.
- `src/game/fn_8017a3e4.cpp`: 0x854 early-out, flags 0xA70 bit2/bit1 dispatch,
  vtable call via `self+0x260` (short at +0x260, fn at +0x264), modes
  10/28/29/31/37/85.
- `src/game/fn_80189048.cpp`: `fn_8016B124(self,1)`, 0x530 guard, 0x894 set,
  0xFB4 countdown, `fn_801892EC` reset, `fn_80188234` block with BuildAngles
  into 0x108/0x10C/0x110 then vtable mode 1.
- `src/game/fn_80166104.cpp`: 6-float min/max box from spheres (node stride
  0x28, radius at `*(node+4)+4`, centre at node+0x18), `fn_0x8022DBB4` for
  minima and `max__H1Zf_5x_stdRCX01T1_RCX01` for maxima.

## Symbol notes

- Helpers declared locally (no shared-header edits). `CallUpdate` /
  `GetHistoryState` forced `always_inline` to keep the object at one text
  symbol (otherwise verify reports `symbol count target=1 compiled=2`).
- No class-5 symbols requested `sym_fixups.json`; reloc names
  (`fn_0x8022DBB4`, `max__H1Zf_5x_stdRCX01T1_RCX01`,
  `FindHistoryItem__10CHistoriesCFPCcUs`) match retail slices as-is.
