# Matching Wave 5 summary — 2026-11-11

Five token-limited agents worked 30 untouched leaf units in isolated
worktrees. Base commit `c8b6d1e` (brief); final integration below.

## Result

| Metric | Wave 5 start | Wave 5 end |
| --- | ---: | ---: |
| Complete units | 1,148 | **1,158** |
| Matched functions | 1,715 | **1,725** |
| Matched code bytes | 137,804 | **138,752** |
| Matched code | 5.65% | **5.69%** |
| Byte-complete code | 102,252 | **103,200** |

Ten units and ten functions recovered. The retail DOL SHA-1 verifies.

| Batch | Matched | Units |
| --- | ---: | --- |
| W5-A | 1 | `crecentplayerattacks_hasrecentvictim` |
| W5-B | 3 | `fn_80163174`, `fn_80163358`, `bosses_csumo_801b3b10` |
| W5-C | 3 | `fn_801b5ae4`, `fn_801944f0`, `fn_801945b8` |
| W5-D | 1 | `fn_80194938` |
| W5-E | 2 | `fn_80196f14`, `fn_801aca94` |

## Symbol work

| Old | New | Address |
| --- | --- | --- |
| `__cl__17safe_ptr<6CActor>CFv` | `__cl__Ct8safe_ptr1Z6CActor` | `0x8023F414` |
| `Bosses::CSumo::EnterReturnMode` | `EnterReturnMode__Q26Bosses5CSumo` | `0x801B3B10` |
| `CRecentPlayerAttacks::HasRecentVictim` | `HasRecentVictim__20CRecentPlayerAttacksP6CActor` | `0x8015FA90` |

## Blocked classes

**Named-constant / constant pool — 11 units.** The dominant blocker:

- `fn_801a53d0`, `fn_801a8fb4`, `fn_801a900c` (`lbl_8027FCF0`,
  `lbl_80280450`, `lbl_80280460`)
- `fn_801a9064` (`lbl_80280470`), `fn_801a4228` (`lbl_8027FA98`),
  `fn_801a5428` (`lbl_8027FD00`)
- `fn_801a5fc0` (`lbl_8027FE70`), `fn_801a7358` (`lbl_80280108`),
  `fn_801a78d0` (`lbl_802801A8`)
- `fn_801a68c0`, `fn_801a9934` (`lbl_8027FFA0`)

MWCC emits a local `.rodata` literal; retail loads a named global, and these
units own no `.rodata` bytes, so `--allow-section-symbols` does not apply.
Forcing an `extern` reference costs a 24-byte frame. This is a compiler
constant-pool decision, not a source-shape one.

**Frame size — 5 units:** `fn_801a92c8` (32/24), `fn_801ac764` and
`fn_801ac7c4` (48/32), `fn_801991e4` (32/24), `fn_80189190`.

**Scheduling / store order:** `fn_80166f64`, `fn_801983f4`, `fn_80194550`,
`actor_damaged`.

**Unconfirmed vtable slot:** `fn_80195cac` (`self+0x260` → `+0x264`).

## Coordinator work (W5-0)

- `AudioInstance` (ObjDiff 100%, 35/35 functions, 31,716 B) is blocked at
  **link**: our object references `x_std::list<AudioInstance*>` members
  (`begin`, `empty`, `erase`) that no object defines under those manglings, and
  several relocations use local section offsets where retail names
  `StopPlayback__13AudioInstanceFfb`. Symbol work spanning other units, deferred.
- `fn_80189190`: the real first blocker was an out-of-line `static` dispatch
  helper (symbol count 2 vs 1). Marking it `static inline` fixed that; the unit
  now fails only on the frame-size class (344/348, frame 0x20 vs 0x30). The
  source change is committed but the unit stays `NonMatching`.

## Integration lessons

1. **A failed link leaves a partial `main.elf`,** and ninja then builds a bad
   DOL from it. After any failed promotion experiment, delete
   `build/GJXP51/main.elf` and `build/GJXP51/main.dol` and relink before
   trusting the SHA-1 gate.
2. **`verify_unit.py` pairs functions by address,** so a demangled retail
   symbol name can pass verification and still fail the link with `L0039`.
   Confirm the object's emitted spelling (one `nm | grep -m1 ' T '`) at promote
   time for any unit promoted with a demangled name.
3. Ten of thirty units matched — the same yield as Wave 4, but from untouched
   stubs rather than near-match ties, which confirms the near-match queue is
   exhausted for now.

## Wave 6 recommendation

1. **Probe the named-constant class first.** It is 11 units on one cause. Test
   whether a matching unit already owns those `lbl_8027FExx`/`lbl_80280xxx`
   globals; if so, spelling the reference to resolve there may clear the whole
   cluster without cost.
2. Retire the frame-size cluster only if a new lever appears; do not grind it.
3. Continue the untouched-leaf queue below 120 B (34 units remain in that pool)
   with the same five-batch structure.
4. Keep the redundant-`mr` class excluded.
