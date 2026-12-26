# Method tables of the creatures: the C++ works, the link order does not (2026-12-26)

Question of the coordinating session: can the 318 method tables without an owner (140,592 bytes in 135 files) come from the compiler, starting with one species?

## Trial: `TikTok` (table 0x802CC160, 0x6A8 bytes)

| Step | Functions | Copies beside the table | Retail has them there |
|---|---|---|---|
| Destructor defined as `CTikTok::~CTikTok() {}` | 23/23 | 1: the constructor, 96 bytes | no: the file ends at that place |
| also: constructor as a template in the class (`template <class Name> CTikTok(Name name, Name className, Name geometryFileName)`) | 23/23 | 0 | - |

The table is byte-exact: with the pair `["_vt.7CTikTok", "__vt__7CTikTok", "vtable"]` the build compares it with retail, and all gates pass. Constants stay as they are. The other species files have the same form.

## What blocks it

`splits.txt` with `.data start:0x802CC160 end:0x802CC808` for `TikTok` stops dtk:

    Cyclic dependency encountered while resolving link order: game/TikTok.cpp -> game/Whisper.cpp -> auto_04_802A7E20_data

`Whisper` comes after `TikTok` in `.text`, but owns 16 bytes of early `.data` (0x802A7E10), which must come before all tables. In the original the tables were in `.gnu.linkonce.d` sections behind all other `.data`; we call them `.data`.
So **no file can own a table while a file at or after its place in `.text` owns early `.data`**. 144 files own early `.data`; the last one is `Whisper` (0x801E17C4). That is why this worked only from `YabuGuard` on.

Tested: another section name (`rename:.tables`) and `skip` in `splits.txt` give the same error. Without the 16 bytes of `Whisper` dtk accepts the table (the split was tested, not a full build).

## The same problem in `.text`: `StaticMeshBase`

3/3 exact on the real class, table exact. But the implicit destructor is a shared copy (`.gnu.linkonce.t`, 32 bytes) that retail has at 0x8025660C, in the block of such copies, and our build would add it at the end of the code.

## Ways on

1. **A unit of its own for each table** (best fit to the original): `splits.txt` gives the table range to a unit such as `TikTok_table`, and a build step takes the section `.gnu.linkonce.d._vt.7CTikTok` out of `TikTok.o` for it.
   The bytes come from our compiler and nothing is given up. It needs a change of the build chain (`configure.py`, `tools/`), so it needs a decision first. Not built yet.
2. **Give up early `.data`:** the nine files from `BlastBug` to `Whisper` own 284 bytes of it; without them their tables (0x802C0D90-0x802CDC48, 52,920 bytes) can have owners. The settings in those 284 bytes would no longer be defined in our sources.
3. **Compare only:** the classes make their tables and the build checks them against retail, as in the trial, but the linked bytes stay the retail ones. No change of the build; the owned data does not grow.

`own2.py` in `analysis-notes/runs/joins-tools` lists the tables without an owner by file, and which are blocked.

## Decision and next step (same day)

The coordinating session chose way 3 (compare only) and left way 1 to the owner; way 2 is out. Before the template constructor may be used again it asked for evidence, and the evidence is against it: the PS2 build has ordinary constructors, and retail keeps the constants of the
copies that the linker removed. There is a better form, which leaves nothing by hand, but it needs an approval for each unit: see the request in [`units/tiktok/index.md`](../units/tiktok/index.md).

Creature and boss files with the trace of a removed constructor: `BlastBug`, `Flemblossom`, `Flopper`, `GooBeast`, `HobbleTrod`, `Mummy`, `ShadowCreep`, `ShadowMinion`, `Shark`, `Sliph`, `Snuffle`, `Sumo`, `TikTok`, `Yabu`, `YabuGuard`.
Without a trace (their constructors may have no constants): `BoulderDasher`, `Flymbee`, `Hulk`, `Krunk`, `Moddax`, `Podling`, `Puggle`, `Rex`, `Whisper`.

## Trial of way 1: a unit for the table (2026-12-26, tried on the branch `trial/table-units`, merged after approval by the project owner)

**It works.** `TikTok_table` owns 0x802CC160-0x802CC808 in `splits.txt`, and dtk accepts the order. The compiler still writes the table with `TikTok.cpp`. `symfix.py` compares it with retail as before, and then writes it to a second
object, `TikTok_table.o`, instead of dropping it. Both objects come from the same compile step. main.dol is identical, 10,699 functions match, `TikTok` 23/23, `complete_data` 534,292 -> 535,996 (+1,704, the size of the table).

Changes: `symfix.py` (flag `unit_vtable`, `write_table_unit`), `project.py` (options `table_units` and `is_table`), one more `Object` in `configure.py`, the entry in `sym_fixups.json`, two tests. No compiler flag changes.

