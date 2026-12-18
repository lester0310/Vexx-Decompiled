# Matching Wave 1 summary — 2026-11-11

Five subagents worked the 54 remaining units from
`archived/tools/next_150_units.txt`, split into balanced batches. Base commit
`77a2cd0`; final commit `a987cbe`.

## Result

| Metric | Before | After |
| --- | ---: | ---: |
| Complete units | 1,099 | **1,108** |
| Matched functions | 1,649 | **1,675** |
| Matched code bytes | 128,868 | **132,612** |
| Matched code | 5.28% | **5.43%** |
| Byte-complete code | 93,136 | **96,880** |

Nine units and twenty-six functions were recovered and linked from source.
The retail DOL SHA-1 verifies after every promotion.

| Unit | Functions | Instructions | Bytes | Commit |
| --- | ---: | ---: | ---: | --- |
| `bosses_cnormalyabu2` | 1 | 170/170 | 680 | `b62fa6a` |
| `fn_8019d8d8` | 1 | 79/79 | 316 | `4520a8a` |
| `fn_80197ab0` | 1 | 46/46 | 184 | `4520a8a` |
| `player_attack_release` | 1 | 71/71 | 284 | `4520a8a` |
| `fn_8019e768` | 1 | 39/39 | 156 | `4520a8a` |
| `enemies_cshark` | 18 | 237/237 | 948 | `7711ce5` |
| `fn_80197484` | 1 | 49/49 | 196 | `7711ce5` |
| `text_iterator_ctor` | 1 | 30/30 | 120 | `7711ce5` |
| `cgameevent_createlinkevent` | 1 | 215/215 | 860 | `a987cbe` |

## Symbol and alias changes

- `Bosses::CNormalYabu2::Begin` → `Begin__Q26Bosses12CNormalYabu2`
- `CTextIterator::__ct` → `fn_801A0BC4`
- `CGameEvent::CreateLinkEvent` → `CreateLinkEvent__10CGameEventPCc`
- Added `PROVIDE (__ct__vector_uint_ui = 0x80225A0C)` for the retail
  `x_std::vector<unsigned int>` constructor. The existing
  `__dt_t8safe_ptr1Z6CActor = 0x802257C0` alias was reused for the retail
  `_._t8safe_ptr1Z6CActor` destructor.

Every alias address was checked against `config/GJXP51/symbols.txt`, and the
linked DOL remained byte-identical.

## Recurring blockers

1. **Redundant retail pointer copy.** `fn_8019ed20`, `fn_80196b10`,
   `player_interact_push`, `fn_80177690`, `fn_80161c30`, `player_swim_turn`,
   `fn_8017fd6c`, and `player_water_impact` contain a retail
   `mr rQ, rP` between a booleanized null test and its reuse. Pure C++ copy
   propagation removes it in every form tried, including a 79k-iteration
   permuter run. This looks like a front-end/cprop difference in the installed
   compiler build, not a recoverable source shape; it should be investigated
   separately before spending more per-unit time.
2. **Haifa scheduling ties.** `fn_801ab47c`, `fn_801b49c8`, `fn_8019ec60`,
   `astani_font_metrics`, and `fn_801985e4` differ by one or two independent
   instruction slots.
3. **Allocation rotation.** `fn_801b1c18`, `fn_8019331c`,
   `player_actor_query`, `bosses_cnormalyabu1`, `chudlinkevent_apply`, and
   `text_iterator_cause` differ mainly in callee-saved or local-alloc
   assignment.
4. **Loop-invariant `lis` hoisting.** `fn_801b2574` matches the instruction
   count but hoists two string-pointer constants that retail recomputes.
5. **Bool materialisation.** `fn_80161c30` needs `andi.` + `mfcr` + `extrwi`;
   the installed compiler folds the expression differently.
6. **Template/class surface.** `engine_actor_list_clear_bridge` needs
   `x_std::vector`/`list` and the `CActor`/`CParticle`/`CMachineConnection`
   declarations before its ten functions can be compared.

## Symbol work still outstanding

These units need a `symbols.txt` rename or alias before they can be promoted:

- `bosses_cnormalyabu1` — `Bosses::CNormalYabu1::Begin`
- `chudlinkevent_apply` — `CHudLinkEvent::Apply`
- `text_iterator_cause` — `CTextIterator::HandleCause`
- `actor_class_name` — `@15384` is not a valid ProDG assembler symbol
- `cspawnonlevelreloadlinkevent_apply` — `CSpawnOnLevelReloadLinkEvent::Apply`,
  `CLevelEntryTask::__ct`, `CLevelEntryTasks::Add`
- `fn_8016062c` — callee `CParticle::Level` needs an alias

## Partial work retained

`x_string_assign` has two of three functions matched; `fn_80014AE8` remains
78/114, so the unit was not promoted. Other partial recoveries are in the
Wave 1 worktrees:

- `/tmp/vexx-w1-a/RESULTS.md`
- `/tmp/vexx-w1-b/RESULTS.md`
- `/tmp/vexx-w1-c/RESULTS.md`
- `/tmp/vexx-w1-d/RESULTS.md`
- `/tmp/vexx-w1-e/RESULTS.md`

## Wave 2 recommendation

1. Add a checked-in relocation-aware per-symbol verifier under `tools/`; every
   agent independently wrote one, and raw `fdiff` under-reports branch matches.
2. Resolve the outstanding symbol renames in one batch, then re-run those units.
3. Start with the near-match backlog (37 units at ObjDiff ≥90%, then the
   remaining 50–90% units) and the 129 leaf units ≤128 B.
4. Timebox the redundant-pointer-copy class until the compiler-build question
   is answered; it blocks at least eight units.
5. Keep large suites (>10 KB) out of unit-matching waves; they need
   function-level reconstruction.
