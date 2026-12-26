# Method tables and names (from 2026-12-26 10:50)

The project owner is out and told this session to follow the coordinating session. Its split: this session takes the method tables, then names, then `SampleManager`, `x_memory`, `x_bitmap` with `x_init`
(the last two only after the coordinating session has landed there). It works on `.data` in front of the table block, the SDK texts, and `.bss`. No push. New kinds of exception wait for the owner. Stop at 80% of the weekly limit.

## Done

| Commit | What |
|---|---|
| 04d5e30f | 12 names of `CFreeFollowCameraBehavior` and `CSounds` |
| adca3c11, e564a254 | Tables of the three blur effects, the water warp, the snapshot effect and `RingsGameAI` (3). The names of `CRingsGameAI`, `CRumbleGameAI` and the three copies of `CTakeAwayUserControlAI` were mixed up; corrected. `rename.py --retract` |
| 803b8b3b | `Backdrop` and `HUD` on the shared `CActor`, own tables |
| f718d680 | 115 names from the slots of the method tables |
| b3e5e82a | `portal_renderer`: two tables, names one slot off corrected |
| 24a50c55 | `static_mesh_resource`: two tables, eight names |

## Open tables, with what each needs

- `WaterMeshResource` (0x802D1D80, 0x802D1F38), `WaterMeshBaseResource` (0x802D2D90, 0x802D2F48): on the real `CMesh` of `mesh.hpp`, as `DynamicMeshBase` and `static_mesh.hpp`. Their shared types are in `world_effects_front.hpp`.
- `DynamicMesh` (0x802D2178): derive it from `CDynamicMeshBase` (`dynamic_mesh_base.hpp`).
- `GC_MaterialManager` (4 tables), `ps2_alpha_manager` (0x802D23C0), `shimmer_effect` (left alone by agreement).
- `FreeFollowCameraBehavior` (0x802D2FD0): the inline members of the class would be written out. Not without an exception.

## Names

About 65 slots of method tables are left without a name, mostly copies of `TResourceManager`, `CPortal`, `CNavLink` and `CGame`. The way: compare each table with the one of the base class; the slot gives the method, the PS2 list the spelling.

## State

`static_mesh_resource`, `WaterMeshBaseResource` and `WaterMeshResource` are done (two tables each).

`DynamicMesh` is done too (tables 0x802D2178 and 0x802D2300). Its types are out of `enemies_world_combat_tail_types.hpp`; that header now serves the material, shadow, fog and alpha managers, `System` and the movies only.
Wrong names corrected with it: 0x800B3A78 is `Iff::readMisc` (it had `readS32`), 0x800B4008 `readS32`, 0x800B3F80 `readS8` (INFERRED), 0x800B3FA0 `readU8`. Open: 0x800B3F04 and 0x8023D9D0 could both be `Iff::exitForm`.

`GC_MaterialManager` (four tables) and `ps2_alpha_manager` (one) are done.

`x_files` library, from the string blocks (one for each original file) and the order of the PS2 build:

- `x_memory_heap` has all five operators now; `allocator_debug_dispatch` is gone. `small_block` and `small_block_init` are one file.
- `x_init` stays a file of its own. `x_init`, `x_math` and `x_plus` own their strings, and `x_math` owns the table of bit masks (0x8027106E).
- Name corrected: `__nwa__FUiPCci` was at 0x801388B4, which only takes a size (`__nwa__FUi`); it belongs to 0x8013890C.
- `SampleManager` is a file of its own since the earlier split (`audio_sample_manager`).

## Names from the order of the calls (216 names)

Take a function that has its name in both builds. Its calls stand in the same order in both, apart from inlining. Align the two lists of callees by the names that are known; where the gap between two known callees
is equally long on both sides, each unnamed function stands opposite a PS2 name. All callers vote. Rules that kept wrong names out:

- **Containers:** the vote only gives the type. The operation comes from our own source (`self->erase(index, count)`), and the PS2 build must have exactly that member of that type. The type also goes on to a container function that only members
  of one type call.
- **All others:** the code was read. About 45 proposals did not fit and stay unnamed, for example `SetDead` (ours moves a level to standby) and `HowWellPlayerIsHeard` (ours tests seeing).
- Names in `rejected.tsv` stay rejected, also with a new vote: `PlatformSetVoiceInterface` for 0x8014A50C and `PlatformStreamReserve` for 0x8014C984. Both have a vote now and are worth another look.

Corrected: 0x80255000 is `CActorList<CBlastBug>::Erase`, and 0x802551F8 the one of `CCreature`.

The scripts are `loop.py` (with `vote.py`, `callers.py`, `body.py`) in `analysis-notes/runs/joins-tools`. Each round of names gives new anchors: run it again after more names.