| Check | Result |
|---|---|
| The linker reads our object | `ninja -t inputs` lists `build/GJXP51/src/game/TikTok_table.o` |
| One entry of that object changed by hand | main.dol differs, so the bytes are ours |
| The object deleted | it is made again |
| Another retail table as partner | the build stops, and neither object stays |
| 211 relocations | the same number as in the retail object |

**For other files:** an `Object(..., source="<file>", is_table=True)`, `table_units=[...]` at the file, one range in `splits.txt`, and `"unit_vtable", "<name>.o"` in `sym_fixups.json`. A file with several tables gets one unit for each.
A file needs its real class first, so that the compiler makes the table without extra copies. That is the work that remains; the link order no longer blocks it.

## All compared tables are switched (2026-12-26)

83 more tables in 40 files have units of their own: 15 of the creature files and 68 of 30 other files. With `TikTok_table` that makes 84. No file has a pair with the flag `vtable` any more.
A file with one table uses `X_table`, a file with several `X_<Class>_table`, without the C of the class name (`GameEvents_HudLinkEvent_table`).
Checked for all 84: our object is the one that is linked, and its bytes and the places of its relocations are those of retail. `main.dol` is identical.
The tables that are left need work on the class first, or an exception for a spare copy that the original linker removed (`Mummy`, `Sumo`, `Yabu`; see `2026-12-26-inline-functions-flag.md`).

Then five more: `Hulk`, `Podling`, `Rex` and `Flymbee` (two). Retail keeps their constructors, so an ordinary destructor is enough and nothing is removed. 89 tables in 45 files are linked from our source.
The rest still needs work: the files with a private struct in place of the class (`Light`, `Prop`, `LoadingScreen`, `StreamingVideoManager` and others) need the class first, and `BoulderDasher`, `Krunk`, `Moddax`, `Puggle` and `Whisper` leave a constructor copy that retail does not have (no approval for these).

## 24 more files: real classes that did not write their table (same day)

Many files were on real classes already, but `#pragma interface` kept the compiler from writing the table. Now `X.cpp` has `#pragma implementation "x.hpp"` and the header keeps `#pragma interface`.
102 tables in 24 files: `PredefinedLinkEvents` (71), `SkyBackdrops` (6), `PlainTextFileParser` (3), `PathFollower` (2), all cameras and their behaviors, `Behaviour`, `Fog`, `Font`, `Inventory`, `JinxedLevel`,
`LinkEvent`, `MotionBlurFullscreenEffect`, `ScreenSprite`, `ShardPickup`, `SuckHoleFullscreenEffect`, `TimedDebugMessage`, `WaterActor`, `pickup`.

- **Several tables in one unit:** tables that follow each other in retail may name the same `X_table.o` in `sym_fixups.json`. `symfix.py` checks each one, checks that there is no gap, and joins them (`join_tables`).
- **Extra copies of small functions:** after `#pragma implementation` the compiler writes a copy of every inline function of that header. Retail has no copy of those that are only used in place. Move their bodies behind the class,
  after `#pragma interface "x_inlines"` (any name that no file implements), and end with `#pragma interface`. In a `.cpp`, the same line after the last include does it for the inline functions of the file. No code changes.
- **Two classes in one header** that different files write: give each a header of its own (`blended_camera.hpp`, `shard_pickup.hpp`, `link_event_helpers.hpp`).
- **A destructor that the class does not mention** gives a separate copy (`.gnu.linkonce.t`) that retail keeps elsewhere: declare `virtual ~X();`.
- **The comparison finds missing methods:** `CJinxedLevel` has its own `Render` and six more; they were plain functions that the class did not declare. They are methods now.

`PredefinedLinkCauses` (28 tables), `Region` (6), `PredefinedLinkConditionals` (12), `GameConditionals` (1) and `PostEffectLinkEvents` (7) followed later the same day, on real classes.

## The world classes (same day, in parallel)

`Deity`, `Light`, `LightningBolt`, `Microphone`, `VexxDeity`, `VexxAllocator`, the four collision parts, the three behaviours, `Prop`, `Portal` (two tables), `PlayerObject` and `Creature`: 8,128 bytes, no exception.

- **A class in a big header with many small functions** (`CCreature`, `CPlayerObject`): `#pragma implementation` of the whole header writes a copy of each small function. Give only the class a name:
  `#pragma interface "creature_object_class"` directly before the class, a plain `#pragma interface` in the line after its opening brace, and `#pragma implementation "creature_object_class"` at the top of the `.cpp`. Only the table is added.
  With the second pragma behind the class, 15 copies appear.
- `Portal_table` is a matching unit although `Portal.cpp` has an open function: the table does not depend on it.

## The user interface, screen effects, video and geometry (same day, in parallel)

17 classes, 8,848 bytes, no exception: `StarField`, `SkyBackdrops` parts, `LoadingScreen`, `ScreenFlash`, `ScreenShake`, `SpringManager`, `CTextMessage`, `VideoActor`, `StreamingVideoManager`, `ScreenProxy`, `AlphaManager`, `AnimTimer`,
`Geometry`, `StaticMeshBase` and `Widget`.

