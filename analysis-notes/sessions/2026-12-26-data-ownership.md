# Variables move into their source files (2026-12-26)

About 60 files now define their `.data`, 44 their `.bss`, and two SDK files their `.sdata`, which before came from the retail image.
`main.dol` is identical and 10,699 functions match. `complete_data` in the report went from 311,228 to 383,516 bytes.

## How to give a file its `.data`

- `T x = v;` (also `= 0`) goes to `.data` in source order; without a value it goes to `.bss`; `const` goes to `.rodata`.
- The order of the files in `.data` must agree with their order in `.text`; otherwise dtk reports a cyclic link order.
  This moved four objects to another file: the variables of `AudioDriver` belong to `Layer2`, the fog lock to `engine_states`, the type information of `CActor` to
  `actor_collision_response`, and `g_pStreamingVideoManager` is not in `System`.
- Our `.data` sections align to 4, retail's to 8. Where the data in front ends 4 bytes short of a multiple of 8, everything behind it moves by -4.
  `__attribute__((aligned(8)))` on the first variable of the file gives the retail address. The split must then end after the padding too, or `verify_unit.py` cannot compare the section.
- A new first global changes the name of the static initializer (`_GLOBAL_.I.<first global>`), so its `"ctor"` entry in `tools/sym_fixups.json` changes.
- For a file that is not `Matching`, `main.dol` proves nothing about its data: compare the section with the retail object.

## Common symbols

The compiler makes a static class member without a constructor a common symbol, and the linker puts those behind all `.bss`. Still open for this reason:
`m_pSumo` (Sumo), 0x8031EB48 (Yabu), 0x8031ECF4 (WallClimber), `m_FrameTime` (Layer2), and the group at the end of `.bss` (InputManager, ps2_streaming_video, VexxTextMessage),
which probably has to move together. `ActorRef` needs its real constructor.

## Inferred

- `StaticObject`: 23 files have this object of 8 bytes, whose second word is set to 0. The name, and everything but that word, are guesses.
- Emit, Layer2, PlayerAttack and SimpleAnimations hold one static object as plain memory and cast it, because their static initializer is written by hand.
- BlastBug keeps two constants (0x8031EB94, 0x8031EB98) as `extern const`: without `const`, `AttemptToFormCircuit` has another size.

## Second round, on the same day

- The settings of the player (`PlayerObject`, 70 values), the video state (`GC_Video`), the overlay animations, `m_GlobalList` of `CEventCounter`, the statistics of `crt_malloc`,
  and the data of 14 SDK units. `complete_data` is 389,428 bytes.
- Most SDK texts belong to checking functions that the original linker removed (`OSCheckHeap`, `OSCheckActiveThreads`, ...). Nothing reads them; the sources say so.
  Two short texts (0x8031FEB4, 0x8031FEBC) stay unowned: CodeWarrior puts a `char` array in `.data`, not in `.sdata`.
- `fPLAYER_MONKEYBAR_GRAB_LENGTH` and its neighbours stay `const` in `player_climb.hpp`: without it `SetupClimbers` reads the value again (8 of 15).

## Names from the order of the variables

Both builds keep the variables of a file in the order of the source. Between two variables that are named in both builds, the unnamed ones can be set beside those of the PS2 build
(`orig/PS2/prototype-2002-11-02`). This gave 122 names. It is safe only when the number, the sizes and the values agree one to one, and even then the code must be read:
three of the first names were wrong or unproven and were corrected before landing (`fPLAYER_COLL_SPHERE_KNOCKEDBACK_RADIUS`, `MemoryResourceLock`, `NDonations`).

`fPLAYER_SKID_TO_LONGJUMP_VELOCITY_THRESHOLD` at 0x8027BEC0 (a constant 0) is probably wrong: the PS2 order puts it at 0x802A7A4C (1.0, unread). Not changed yet.

## Third round: the large blocks of working memory

- `audio_platform` (0x8030B400-0x8031B760), `platform_gc_dvd_subsystem_suite` (0x802D647C-0x802E6508), `scene_level_management_suite` (0x80303A04-0x803078D0), `GC_Input`, `GC_Video`
  and the pointer of `GC_MemoryCard` own their `.bss`. `complete_data` is 526,984 bytes.
- **Order in `.bss`:** ordinary global variables come first and `static` ones after them. In `audio_platform`, `fName` stands first in retail, so the variables behind it are `static` too,
  and `fName` stands at file scope before them (as a static of `BuildFileName` it came last).
- Guesses, marked INFERRED in the sources: the size of `s_ReadProxyBuffer` (0x10044; its last 4 bytes may be another variable) and the 32 bytes behind each of the two stream buffers.
- 48 bytes at 0x8031B760 stay unowned: no code refers to them.

## Fourth round: 27 units with small variables

- 21 SDK units and `x_strings` own their `.sbss`; `text_console`, `E_SMem`, `audio_spu_memory`, `x_bitmap`, `x_math` and `x_memory_heap` own their `.bss`.
- **ProDG places `.bss` variables in the order of their first declaration**, not of their definition. An `extern` line counts. If a file declares a variable earlier than its neighbour, put the
  `extern` lines into the order of the addresses.
