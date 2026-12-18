# Matching Wave 1 plan — five subagents (2026-11-11)

Snapshot: commit `77a2cd0` (`Match fn_801a3124`), 2026-11-11 10:18 CST.
The queue is live: an active worker committed during this analysis, so refresh
`configure.py` and `build/GJXP51/report.json` immediately before launch.

## Current state

| Metric | Value |
| --- | ---: |
| Configured game units | 1,936 |
| `Matching` units | 1,099 (56.8%) |
| `NonMatching` game units | 837 (plus 2 runtime objects) |
| Matched functions | 1,649 / 10,715 (15.4%) |
| Matched code | 128,868 / 2,440,192 B (5.28%) |
| Byte-complete code | 93,136 B (3.82%) |
| Retail DOL SHA-1 | `8b48e23a123a4a5509f5ee924bda11bfc780b76e` |

Largest opportunity: 41 aggregate suites over 10 KB account for 1,784,324 B
of the 2,273,172 unmatched bytes. The other 796 units total only 488,848 B
and are the practical unit-matching queue.

## Recommended Wave 1 scope

The 150-unit candidate list in `archived/tools/next_150_units.txt` now has 96 matching
units and 54 remaining. Wave 1 assigns those 54 units to five agents, balanced
by estimated recovery effort (placeholder recovery = 4, near-match = 1–2,
multi-function surcharge). Near-match units are the quick wins; placeholder
units keep the pipeline moving on missing behavior.

| Batch | Units | Code bytes | Near-match (≥80%) | Recovery needed | Theme |
| --- | ---: | ---: | ---: | ---: | --- |
| W1-A | 11 | 4,640 | 5 | 5 | Events, collision unload, string, gameplay |
| W1-B | 11 | 3,692 | 5 | 5 + 1 medium | Enemies, HUD, text ctor, gameplay |
| W1-C | 11 | 4,360 | 6 | 5 | Octree, engine actor list, player water |
| W1-D | 11 | 3,260 | 5 | 5 + 1 medium | Actors, bosses, events, text cause |
| W1-E | 10 | 4,140 | 4 | 5 + 1 medium | Platform/octree recovery, player, misc fn |

### W1-A — events, collision unload, string, gameplay

- `game/cgameevent_createlinkevent.cpp` (860 B, 1 fn, 0.0%)
- `game/collision_octree_unload.cpp` (468 B, 1 fn, 30.5%)
- `game/conditionistrue_19chitbycreaturecausecfpc6cactorpc6cactorpcv.cpp` (372 B, 1 fn, 89.8%)
- `game/fn_8016062c.cpp` (464 B, 1 fn, 0.9%)
- `game/fn_80161c30.cpp` (320 B, 1 fn, 79.3%)
- `game/fn_80177690.cpp` (320 B, 1 fn, 98.1%)
- `game/fn_8019ed20.cpp` (148 B, 1 fn, 96.4%)
- `game/fn_801ab47c.cpp` (248 B, 1 fn, 95.0%)
- `game/player_interact_push.cpp` (288 B, 1 fn, 98.1%)
- `game/player_swim_turn.cpp` (192 B, 1 fn, 0.0%)
- `game/x_string_assign.cpp` (960 B, 3 fn, 0.0%)

### W1-B — enemies, HUD, text ctor, gameplay

- `game/collision_octree_part_info.cpp` (528 B, 1 fn, 0.0%)
- `game/enemies_cshark.cpp` (948 B, 18 fn, 7.6%)
- `game/fn_8015f474.cpp` (624 B, 1 fn, 0.6%)
- `game/fn_80197484.cpp` (196 B, 1 fn, 2.0%)
- `game/fn_8019b7d4.cpp` (104 B, 1 fn, 73.9%)
- `game/fn_801b4944.cpp` (132 B, 1 fn, 81.5%)
- `game/fn_801b49c8.cpp` (232 B, 1 fn, 96.6%)
- `game/hud_meter_ticks.cpp` (344 B, 1 fn, 86.4%)
- `game/player_attack_knockback.cpp` (168 B, 1 fn, 97.4%)
- `game/text_iterator_ctor.cpp` (120 B, 1 fn, 0.0%)
- `game/text_iterator_step.cpp` (296 B, 1 fn, 96.5%)

### W1-C — octree, engine actor list, player water

- `game/bosses_cnormalyabu2.cpp` (680 B, 1 fn, 0.0%)
- `game/collision_octree_load_face_lists.cpp` (516 B, 1 fn, 95.8%)
- `game/correctworldandheartcounters.cpp` (492 B, 1 fn, 0.8%)
- `game/engine_actor_list_clear_bridge.cpp` (948 B, 10 fn, 1.7%)
- `game/fn_801609dc.cpp` (396 B, 1 fn, 88.4%)
- `game/fn_80196a84.cpp` (140 B, 1 fn, 2.9%)
- `game/fn_801abaa0.cpp` (368 B, 1 fn, 93.3%)
- `game/fn_801b1c18.cpp` (248 B, 1 fn, 98.4%)
- `game/fn_801b2574.cpp` (200 B, 1 fn, 2.0%)
- `game/player_swim_stroke.cpp` (192 B, 1 fn, 92.9%)
- `game/player_water_dampening.cpp` (180 B, 1 fn, 96.9%)

