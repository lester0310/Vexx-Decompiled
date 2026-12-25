# Review list: is there a way around each exception?

The project owner asked on 2026-12-24 for a second look at every exception, by the Fable model: is there really no form without it?
Rules: `AGENTS.md` (Invariants) and `docs/asm-exceptions.md`. The "without" numbers were measured again on 2026-12-24 by removing only the guess
(`tools/match/check.py`: instructions that differ / instructions of the function).

**How to review one:** read its notes, remove the guess, look at what differs, and look for one real cause that explains the trace. New levers since most
of these were approved: see the last rows of the playbook, and the three checks `check.py`, `branches.py`, `constants.py`. If an exact form without the guess
is found, pass all gates, then remove the entry from `AGENTS.md` and the comment in the source. If not, add what was tried to the notes.

## A. Guesses in game code (review these first)

| Unit and function | What was added | Without it | Notes | Remarks |
|---|---|---|---|---|
| `snapshot_filter_reset` `fn_801F43CC` | value `level` that nothing reads | 7/11 | `units/enemies_minigame_ai_camera` | smallest one, good start |
| `countdown_slide_update` `fn_801E6E58` | value `part` that nothing reads | code exact; the constants 0 and 1 are in the wrong order (`verify_unit.py`: 43/54) | `units/enemies_wallclimber_dialog_countdown` | only the order of two constants depends on it |
| `enemies_creature_contact` `fn_801C9D88` | unused vector, 16 bytes of stack | 10/90 | `units/enemies_cghost` | few forms recorded |
| `player_claw_slash` `fn_80180660` | value `phase` in case 85 | 8/524 | `units/player_claw_slash` | many forms recorded |
| `enemies_creature_update` `fn_801C4A18` | unused array, 96 bytes of stack | 18/667 | `units/enemies_csnuffle` | **weak record**: does not list what was tried. A temporary of a class of 92 to 96 bytes, or several vectors, is likely |
| `player_respawn_point` `fn_80187A78` | unused collision record, 104 bytes | 20/495 | `units/player_respawn_point` | about 650 forms recorded |
| `light_manager` `fn_800DE324` | counter `pairs` that nothing reads | 20/1425 | `units/light_manager` | |
| `skeleton_stream` `fn_800F94A4` | loop in `skipAny` that never runs | 14/171 | `units/skeleton_stream` | |
| `swoosh` `fn_800A8834` | block that moves an iterator nobody reads | 33/136 | `units/swoosh` | not tested there: `useHotpoint` as `const` member |
| `HandleFootSphereCollision` | block behind `MATCHING_BUILD` | registers and stack offsets of 737 | `units/handlefootspherecollision_13cplayerobjectfrc10ccollisionf` | largest stand-in |
| `GC_Input` `fn_80006DD4` | empty call `ReportPadError` | 13/72 | `units/gc_input` | an unread local is exact too |
| `GC_VRAM` `fn_8000CB58` | two `do { } while (0)` blocks | 8/261 (without the first only: 8, without the second only: 9) | `units/gc_vram` | macros in the original are likely |
| `particle` | two separate inline copies in `.stripped` | constants of the stripped copies are missing | `units/particle` | `DiffersFromOne` is a guess |
| `GC_Engine` | two stand-in functions in `.stripped` | constants of the stripped code are missing | `units/gc_engine` | bodies are guesses; only constants are known |

The three stack exceptions already use `-mps-float`, so its larger frame does not explain them (checked 2026-12-24).

## B. Requests that are not decided (nothing of this is in the source, except the last one)

| Unit and function | Request | Notes |
|---|---|---|
| `actor_hierarchy_behavior_suite`: `Scale`, `Move`, `MoveWithoutStepping`, `MoveWithStepping` | an empty loop at the start. Four related functions with the same trace: look for one shared real cause first | `units/actor_hierarchy_behavior_suite` |
| `scene_level_management_suite` `fn_8004F94C`, `game_controllers_front` `fn_800445E0`, `CLevel::Render` | unused stack arrays of 5, 32 and 880 bytes; levers not reviewed yet | `units/scene_level_management_suite`, `units/save_files_front` |
| `actor_grid_and_links` | three strings that no code uses | `units/actor_grid_and_links` |
| `world_effects_front` `fn_801FD0C8` | already in the source: `IsNewStage` is asked although `count` is 0, so it is always true. Ordinary code, but redundant. Without it 48/1934 | `units/world_effects_front` |

Not an exception, but worth a look: `material_manager` puts one constructor under `#pragma interface "render_target_texture"`, so that no separate copy is written. Other units use
`#pragma interface` too; only the name in the quotes is invented.

