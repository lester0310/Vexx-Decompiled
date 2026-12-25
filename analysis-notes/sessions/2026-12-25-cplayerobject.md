# Step 5a, round 2: `CPlayerObject` and two hard files (2026-12-25)

Approved by the owner. Continues [`2026-12-25-cactor-trial.md`](2026-12-25-cactor-trial.md). Creatures, camera, level, the other `CActor` files and steps 5b, 6 and 7 are not part of it.

## Result

| What | Files | Result |
|---|---|---|
| Player files with a `CPlayerObject` of their own | 74 (72 new, 2 from the trial) | 58 converted and exact, 16 back in their old form |
| Hard files with a large header of their own: `region`, `portal` | 2 | both converted, every instruction as before |

The 58 player files went from 7,813 to 4,817 lines. 78 units with 331 functions use the shared classes now. No function was lost, no score changed, no new exception or flag.
The two `engine_audio_*` units also have a small `CPlayerObject`, in a header about sound; they belong to the audio classes and were left alone.
After the change in `tools/wibo` (trial) all 2,461 objects were compiled again; none was older than the wrapper.

## The class

`src/game/player.hpp` (written by a script from the evidence, now edited by hand): 14,464 bytes, about 200 functions, 38 overrides from the method table at 0x802B4220, 109 functions of modes and bones.

- **140 parameters have the names of the developers**, from the property table at 0x8027B5E0: `fMaxHVelocityRun`, `fWallJumpInitialYVelocity`, `fGlidingMaxPitch`. They are in `CPlayerParameters` at 656. Several earlier names were wrong
  (`m_suitPitchRate` is `fPowerupUnderwaterPitchBlend`, `m_breakLimit` is `fBreakValue`).
- About 80 more members are named after the functions that use them. 134 members have no name yet: no evidence, or the earlier versions did not agree (offset 2836 was "in water", "has claws" and "right hand holds").
- `CActor` slot 92 is `CameraTrackingPosition` (the PS2 name of the override in the player). `CLevel` got its 13 virtual functions from the table at 0x802A83C0, and `CJinxedLevel` and `CJinxedCamera` are classes of their own.
- `CRegion`: `r_nk` and `r_np` are the nudge kind and nudge power; they go to `HandleNudge`. They were called rank and rank power.
- `JinxCanStandHere`, `GrabCliff` and `KeepOnPoleWhileClimbingIt` get one number more from their callers than the PS2 signature has. The GameCube version may have another parameter there.

## The hard files

- `region` (33 functions, one with 9,076 bytes): three compile rounds. Needed the test functions in the exact old form (a test inside a test).
- `portal` (71 functions, 23,232 bytes, 25 of them still open): the machine code is the same byte for byte, also in the open functions. `CPortal` is a real class with constructor, destructor and overrides on top of the shared `CActor`.
- `actor_collision_response` was not tried. It defines the constructor and the destructor of `CActor`, so the shared class needs the real types of its members first (`x_std::string` and lists with constructors). This is the hardest case that is left.

## The 16 files that went back

Their old form is unchanged. A half-converted version compiled or nearly compiled for most of them.

| Reason | Files |
|---|---|
| Compiles, but the stack or some registers differ; the form was not found yet | `fn_8016b124`, `fn_801706d0`, `fn_8016527c`, `fn_8017da74`, `fn_8019c594`, `player_glide_movement`, `fn_8016ec40`, `handlefootspherecollision_*` (2 of 737) |
| Needs another shared class first (lists of actors, camera, animator, wall climber, text messages, referee) | `fn_8017e934`, `fn_8019fbc0`, `fn_801bb990`, `player_claw_spin`, `player_cliff_detection`, `player_portal_cross`, `player_suit_transform`, `setup_13cplayerobjectfv` |

## How it was done

The compiler's debug output (`-gstabs -S`) gives the exact offset of every member of every structure in a file. A script used this to replace the members by offset, turned the methods of the old structures into small helper functions, and turned
`Name__13CPlayerObjectF...(self, x)` into `self->Name(x)`. 29 files were exact without any work by hand, 27 more after small corrections. The script is not in the repository; it knows only the forms of these files.

Traps, in addition to the ones of the trial:
- A helper must stand before its first use, or the compiler does not expand it.
- In a method of a class, a member function hides a structure of the same name (`Color` of `CActor`): write `::Color`.
- Never declare a function with the assembler name of a class operator (`__dl__19CGameClassAllocatorPv`) when the class is known: the compiler takes it for an operator. Call `CGameClassAllocator::operator delete`.

## New estimate

| Part | Units | Notes |
|---|---|---|
| Player: files with a class that went back | 16 | one by one |
| Player: files **without any class**, only `void*` and raw offsets | about 300 | small (45 lines in the middle), about 2,460 raw offsets. Not counted before. The fields are known now, so this is mechanical, but each needs rewriting |
| `CActor`: files with their own version | 109, and the files behind shared headers | fewer than before, because the player files are done |
| Creatures | about 105 | one header; all change together |
| Camera, level, collision, resources | about 100 to 150 | overlaps with the rows above |

