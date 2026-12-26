# Shared level class (2026-12-25)

Second group of the second round of step 5a, after the [collision classes](2026-12-25-collision-classes.md). Approved by the project owner.

## Result

`level.hpp` has the one `CLevel` (864 bytes): all fields to 860, the 14 virtual functions, and the functions that other files call. Before, 37 files declared their own form, in 34 versions.
Landed in three batches: the 387 files of `actor.hpp`; 77 other files; the level's own files (`scene_level_management_suite`, `level_tail`, `level_fragments_suite`, `jinxed_level`, `actor_grid_and_links`).
`fog.hpp` has the shared `CFog`. `vector3_fields.hpp` is for files that need a vector only as a field.

## What the comparison found

- **The link events took a collision for a camera.** `CLevel` 436 is the collision that is handled now. Its "position" is the touch point, its "listener" the material types (it goes into `CSounds::SetMaterialType`),
  its two targets are the target and the source. Corrected in `link_events_front` and `scene_particles_link_events_suite`.
- The bytes 844 to 854 have their names from the functions that set them: updated, reload pending, allows others to update, dead, is portal target (848), standby pending (850), rendered (851), just moved off standby (852).
  Two files had other names for 848, 850 and 851. The offsets were checked in the retail code.
- 408 is the actor of the world geometry. The pre-cache file called it a loading screen, the level's own file "collision".
- 472 holds six numbers and a vector that machines set.

## Names

`PrepareForPlayerEntry` (0x80050620, 0x801581B0) and `Print` (0x8005062C) from the slots of the method tables. Slot 8 (0x80052638, 0x80157B64) does not exist in the PS2 build and keeps its address.

**Corrected on the same day** (`rename.py --correct` handles names with `::` now): 0x80050B18 `SetCamera`, 0x80050624 `Flags`, 0x80052630 `SetState`, and new names for 0x80050BD4 `RemoveMicrophone`, 0x800524F0 `WasJustLoaded` and
0x80052574 `ResourcesHaveBeenLoaded`. Still doubtful: 0x800525A8 `CGame::StartThreadedLevelLoad` is probably `UpdateIncrementalLoad__6CLevelFf` (place in the PS2 order, and its caller passes a level and seconds), but 0x80050F90 has that name now
and needs another one first. Older text: Doubtful names that `rename.py` cannot correct yet, because they have `::`: 0x80050B18 `CLevel::AddMicrophone` (the callers pass a camera; the note in `level_tail` says SetCamera),
0x80052630 `view::SetMatrixLocked` (it stands between functions of `CLevel` and sets `m_properties.m_state`), and 0x80050624 `FollowBehavior__13CJinxedCameraCFv` (it returns the flags of the level).

## Not done

- `LevelObject` in `scene_level_management_suite` stays: the constructor and the destructor see the managers as owned objects, the shared class has plain pointers.
- The method table is not made from the source yet, because the functions of the level are still written with `extern "C"`.
- Five small forms with other names stay: `Level` in `creature.hpp` (75 files), `AiLevel`, `SpriteLevel`, `ListeningLevel` and `LevelView`. They belong to the creature and mini game classes.
- Several fields of `CJinxedLevel` (864 to 980) are only in `jinxed_level.cpp`. The shared form in `actor.hpp` has the two actor lists and the referee.

## Levers

- `Pointer(level->m_focus[i])` through an inline function that takes a reference gives another order of the address calculation. `reinterpret_cast<ActorPtr*>(level->m_focus)[i]` is exact.
- `list.first[index] = x` gives `stwx r0,index,base`; the same through `operator[]` gives `stwx r0,base,index`.

## Open functions

`UpdateRegularActors` (99.58%) and `CLevel::Render` (99.37%) use the shared class now. Their scores did not change; no separate search was made.