- A CodeWarrior `.sbss` section starts at a multiple of 8. If retail's first known variable does not, one more variable stands before it (`sdk_dsp_task`, 0x80320370).
- Holes between the variables of a file are variables that nothing reads. They are defined as `int`, marked INFERRED (`sdk_dvd`, `sdk_os`, `sdk_arq`, `sdk_dsp_task`).
- Two "variables" were parts of others: 0x8030AC4A and 0x8030AC63 are the low half and the low byte of `CW_C` and `IW_I`; 0x8030AE04 is `FreeTail[0][1]`.
- 43 names from the PS2 order (all of `x_bitmap`, `s_PosInf64`, `s_PosInf32`, `HighMemHead`, `FreeHead`, `FreeTail`). The game itself prints `HighMemHead`.

## Fifth round: static class members (common symbols)

- A static class member without an initial value is a **common** symbol. The linker puts common symbols of up to 8 bytes behind all of `.sbss` (0x803207F8-0x80320868) and larger ones behind
  all of `.bss` (0x8031FB30-0x8031FE28), file by file, and inside a file **in the order in which the code first uses them**. That order proved the owners and gives a check for new names.
- They need the word `common` at the end of their line in `splits.txt`. All of them must have owners: one unowned variable in such a stretch would come before all the common ones.
- `CInputManager`, `CParticleFormulaHandler`, `CFont`, `CJinxedGame`, `CTextMessageHandler` and `GC_MPEG` (the game's texts name that class) now have these members in the source.
  `errno` is a common symbol because the C library is C: `crt_errno.c`.
- The report does not count common variables, so `complete_data` does not change (944 bytes).
- INFERRED: `m_unread` of `CInputManager` (16 bytes that nothing reads), `m_ButtonSprites`, and the names of the two records of `GC_MPEG`.
- 17 variable names from the PS2 build, and `CInputManager::Install` and `Remove`.

## Function names from the order of the functions

The same idea works for functions. Between two functions named in both builds, with the same number of functions in between, the unnamed ones can be set beside those of the PS2 build.
This gave 80 candidates in 57 places. The code of each pair was compared: 48 agree and got their names (three of them as INFERRED, because the PS2 type of an argument does not exist here), the others differ and stay unnamed. Nine names of callees that followed from
these pairs were in the table already, from other evidence, and all nine were the same.

**Two older names were wrong** and are corrected: 0x8013B7F0 is `AAA_InitializePS2Treefile` and 0x80147B4C is `AudioDriver::InitializePS2Treefile` (both had `ReserveStreamBuffers`). The game passes
the path of the tree file, and the GameCube driver answers "not supported".

## Round six: settings of the cameras, particle folders, heap

- `BlendedCamera` (0x802A6388-0x802A63C0) and `CameraBehavior` (0x802A63C0-0x802A6448) own their settings. Ten names come from the PS2 build: the same values in the same order.
- `particle_paths` is a new file without code (its name is INFERRED): the folders and extensions of the particle files, with its own copy of the header strings.
- `PPStatBuffer` owns its constants. The last 8 bytes (0x8026FC08) are 0 and nothing reads them; that they are a `double` is INFERRED.
- `x_memory_heap` owns its `.data`: the table of allocation functions, the four block allocators and the list of system blocks (`SysMemPtr`).

**A third wrong name is corrected:** 0x8013829C is `x_free(void*)`, not `CPosType::~CPosType()`. The table `MemoryHandlers` of the PS2 build has `x_free` at the same place, and the code frees a block.
The second entry of the table, 0x8013838C, is `DefaultDebugAllocateFunction(unsigned int, const char*, int)`.

## Round seven: the data of the C library, text buffers

- Three small C files without code, as in newlib: `crt_locale` (`lconv`, `__mb_cur_max`), `crt_impure` (`impure_data`, 772 bytes, and `_impure_ptr`) and `crt_ctype` (`_ctype_`).
  That they are separate shows in the alignment: the constants of `crt_format` are padded to a multiple of 8, and these follow at a multiple of 4.
- 0x80258FE4-0x80259008 stays without an owner. It ends in two `double` values, 2^-32 and 2^31, that nothing reads. They look like constants of libgcc, but no file is proven.
- `TextGroups` owns `NormalCharacters` and its two text buffers. The next word, 0x803081F8, is given to `Visibility` (INFERRED: `g_NODESAMPLES` or `g_NODEPTR`; the PS2 build has both there).
- Six functions of `CInputManager` have the name of the PS2 method, marked INFERRED, because their PS2 argument types (`CPs2Joystick`) do not exist here.

## Round eight: constants and variables that were left

- Constants: `CameraCircleBehavior` and `CameraPathBehavior` (with their property tables), `GeneralClock`, `Layer2`, `SplittingPlanes`, `Tracker`.
- Variables: `ResourceCacheManager` (with 1,028 bytes that nothing reads, INFERRED as a text buffer), `JinxedCamera`, `jinxed_world_actor`, `crt_malloc` (the settings of `malloc`) and `sdk_axfx` (the two memory hooks).
- A number that the code reads must stay a literal where the compiler can use one: a `const` definition in the same file can change the registers or swap two instructions. The size of the code stays equal, so
  compare the instructions (`verify_unit.py`), not only the size. This happened in `CollisionTestTask` and `DialogBackground`.
- Tried and put back:
  - `CollisionTestTask` 0x8028AF1C-0x8028AF48: two instructions swap.
  - `DialogBackground` 0x80287204-0x80287290: with literals the data is exact, but 7 functions differ. The file needs its real classes first.
  - `FreeFollowCameraBehavior` 0x8031F4A4-0x8031F4D8: the lists have constructors, so the compiler writes a second initializer next to the hand-written `fn_80214F74`. Remove that function when the file is on real classes.
  - `LinkConditional`, `MaterialManager`, `CameraVectorBehavior`: the free range stands before constants that the compiler writes, and an unread number stands between them.