Strings that no code reads (`lbl_...[] = "Blocking on an async load..."` in many units, `"WARNING: %s"` in `platform_messages`, an empty string in `post_effect_link_events`): their bytes are in retail,
only the removed code that used them is unknown. They run nothing, and a port can drop them.

`fn_8018f87c` cannot be complete alone: its object always contains the static initializers of `fn_8019961c` and `fn_80199648`. Join the units up to 0x80199674 first. Removing the copies with `symfix.py`
would be a new kind of exception, for the project owner to decide.

## C. Assembly

| Code | Question for the review |
|---|---|
| `sdk_thp_dec`: `fn_8021F4EC`, `fn_8021FB68`, `fn_80220210` (415, 426, 426 instructions) | The owner already asked for a double check: mostly ordinary integer code. Checklist: `units/sdk_thp_dec/2026-12-23-huffman-asm-review.md` |
| `sdk_axfx_reverb` `fn_8015025C` (237) | Is every sign in the table really impossible for CodeWarrior? |
| `sdk_os_context` `fn_80032084`, `fn_8003208C`, `fn_80032254` | very small; evidence is only the missing frame |
| `enemies_world_combat_tail`: four skinning functions | approved on 2026-12-24 (paired-single code). SN's built-ins were measured only for `fn_80203244` (best 61/165, with asm 0): try them for `fn_802034D8` and `fn_802038C4` too. Two inferred choices: no block names `"memory"`, the last one in `fn_802038C4` omits `r19` |
| `skeleton` `fn_800F5454` (150 of 1749) | approved on 2026-12-24: matrix product, built-ins leave 367 different. Check the claim that `r0` and memory need not be named |
| `x_math` square roots, `x_MemoryInit` trap, `fn_8021929C`, `fn_802192F0` | built-ins were tried first, see `docs/asm-exceptions.md`; low priority. `fn_8021929C` has no unit note |
| other SDK rows, `sn_debugger_stub`, `sn_runtime_helpers` | privileged, cache or paired-single instructions; low priority |

## D. Compilers and flags

| Exception | Evidence | Priority |
|---|---|---|
| `GC_Engine` with `-finline-functions` | order of the small functions after the static initializer | medium |
| `sdk_mtx`, `sdk_thp_dec` with GC/1.2.5 | `mtlr r0` between the register loads | low |
| `sn_heap_grow` with `-G8`, `sn_va_arg` with CodeWarrior | `@sda21`; exact only with it | low |
| SDK units with GC/1.2.5n; libm and libgcc with the older SN compiler | prologue form; whole libraries exact with one compiler | low |

## State of the records

Every exception has an entry in `AGENTS.md` or `docs/asm-exceptions.md`. Gaps found on 2026-12-24: the tests for `enemies_creature_update` are not written down,
those for `enemies_creature_contact` are short, and several notes do not mention a port (the entry in `AGENTS.md` does).

- `sn_console_write`: `-G8` for SN library code (same kind as `sn_heap_grow`), approved by delegation on 2026-12-24. Only this flag gives the `@sda21` access of `lbl_8031FE40`.

## Added on 2026-12-24, 19:10: requests from the last round, not in the source (part B)

- `pre_cache_manager` (`fn_80054B40`, `fn_80054BF4`, `fn_80054CA8`, 10 different each): `memoryUsed[type] += MemoryNow();` with an inline function that returns 0 makes the unit 22 of 22, constants and
  branch targets included. The game prints "Memory Used in PreCache" but nothing in the unit adds to that value, so something like it was there. Name and expression are guesses. Playbook search and earlier approvals: still to do.
- `actor_collision_response` `Update__6CActorFf` (24 of 1599 different): `isTurned = 1;` at the end of the turn block, which nothing reads, gives 11. Same kind as `player_claw_slash`. Not enough alone:
  the passenger loop has 339 instructions for `loop.c`, and retail's form needs 341.
- `shimmer_effect_draw`: a dead `else began = 0;` after `renderDeferred(...)` gives 5 (`fn_801F3A50`, from 84) and 29 (`fn_801F3208`, from 99). Shows where the original had more code; not a solution.

In the source and worth a check: `PushRecord` in `actor_collision_response` (`Update`). Its last float is INFERRED and never used: retail reserves 16 bytes for a vector of 12. Without it about 210 instructions differ.
`debug_channels`: the 18 channels named `unknownN` are inferred from the addresses of the seven known ones; no code uses them.

## Fable review, 2026-12-24 night (first part)

What "measured" means below: compiled in this session with `tools/search/variants.py`. "Records only" means I read the notes and the source and did not compile.

General result: a trace that has no instructions (a register kept over a call, stack that nothing writes, a constant that comes first, a block boundary that is gone) can
only come from source that also leaves no instructions. So every exact form contains a statement without effect, and the question is only which statement is the most
likely one. None of the entries below has a form without such a statement.

