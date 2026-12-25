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

Seven of them are converted now (with the method names from the mode tables and the forms listed at the end of this note): `fn_8016b124`, `fn_801706d0`, `fn_8016527c`, `fn_8017da74`, `fn_8019c594`, `player_glide_movement`, `fn_8016ec40`.

| Reason | Files |
|---|---|
| 2 of 737 instructions differ (the order of two moves before a call) | `handlefootspherecollision_*` |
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
| 3 | 100 | landed. Most were rewritten by hand: the method names from the mode tables gave the real signatures |
| 4 | 28 | landed: 10 bone functions with the real `matrix4` (`paired_matrix.hpp`), and 18 files by hand |
| Back | 21 | see below |

Batch 2 also changed shared headers: `SetAnimationMultiplier` of `CActor` takes a second `int` that it ignores, `CJinxedCamera` has its virtual functions 98-115, and `MiniGame::CMiniGameReferee` is new (functions 98-108).
Both lists come from the method tables 0x802B9C28 and 0x802B68B8. `minigame_ai_class.hpp` has its own `CMiniGameReferee` with members and without these functions: join the two when a file needs both.

### The 21 files that went back

Their old form is unchanged. Each had at least one honest try.

| Reason | Files |
|---|---|
| A few instructions or the stack differ | `fn_8016cd20` (5 of 174), `fn_8016d41c` (8 of 80), `fn_801965b8` (2 of 34), `fn_80176ff4` (6 of 68), `fn_80179a58` (4 of 148), `player_invuln_timer` (stack), `player_glide_turning` (1 instruction), `fn_8016f340`, `fn_8017e210`, `fn_8017e384`, `fn_8017f180`, `fn_801744cc`, `fn_80179684` |
| 75 of 1,111 differ, all in the inline inverse of a matrix | `player_interact_switch` (head tracking) |
| Needs classes that are not shared yet (mini game opponent, climber probes, performance stream, destructor of the player) | `fn_8019a564`, `player_climb_update`, `performance`, `fn_80167840` |
| Large, with their own actor classes | `fn_8018a40c`, `player_ledge_grab`, `player_respawn_point` |

### Forms that decided a match

- **The natural form is usually the right one.** `unknown14316 = unknown14316 + (unknown14304 - unknown14316) * rate;` is the whole function that was 25 lines of single loads.
- A store that retail does before the load of a constant: store through a reference (`float& step = self->m_yawStep; step = angle;`). A store to a member lets the compiler move the load up.
- A copy of a returned vector with direct stack offsets: hand it to an inline function that takes the vector **by value**.
- `SetMode(NextMode())` in one line, not with a local variable: retail reads the method table before the call in the argument.
- `verify_unit.py` reports 1580 of 1581 for `fn_8018d5ec`, before and after this change: the splitter shows one address as a number there. The report and the image are exact.