- A function that returns a handle by value must be called in the initializer list (`m_file(manager->LoadResources(...))`); a handle constructor that calls it costs 8 bytes of stack.
- A small inline function that needs a second class goes in a small header of its own with `#pragma interface`, or the implementing file writes a copy.
- A class in a header without `#pragma interface` also writes its in-class inline functions into the file with its table.
- A list or vector passed by reference to a helper keeps retail's `addi`; read through the object, the address is folded.
- **A destructor that the compiler makes** and that retail keeps elsewhere (`CStaticMeshBase`): only the file with the table declares it (`STATIC_MESH_BASE_SOURCE`). It adds no code. An empty inline destructor is not the same: the derived
  class then sets the table of the base (tried: `static_mesh_resource` refers to the table). A named `#pragma interface` around the class does not stop the copy either.

## Constants and zero memory without an owner (same day, in parallel)

51 files own about 16,000 more bytes: header texts, literals, small tables, the data of the SN debugger stub (its texts, driver tables, stack and state), the buffers of `Game`. Two new files without code, names INFERRED:
`anim_file_ids.cpp` (names of the chunks in animation files) and `input_manager_tables.cpp` (tables of `CInputManager`; retail starts them 4 bytes off the alignment of `InputManager.cpp`).

Left, with the reason: the constants of `CLevel` (0x80259DFC, 0x8025A408), `CActor` (0x80267734) and shimmer (0x80287EA8) belong to files with open functions; no proven owner for 0x80259020, 0x80258FE4, 0x8026AAA0,
`.bss` 0x80309374; 0x8026D6F4 and the `.sdata2` of `sdk_mtx` were tried and put back; 0x8031F4A4 (1,372) and 0x8031ECF4 not tried again.

## The engine classes (same day, in parallel)

`CGame`, `CGameSettings`, `CHistory`, `CLevel`, `CJinxedGame` and its settings, paths and navigation, materials and textures, the effects on the picture, particles, resource managers, memory managers and the seven `SL_*Parms`: 6,856 bytes, no exception.

- 13 files own the small variables at 0x802A7E20-0x802A8110. **A file that owns early data cannot own late data** (dtk: "Cyclic dependency"), and no file before it in the link order can either. So 37 files have their tables in `X_table.cpp` units now.
- A table symbol may cover two tables (`__vt__5CGame`, `lbl_802AA7F0`): check its size against the number of slots.
- Asm labels on methods that the same file defines break the assembler; use pairs in `sym_fixups.json`.
- `aligned(8)` pads `.data` to a multiple of 8, so the range in `splits.txt` must end there too.

Left: 0x802A80F0 (16 bytes, `FreeFollowCameraBehavior`), `lbl_802A8110` (0x80, nothing names it), `lbl_802A8340` (0x38, an abstract table of an unknown class). Most bodies of `CGame` and `CLevel` are still `extern "C"` functions.

## The last tables (same day, second round)

Every method table in `.data` is written by the compiler now: the templates `CTakeAwayUserControlAI<...>` with their `CStateHold` (a real template, `take_away_control_ai.hpp`), `CActor`, `CActorModeDetails`, `CShimmerEffectPS2`,
`CDynamicMeshResourceBase` and `CGameAllocator` (it was the unknown table 0x802A8340). 3,552 bytes, no exception.

- An explicit specialization of a template member (`template <> void T<A>::F()`) stays in `.text`, so a file of template copies can hold real classes, and it writes the tables too. `extern template class T<A>;` in the file that makes the objects keeps a second table from appearing there.
- A named `#pragma interface` around one class also works when the class has an inline virtual destructor whose separate copy stands elsewhere (`CDynamicMeshResourceBase`).

Left: 0x802D34A8 (24) is padding at the end of `.data`, not an object. 0x802A4A88 (40 bytes of 0) and `lbl_802A8110` (128 bytes: 10000, then zeros) have no proven owner; nothing in the image refers to them.

## The last constants and zero memory (same day, second round)

4,888 more bytes have an owner: the stack of the SDK's debugger interface (`DBStack`, 0x80301140), the constants of `sqrtf` and `sqrt` of math.h in six SDK files (`sdk_math.hpp`), the header texts at 0x80289AF8
(`BlockPool`, `Blending`, `TransformBox`: three copies of the texts and three unrelated parts of code; the borders and file names are INFERRED, `main.dol` cannot prove them), globals of `FreeFollowCameraBehavior`, `WallClimber` and `Layer2`.

Left: about 1,300 bytes of `.bss` at 0x8031F4D8 and some small pieces that nothing refers to; padding; constants and texts of removed SDK functions (they would need stand-in functions); the SN library's texts at 0x80259020;
the list of constructors and destructors (0x80256F40, made by the linker); the start-up data at 0x8028B1A0.