The 300 player files hold most of the raw offsets that a port would break on, so they are the best next step.

## The small player files without any class

These use `player.hpp` in place of `void*` and raw offsets. 286 files in this group (two `enemies_*` files are not counted).

| Batch | Files | State |
|---|---|---|
| 1 | 95 | landed (ff458976) |
| 2 | 42 | landed with this note. 9 of them still have some casts to `char*`, for places with no known member yet |
| Left | 149 | old form unchanged. Most did not compile after the script, some compile with other registers or stack |

Batch 2 also changed shared headers: `SetAnimationMultiplier` of `CActor` takes a second `int` that it ignores, `CJinxedCamera` has its virtual functions 98-115, and `MiniGame::CMiniGameReferee` is new (functions 98-108).
Both lists come from the method tables 0x802B9C28 and 0x802B68B8. `minigame_ai_class.hpp` has its own `CMiniGameReferee` with members and without these functions: join the two when a file needs both.

Files left:

`cplayerobject_moveactivehandclimbing`, `cplayerobject_orientplayeroncliff`, `fn_80167840`, `fn_80167990`, `fn_8016b604`, `fn_8016b6c0`, `fn_8016bfb4`, `fn_8016c218`,
`fn_8016c84c`, `fn_8016c970`, `fn_8016cabc`, `fn_8016cd20`, `fn_8016cfd8`, `fn_8016d41c`, `fn_8016d55c`, `fn_8016d960`, `fn_8016dd68`, `fn_8016f340`, `fn_8016f5fc`, `fn_8016f868`,
`fn_8017019c`, `fn_801704b4`, `fn_801710f0`, `fn_801715cc`, `fn_801716a4`, `fn_80171cb0`, `fn_801723ec`, `fn_801744cc`, `fn_801746a0`, `fn_80175520`, `fn_80175a7c`, `fn_80175bfc`,
`fn_80176224`, `fn_80176ff4`, `fn_80177104`, `fn_80177690`, `fn_80179684`, `fn_80179810`, `fn_80179a58`, `fn_8017a2ec`, `fn_8017ad40`, `fn_8017c5cc`, `fn_8017c76c`, `fn_8017dfc0`,
`fn_8017e100`, `fn_8017e210`, `fn_8017e384`, `fn_8017e50c`, `fn_8017e854`, `fn_8017f180`, `fn_8017ff0c`, `fn_80188da8`, `fn_80189048`, `fn_80189190`, `fn_801895c8`, `fn_8018a40c`,
`fn_8018afb4`, `fn_8018b1a8`, `fn_8018c828`, `fn_8018ca1c`, `fn_8018d5ec`, `fn_8018f064`, `fn_8018f14c`, `fn_8018f2d0`, `fn_8018f658`, `fn_801931e4`, `fn_801931f0`, `fn_801931fc`,
`fn_801932a4`, `fn_80193ad4`, `fn_80194550`, `fn_80194f38`, `fn_801956ec`, `fn_801965b8`, `fn_80196a84`, `fn_80196b10`, `fn_80196b8c`, `fn_80196d60`, `fn_80196e78`, `fn_80196edc`,
`fn_80196f14`, `fn_80197078`, `fn_80197484`, `fn_80197574`, `fn_80197ab0`, `fn_80197c18`, `fn_80197cd8`, `fn_80197d78`, `fn_80197e38`, `fn_80197e70`, `fn_80197f6c`, `fn_8019826c`,
`fn_80198314`, `fn_801983f4`, `fn_8019845c`, `fn_80198900`, `fn_80198970`, `fn_801989e0`, `fn_80198f18`, `fn_80199054`, `fn_801992fc`, `fn_8019945c`, `fn_801994e8`, `fn_801995ac`,
`fn_8019a564`, `performance`, `player_air_scale`, `player_attack_air`, `player_attack_end`, `player_attack_release`, `player_camera_check`, `player_carry_pickup`,
`player_carry_release`, `player_carry_throw_angle`, `player_carry_walk`, `player_carry_weight`, `player_cliff_climb_up`, `player_cliff_recovery`, `player_cliff_swing`,
`player_climb_update`, `player_damage_burn`, `player_damage_electric`, `player_damage_flinch`, `player_damage_hazard`, `player_death_trigger`, `player_glide_landing`,
`player_glide_roll`, `player_glide_turning`, `player_health_drain`, `player_health_heal`, `player_heart_absorb`, `player_interact_switch`, `player_invuln_timer`,
`player_jump_transitions`, `player_ledge_grab`, `player_ledge_hop`, `player_portal_check`, `player_portal_enter`, `player_pound_impact`, `player_region_exit`,
`player_respawn_point`, `player_spin_cutoff`, `player_suit_revert`, `player_swim_boost`, `player_swim_dive`, `player_swim_input`, `player_swim_paddle`, `player_water_exit`,
`player_water_submerge`