| Entry | Answer | Basis |
|---|---|---|
| `snapshot_filter_reset` `fn_801F43CC` | No form without it. Retail saves `r30` and `r31` (`stmw r30`) and keeps `self` in `r30` over the only call. A value that lives over a call and is never read must have had a reader that was removed after register allocation: a test with an empty body. The guess (the choice of `fn_801F4508`) is the likely one. Keep. | measured before (7/11 without), mechanism checked in the allocator dump of another unit: a block-local value over a call gets `r30` |
| `countdown_slide_update` `fn_801E6E58` | No form without it. Measured: constants are written per function in the order of first use (test file with three functions), so 0.0 was used before the 1.0 of case 1. `case 0: break;` alone is exact in code, with the constants 1, 0. Swapping the stores in cases 1 and 2 gives 2 different, in all three cases 4, time first 4. The unit's `.rodata` starts right after the strings of `x_debug.hpp` ("Filename not saved in release builds."), so a debug check with 0.0 in case 0 is likely. Keep. | measured, 7 forms |
| `swoosh` `fn_800A8834` | Keep. The cause (a block boundary after `++next` at the time of `gcse`) is proven in the unit notes. A `const` member cannot make a block boundary, so that untested idea is closed without a test. The body of the guess mirrors `next = it; ++next;` for the second list, which is what a left-over `otherNext` would look like. | records only |
| `enemies_creature_contact`, `enemies_creature_update`, `player_respawn_point` (stack) | Keep, and the type stays a guess. New fact from `fn_8004F94C` this night: a local of a class with an empty user destructor or copy constructor reserves stack and leaves no instructions, while a class with only a constructor, plain arrays of other sizes and unused values do not. So each hole is probably a real object whose constructor and destructor are empty in the release build. 96 bytes is 8 vectors of 12; not tested. | records only |
| `GC_VRAM` `fn_8000CB58` | Keep. About 20,000 forms are recorded; the notes name the exact need (a fourth reference of `colors` that is gone after allocation). I have no new lever. | records only |
| `light_manager`, `skeleton_stream`, `player_claw_slash`, `HandleFootSphereCollision`, `GC_Input`, `particle`, `GC_Engine` | Not reviewed yet in this part. | - |

### Part B and the requests of 19:10

- `pre_cache_manager` (three loaders, 10 of 45 each). Measured 11 more natural forms (dead load, unread local, `if (this)`, reference to `this`, `x = x + 1`, self-assignment of
  `memoryUsed`, a `bool ok`, a reference to `level`, pointer forms of the counter): all 10, the `bool` 14. Allocator dump: `this` has 6 references over 33 instructions (priority 0.364),
  `file` 4 over 19 (0.421); retail needs `this` first, so 7 references. Only a value from an inline function that is added to a member of `this` gives the seventh reference; even
  `memoryUsed[k] = memoryUsed[k];` does not. The PS2 function copies the returned string once more (`__ct__Q25x_std6string` from a temporary) but has no other call.
  **Recommendation: approve** `memoryUsed[type] += MemoryNow();` with `inline int MemoryNow() { return 0; }` in the three loaders (unit 22 of 22). Same kind as `light_manager` (`pairs`). The printout
  "Memory Used in PreCache" shows that the game had such a sum. A port can drop it.
- `actor_hierarchy_behavior_suite`, the four functions with a trace at the start. New fact: at the same place the PS2 functions (`Scale`, `Move`) have a guarded first-time
  initialization of the static `_RecursionCount` (`lb guard; bne; sw zero; sb 1`). GameCube has no guard there, so the two builds differ in what the declaration expands to,
  probably a macro. Measured on `Scale`: `static int _RecursionCount = 0;`, `= int()`, `= start` (a `const int`), a block around the test, `>= 6`: all still 4. So the initializer is not the trace.
  The loop stays a guess. **Recommendation:** approve `for (int k = 0; k < 0; ++k) { }` for `Scale` and `Move` only (both exact with it); leave the other two open, they have other differences.
- `scene_level_management_suite` `fn_8004F94C` (frame 40 instead of 32): exact with a local of a class that has an empty destructor (see above); a plain `char[5]` is not needed. The PS2 function declares a
  `CActorTree::CConstDeepIterator`, but giving our iterator a destructor breaks four or five exact functions. Open: which class. No recommendation yet.
- `CLevel::Render` (880 bytes): with the array declared before the iterator 1 of 194 is left (a dead store `stw r31,888(r1)` that our `flow` removes). `View` is 440 bytes, so two views
  fit. Not solved; no recommendation yet.
