# How many original files does a row of the file list hold? (2026-12-25)

Every source file that includes `x_debug.hpp` starts its constants with the same strings (`C:/Projects/NewTech/TNT/x_files/x_debug.hpp`, `OS HALTED in DebugHalt()`, `Filename not saved in release builds.`).
The game has **365** such blocks in `.rodata`. Two units belong to one original file only when their own constants lie behind the same block. Constants of another block that a unit reads are shared inline copies or
common constants (0x8025D470, 0x8027DFA0, 0x8026FFE0 are read by many units).

Files without the strings exist too: units that read no constants at all prove nothing. Such a file can also stand behind another one and look like its end. `x_stdio` and `x_time` lie behind the same block, but
`x_stdio` ends with its static initializers (`_GLOBAL_.I` and `_GLOBAL_.D`, 0x8013ABF8), so they are two files. A static initializer always ends a file: check that too.

## Rows that were wrong (corrected in `source_files.tsv`)

| Row | It is |
|---|---|
| `Microphone.cpp` | two files: `microphone` and `particle_glue` |
| `NavData.cpp` | two files: `nav_data` and `nav_link` |
| `SwooshRender.cpp` | two files: `static_mesh_resource` and `ribbon_batch` |
| `CollisionGeometry.cpp` | two files: `collision` alone; `collision_geometry` with `collision_geometry_parts` |

## Rows of up to four units that are confirmed

`GameConditionals`, `GameMaterial`, `ActorGrid`, `CollisionPart`, `Mesh`, `PlainTextFileParser`, `PredefinedLinkCauses`, `SnapshotEffectPS2`, `FallAwayGameAI`, `MotionBlurFullscreenEffectPS2`,
`PrismEdgedBlurFullscreenEffectPS2`, `RadialBlurFullscreenEffectPS2`. In `ShimmerEffectPS2`, `snapshot_effect` (0x800144D8) belongs to another file.

Not decided by this test: `VexxDeity`, `RingPickup`, `StarField`, `RenderOptimizer`, `UncompressedAnimation`, `Materials`, `LoadingScreen`, `E_SMem`.

## Joined with it

`GameConditionals` (three units), `GameMaterial` (two), `CollisionPart` (four) `ActorGrid` (two) `Mesh` (three), `FallAwayGameAI` (four), `SnapshotEffectPS2` (two), `CollisionGeometry` (two) `PlainTextFileParser` (two), `StarField` (four), `SkyColorSphere` (five), `VexxDeity` (four), `Materials` (two), `UncompressedAnimation` (two) `LoadingScreen` (four) `PredefinedLinkCauses` (two) `RingsGameReferee` (27) `Referee` (45), `FallAwayGameReferee` (24) `RingsGameAI` (two) `JinxedMiniGameAI` (two) `VexxAI` (31), `Sun` (8), `PowerBar` (10), `LetterBoxBars` (9), `ScreenSlash` (6), `AccentLight` (6), `HealthMeter` (15), `InventoryCounters` (20), `PlayerProxy` (10) `AstaniTranslatingText` (6) `GameHUD` (19), `GameCauses` (17) `TextIterator` (7) `PlayerAttack` (28), `CountdownDisplay` (19) `PlayerClimb` (28), `MemoryBucket` (11) `RenderOptimizer` (9) and `Morph` (15): all exact, no exception.

The three blur effects, six units with 25 functions: all exact, no exception.

## File names that differ only in upper and lower case

`mesh.cpp` became `Mesh.cpp`. The Mac's disk ignores case, but Git's default setting here does not, so a merge or a checkout across that commit stops with
"untracked working tree files would be overwritten" and changes nothing. First check that the file on disk equals the committed one
(`git hash-object` against `git rev-parse main:<path>`), then run the merge once with `git -c core.ignorecase=true merge --ff-only <branch>`.
18 of the 146 rows with the action `rename` have the same kind of name.

## Rows of the list that the blocks correct

- `RenderOptimizer`: **one** file (corrected on 2026-12-25). `render_optimizer` reads no constants, and the block at 0x80269BB8 belongs to `screen_flash`. A block counts only for the functions that read it.
- `E_SMem`: two blocks without a reader (0x802587C0, 0x80258810) lie before the block of `smem`, so `accum_timer`, `INPUTQ` and `smem` are most likely three files.
- `RingPickup`: its functions have no block of their own. They lie between functions of `CRingsGameReferee`, and the static initializer `fn_801A05EC` calls `fn_8019FF84` of that
  class, so the file goes up to 0x801A0618 and has about 25 of our units. Done: `RingsGameReferee.cpp`; the row `RingPickup` is gone from the list.
- A block without a reader is evidence too: it proves that a file stands there (`StarField`, `UncompressedAnimation`).
- `VexxAI`: the file goes from `CBaseVexxAI::Update` (0x8019A564) to its static initializer (0x8019BFF8-0x8019C024). All its constants lie behind the header strings at 0x8027D470.