### 881 lost PS2 names, and 216 more names here

The table of the PS2 functions (`analysis-notes/runs/root-data/vexx_ps2_funcs.tsv`) had 881 functions called "DEFAULT". The table came from the text of `readelf`, which writes the binding of these functions as
`<processor specific>`, and the space moved the columns. `tools/names/read_ps2_symbols.py` reads the symbol table itself. **Run it with `--write` once in every work tree:** the table is in a folder that Git does not keep.
Among the lost names are all small templates (`max<i>__5x_stdFRCiRCi`, `find<...>`, `fill<...>`, `UNREF<...>`) and many `Make` functions and destructors.

- **Method tables, slot by slot** (`vt.py`): many PS2 tables have one more word at the start. The shift is taken from the slots that are known on both sides. `verify_names.py --suggest` does not do this for tables with few known slots: it crossed
  `CSoundLinkCause` with `CDamagedLinkCause` and `CPlatformLinkCause` with `CFocusLinkCause`. Do not take its "table" rows for such classes without reading them.
- **Constructors:** the table that a function stores names its class; the function that allocates and calls it is `Make`. Where two makers differ in one number, the PS2 code tells which is which (`MakeForDropping` passes 0).
- **`x_bitmap`:** all readers and writers of pixels stand in the PS2 order without a gap (`CR_8` to `IW_4`).
- Method names in the sources follow: `CNavLink::IsTwoWay`, `IsNavigable`, `IsObstructedType`, `IsNegotiated`, `LastType`, `CParticle::GetEmittedCount`, `GetActor`, `IsFollowingActor`, `CPathFollower::ResetSoon`.
- For a second look: 0x8005E854 stores the table of `CDamagedLinkCause` and must be its constructor, but the name is in `rejected.tsv` from 2026-12-25.
- Names of the PS2 build with `@` or `$` (types without a name) are left out.

### 21 method tables and 54 functions more

- Tables without a name were identified by the constructor or destructor that stores them (`tabs.py`); then their slots gave the names of the functions (`vt2.py`, which also aligns tables of different length by the slots that are known).
- The states of `CMiniGameReferee` are `CStatePlayRound`, `CStateEndRound` and `CStateEndGame`; `CInitialPositionBackDrop` is the spelling of the PS2 build. The sources use these names now.
- Tables that still have no name: 0x802A9F88, 0x802AA758 and 0x802AA7F0 (memory of the resources), 0x802B1688 (a part of `CDefraggingMemoryManager`?), 0x802B1ED0, 0x802B4860 and 0x802B4B80 (cinema AIs of Vexx), 0x802B5830.

- **The parameters of sounds** (90 functions, 7 tables): `SL_Parms` and its classes `SL_DigitalParms` (a sample), `SL_StreamParms`, `SL_ListParms`, `SL_SequenceParms`, `SL_ParmsMic`, and `SL_3DParms`. Which of the 42 slots a class replaces is the same as in the
  PS2 build, so each table has only one fit. `audio_driver.hpp` uses the names (`LoopCount`, `Frequency`, `Polyphony`, `MaxPlayCount` and so on).

### A second look at the names of this day

One name from the order of the calls was wrong: 0x801982B8 is not `ClearanceForGroundBlast`. It calls that function, which is 0x80183BD8 (code compared with the PS2 build), and is `CanGroundBlast` now (INFERRED).
**Why it happened:** the listing for the review showed the caller where it did not find the function itself, and the row still said "the code does what the name says". 22 rows had no plain definition in that listing. All were read again: the other 21 hold.
The 77 names from call positions and from the matcher that `verify_names.py` does not grade as "agrees" were also compared by size and callees with the PS2 functions; no other one is wrong.

Lessons: compare with `ps2_disasm.py` when a name rests on one call position, and expect a wrapper: retail can have one more function between the caller and the one with the PS2 name.

The three names that were on the rejected list are applied after a comparison by the coordinating session: 0x8005E854, 0x8014A50C, 0x8014C984. `RoundOver` (0x8019E9F4) is new, with medium confidence: the rule differs from the PS2 build.
Of the addresses that the coordinating session had ruled out, these stay without a name: 0x8003FD80, 0x800E7FB4, 0x800E7FBC, 0x800FA318, 0x80112290, 0x8016A95C, 0x80177D00, 0x8019EA50, 0x8019EAC8, and the static initializers 0x8009554C, 0x80095578, 0x8015EE54.

Last round of this day: 12 functions and the table 0x802AA988 (the manager of the morph streams). The chain of names that give new names has ended: `loop.py` and `verify_names.py --suggest` have about five open proposals, none of them proven.

Next: the container copies whose callers have no name in the PS2 build, and the tables above.