- `game_controllers_front` `fn_800445E0`: three instructions, a frame of 40 and nothing else. Same kind as the stack holes above. **Recommendation:** approve `char unused[32];` (kind approved for `enemies_creature_update`), or leave it open; it is 12 bytes of code.
- `scene_post_processing_sounds_suite` `fn_8007DE70` (not an exception; 36 of 198). Scheduler dump of the best known form (inline `Init()`): the load of 0.03 depends on every store before it, also on the store of
  the vtable pointer, because constants of an inlined body are not marked unchanging. Retail issues the vtable store after that load, so in the original instruction stream the vtable store came after the load.
  In this compiler only the initializer of a base class runs before the vtable store. Measured: members in a second base class 31 (199 instructions; the stores go through a pointer `this + 36`),
  a class in between 35 (201; its own vtable store stays, because `flow` removes a dead store only when the next store follows directly). Not solved.

### Second part (same night)

| Entry | Answer | Basis |
|---|---|---|
| `GC_Input` `fn_80006DD4` | Keep. An empty inline debug report in an `else if` is ordinary release code; nothing more natural exists for a removed call. | records and source |
| `skeleton_stream` `fn_800F94A4` | Keep, and it hardly counts as a guess: `skipAny` is correct general code (whole bytes, then the rest). | records and source |
| `light_manager`, `player_claw_slash` | Keep. Same forced kind (a value that nothing reads); many forms are recorded and I have no new lever. | records only |
| `HandleFootSphereCollision`, `particle`, `GC_Engine` | Keep. For the two `.stripped` cases the constants are in retail and their code is not, so no source without removed code can own them. | records only |

### Third part: requests from the Fable night (none is in the source)

| Function | What matches | Evidence | Recommendation |
|---|---|---|---|
| `scene_level_management_suite` `fn_8004F94C` (6 of 46) | After the list loop: `return;` followed by the actor-tree walk of the PS2 function (`for (DeepIterator it(...); it.HasMore(); ++it) { HandleEvent(3 ...); HandleEvent(4 ...); }`). 0 of 46. | PS2 `TriggerClockEvents` is exactly this walk; only the `return` in front of it is inferred. The 8 bytes of stack are its iterator. Replaces the earlier request for `char[5]`. | **Approve** (kind: block that never runs, as `HandleFootSphereCollision`). Best supported of all requests. |
| `scene_level_management_suite` `fn_8004AEA4` (1 of 251) | `actor = 0;` (or `actor = *it;`) after the early `InsertByOrder` in the `then` branch. | The compiler marks a call that is followed by a label; retail's merged calls need that mark on the early path, so a statement stood there. What it was is a guess. | Approve if the owner accepts one more value that nothing reads; else leave open. |
| `actor_collision_response` `Update__6CActorFf` (13 of 1599, was 24) | An empty `do { } while (0);` (or an empty `for`) at the end of the turn block. | gcse needs a separate block after `if (isFree) SetCollides(1);`; two labels stay apart only with an instruction or loop note between. | Same kind as `GC_VRAM`. Approve or leave open; the other 11 were solved with real code. |
| `particle_container` `SpawnParticle` (4 of 245) | Nothing exact. `flags`, `matrix`, `vars` have equal priority; retail needs a third reference of `matrix` that leaves no instruction. | allocator dump | Leave open. |
| `CLevel::Render` (19 of 194) | `char unused[880]` before the iterator leaves 1 (a dead store that our `flow` deletes). 880 is two `View` objects. Untested idea: PS2-style code after a `return`, as in `fn_8004F94C`. | allocator and flow dumps | Leave open; try the `fn_8004F94C` lever first. |

In the source and for the owner to confirm or revert (pure C++, every statement runs, lint passes):

- `pad_opponent_choice` `fn_801EF838`: `IntList::Iterator last(list.end()); near = last.p; int* end = near; for (near = list.begin(); ...)`. The end of the list passes through the loop variable. It is the only form of about 25 that
  keeps retail's `lwz r0; mr r4,r0`. Contrived, but not dead code. Revert commit `e5035eb1`'s source change to undo (the unit then goes back to NonMatching).
- `actor_collision_response` `fn_800C13C0` and `actor_hierarchy_behavior_suite` `fn_800C2B9C`: one variable `factor` holds the material's friction and later the actor's. Ordinary reuse of a variable.

### Decisions of 2026-12-25

The project owner approved three requests: `fn_8004F94C` (the PS2 loop after a `return`), the three loaders of `pre_cache_manager` (`MemoryNow`) and `fn_800445E0` (`unused[32]`). They are in the source and in `AGENTS.md`.
Without them the results are 6 of 46, 10 of 45 (each) and 2 of 3 different. Not decided: the empty loops of `Scale` and `Move`, `fn_8004AEA4`, the empty `do { } while (0)` of `Update__6CActorFf`, and the form of `fn_801EF838` in `pad_opponent_choice`.
