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