### W1-D — actors, bosses, events, text cause

- `game/actor_class_name.cpp` (136 B, 2 fn, 0.0%)
- `game/bosses_cnormalyabu1.cpp` (336 B, 1 fn, 0.0%)
- `game/chudlinkevent_apply.cpp` (472 B, 1 fn, 0.0%)
- `game/fn_8019331c.cpp` (212 B, 1 fn, 53.9%)
- `game/fn_80196b10.cpp` (124 B, 1 fn, 95.8%)
- `game/fn_80197ab0.cpp` (184 B, 1 fn, 99.3%)
- `game/fn_8019d8d8.cpp` (316 B, 1 fn, 99.4%)
- `game/fn_8019e768.cpp` (156 B, 1 fn, 0.0%)
- `game/fn_8019ec60.cpp` (144 B, 1 fn, 94.3%)
- `game/player_attack_release.cpp` (284 B, 1 fn, 92.6%)
- `game/text_iterator_cause.cpp` (896 B, 1 fn, 0.0%)

### W1-E — platform/octree recovery, player, misc

- `game/astani_font_metrics.cpp` (200 B, 1 fn, 12.4%)
- `game/collision_octree_load_nodes.cpp` (964 B, 1 fn, 9.9%)
- `game/cspawnonlevelreloadlinkevent_apply.cpp` (408 B, 1 fn, 0.0%)
- `game/fn_80162cdc.cpp` (612 B, 1 fn, 0.7%)
- `game/fn_8017fd6c.cpp` (176 B, 1 fn, 96.7%)
- `game/fn_801985e4.cpp` (88 B, 1 fn, 90.9%)
- `game/fn_8019d450.cpp` (396 B, 1 fn, 90.1%)
- `game/player_actor_query.cpp` (168 B, 1 fn, 89.5%)
- `game/player_water_impact.cpp` (192 B, 1 fn, 3.2%)
- `game/setglobalfingertoselectedheartactor.cpp` (936 B, 1 fn, 0.4%)

## Subagent operating rules

Each agent gets one batch and a dedicated worktree so concurrent builds and
source edits cannot interfere with the active worker or each other.

1. Create the worktree from the launch commit and restore the retail input:
   `git worktree add /tmp/vexx-w1-a HEAD`, then link
   `orig/GJXP51/sys/main.dol` into it. Reuse `build/compilers`, `build/binutils`
   and `build/tools` from the main tree when configuring.
2. Only edit the assigned unit sources plus one evidence file. Do not edit
   `configure.py`, `splits.txt`, `build.ninja`, the dashboard, or commit.
3. Recover behavior from the retail disassembly and existing headers. Pure
   C++98 only: no inline assembly, register pins, or empty asm constraints.
4. Iterate with `python3 tools/fdiff.py game/<unit> --all` and per-function
   symbols for multi-function units. A unit is a candidate only when every
   function has identical instructions and no unexplained relocation diff.
5. `python3 tools/asmcheck.py game/<unit>` must report 0 asm instructions.
6. Do not build `main.dol` in the worktree; that is the integration step.
7. Report: unit, status (`matched` / `blocked`), instruction count, byte count,
   relocation result, exact source edits, and blocker evidence. Timebox each
   unit; stop after 3–5 failed RTL experiments and record the blocker.

## Integration gate (main agent)

1. Review each `matched` report and apply only the reviewed source changes to
   the main tree.
2. Flip those objects to `Object(Matching, ...)` in `configure.py` in one edit.
3. `ninja build/GJXP51/main.dol` and
   `sha1sum -c config/GJXP51/build.sha1`.
4. Run `python3 tools/generate_dashboard.py`; rerun the unit audit and confirm
   the new `complete_units` count.
5. Commit one evidence-backed batch, not per-unit noise.

## Follow-on waves

- **Wave 2:** the remaining ~51 near-match units outside the 54 (37 units at
  ≥90%, the rest 50–90%), plus the two relocation-only `Matching` candidates.
- **Wave 3:** 129 leaf units ≤128 B (13,952 B total); mostly constant/empty
  routines and four-byte `blr` leaves.
- **Wave 4:** the remaining 682 one-function units ≤1 KB (220,580 B), grouped
  by subsystem.
- **Wave 5:** the 41 aggregate suites >10 KB (1,784,324 B). These are not unit
  matches; they need function-level reconstruction and should be split or
  assigned by subsystem, not dropped into a unit-matching batch.

## Launch checklist

- [ ] `git log -1` and `git status` clean; note the launch commit.
- [ ] Regenerate `build/GJXP51/report.json` and refresh this manifest.
- [ ] Recompute the 54-unit queue (some may be promoted by the active worker).
- [ ] Create five worktrees and validate one unit build per worktree.
- [ ] Launch W1-A … W1-E with the rules above.
- [ ] Integrate only verified units; keep the DOL SHA-1 gate.
