# Agent notes — Vexx-Decomp (GJXP51)

## What this project is

A matching decompilation of Vexx (GJXP51 / EU) as pure ISO C++98 source.

**State (2026-12-26): matching is complete.** All 10,716 functions of `main.dol` and all planned data (739,456 bytes) come from our source, every unit is
`Object(Matching, ...)`, and the image is identical to retail. Current figures: the progress block of `README.md`. Not in the source, by decision: 88,468
bytes of fonts and Nintendo sound tables (`KEPT_OUT` in `tools/data_progress.py`).

**What the work is now:** readable source for ports: real classes and fields, better names, and ordinary C++ in place of the exceptions below. Every change must
keep all units matching. A unit may go back to `NonMatching` only on a work branch, never on `main`.

## Layout and paths

A *unit* is the path under `src/` without its extension, e.g. `game/fn_801ae710`. Sources are `.cpp`; only the SN library
units (`libm_*`, `libgcc_*`) and some of the C runtime (`crt_*`) are `.c`.

| What | Path |
|---|---|
| Game source (edit here) | `src/game/<name>.cpp` |
| Headers | `src/` (and `build/GJXP51/include/`, generated) |
| Retail (target) object | `build/GJXP51/obj/game/<name>.o` |
| Our compiled object | `build/GJXP51/src/game/<name>.o` |
| Retail disassembly | `build/GJXP51/asm/` |
| Promotion set (`Object(Matching, ...)`) | `configure.py` |
| Splits / symbols | `config/GJXP51/splits.txt`, `config/GJXP51/symbols.txt` |
| Units that do not match (none now) | `PENDING-UNITS.md` (regenerate: `python3 tools/gen_pending_units.py`) |
| PowerPC binutils | `build/binutils/powerpc-eabi-*` |
| ProDG toolchain (game, runtime) | `build/compilers/ProDG/3.9.3/` |
| CodeWarrior toolchain (Dolphin SDK units only) | `build/compilers/GC/1.2.5n/` |
| Library compiler (SN library units only) | `build/compilers/ProDG/3.9.3-library/`, built by `tools/sn_library_cc/` |
| Build chain and gates | `tools/` root (`project.py`, `wibo`, `symfix.py`, `verify_unit.py`, `asmcheck.py`, `generate_dashboard.py`, `gen_pending_units.py`) |
| Diff and dump tools | `tools/diff/` |
| Shape search (prober, permuter, near-match kit) | `tools/search/`, `tools/decomp-permuter/` |
| PS2 name matcher and PS2 disassembler (`ps2_disasm.py`) | `tools/names/` |
| Function names with their evidence, and the only tool that renames (`rename.py`) | `tools/names/names.tsv`, `tools/names/` |
| Tool tests | `tests/` (`python3 -m unittest discover -s tests`) |

Rebuild one object with `ninja build/GJXP51/src/game/<name>.o`; print its
exact compile line with `ninja -t commands build/GJXP51/src/game/<name>.o | tail -1`.

## Evidence: where to store and read it

Full rules: [`analysis-notes/README.md`](analysis-notes/README.md).

- **Writing:** a unit's history goes in `analysis-notes/units/<unit>/index.md`
  (copy `units/_template.md` if missing; folder name is the lowercase symbol).
  Append one dated bullet under `## Attempts` with the measured score. Other
  per-unit notes go in the same folder as `YYYY-MM-DD-<topic>.md`. Cross-unit findings go in
  `analysis-notes/sessions/YYYY-MM-DD-<topic>.md`. Reusable compiler levers go
  in `analysis-notes/evidence/compiler-lever-playbook.md`.
- **Do not** add new files to `analysis-notes/evidence/` (it holds only the
  playbook and blocked registry now) or create a dated top-level note per run.
- **Reading:** before a unit, read `units/<unit>/index.md`, then
  `grep -ril <symbol> analysis-notes/`. Read matching lines, not whole legacy files.
- **Real names:** every function has a name since 2026-12-26; those with the evidence `INFERRED` may still get a better one. Many have a suggested PS2 name
  (class, method and argument types). Generate the list once with
  `python3 tools/names/match_ps2_gc_functions.py --output analysis-notes/runs/ps2-gc-function-matches.tsv`,
  then `grep -i <address> analysis-notes/runs/ps2-gc-function-matches.tsv`.
  The `confidence` column is high (94–100% correct on held-out names),
  medium (85–95%) or low (about 65%). All are suggestions, not facts: confirm
  against the code before relying on them (`python3 tools/names/verify_names.py <address> <name>`).
- **Renames:** by decision on 2026-12-24, renames in batches are allowed under the approved plan
  [`2026-12-25-naming-phase.md`](analysis-notes/sessions/2026-12-25-naming-phase.md), and only that way: add a row with its evidence to
  `tools/names/names.tsv`, run `python3 tools/names/rename.py` (dry run, then `--write`), then the gates.
  A name that the sources use already, or the correction of a wrong name (`--correct`), needs a line with the reason in `tools/names/reviewed.tsv`.
  Never rename by hand. Notes keep the old names: search `names.tsv` for the address to find the new one.
  Every name with the evidence `INFERRED` needs the comment `// Name INFERRED (not recovered): ...` directly above the function. `rename.py` writes and removes it, and
  `tests/test_names.py` checks it.
- **Machine output** (dumps, bundles, run logs) goes in `analysis-notes/runs/`,
  which is git-ignored.

## Reference projects

Other decomp projects are in `tools/ref/` (git-ignored; re-clone on a new
machine). Index with paths and what each is good for: [`docs/reference-projects.md`](docs/reference-projects.md).
Check them before guessing at SDK struct layouts, compiler flags or matching
conventions. `tools/ref/sims2_decomp/CLAUDE.md` defines what counts as "matched";
apply the same bar here.

## Invariants

- New or edited game source is pure C++98: **no inline asm, no register pins
  (`register ... asm("rN")`), no empty asm constraints.**
  - No unit has a pin or an empty constraint any more. The nine units that kept theirs by decision on 2026-12-18 were rewritten in pure
    C++ on 2026-12-22, so `LEGACY_PIN_EXCEPTIONS` in `tools/lint_fakes.py` is empty. Any pin is a violation.
  - **Why this rule exists** (the project owner, 2026-12-26): early in the project, agents used assembly as a shortcut to a match. The rule stops that. It does not say that
    assembly is wrong: where the evidence shows that the original had assembly, an approved block with its entry is the correct source, and the function counts as fully matched.
  - Approved assembly exceptions, by decision on 2026-12-21: functions that were hand-written
    assembly in the original are listed, with evidence, in
    [`docs/asm-exceptions.md`](docs/asm-exceptions.md). Read it before you add asm anywhere:
    each new exception needs the project owner's approval and an entry there.
  - By decision on 2026-12-22, hand-written **Dolphin SDK** functions are approved as a group:
    CodeWarrior units may use `asm` functions or blocks where the retail code proves assembly
    (privileged, cache, synchronization or paired-single instructions). The conditions and the
    list are in `docs/asm-exceptions.md`; each function still needs its row and exact count.
- Compile with the stock SN ProDG 3.9.3 toolchain (`ngccc.exe` through
  `tools/wibo`, as `ninja` does; `-O2 -G0 -lang=c++`). Do not change the build flags to force a match.
  - Exception, by decision on 2026-12-21: **Dolphin SDK code** was built by CodeWarrior in
    retail, so those units use `toolchain_version=sdk_toolchain, cflags=cflags_sdk`
    (GC/1.2.5n) in `configure.py`. Use it only where the retail prologue proves it
    (`stw r0,4(r1)` before `stwu r1`). SDK functions that were asm in
    the original follow the assembly exception above.
    - `sdk_mtx` uses GC/1.2.5 (`sdk_mtx_toolchain`), by decision on 2026-12-22: its retail
      epilogue has `mtlr r0` between the register loads, which 1.2.5n never emits. Another unit
      needs the same evidence and the project owner's approval.
    - `sdk_thp_dec` also uses GC/1.2.5 (`sdk_mtx_toolchain`), by decision on 2026-12-22: `fn_80219C8C`
      has the same `mtlr r0` between the register loads, and `fn_802198D0` is exact only with 1.2.5.
      Any other unit still needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-22: SN's `libsn` code at 0x80004830-0x800049F8 is three units, built as in the original.
    `sn_heap_grow` alone adds `-G8` (retail reads `__OSCurrHeap` with `@sda21`). `sn_va_arg` uses CodeWarrior like the SDK units (exact only
    with it). `sn_runtime_helpers` is assembly (`docs/asm-exceptions.md`). Another unit needs the project owner's approval.
    - `sn_startup` (0x80003100-0x800032A0, `__start` and two more, section `.init`) is assembly too, by decision of the project owner on 2026-12-26. A port leaves it out. Evidence: `docs/asm-exceptions.md`.
    - `sn_console_write` (0x800032A0-0x80003374, `write` and `_exit` of the same library) also adds `-G8`, by delegated decision on 2026-12-24: retail reads `lbl_8031FE40` with `@sda21`; `-G0` differs in every form.
  - Exception, by decision on 2026-12-22: `GC_Engine` alone adds `-finline-functions`. Retail emits its small functions, `main` included,
    after the static initializer, which only this flag does. Another unit needs the same evidence and the project owner's approval.
  - Exception, by decision of the project owner on 2026-12-26: the creature and boss files (`creature_species.hpp`, `creature_bosses.hpp`) may add `-finline-functions`, for the same reason as `GC_Engine`. Use it only where
    the whole file stays exact; the small functions then need no `inline`. In use: `BlastBug`, `BoulderDasher`, `Flemblossom`, `Flopper`, `GooBeast`, `Krunk`, `Moddax`, `Mummy`, `Podling`, `Puggle`, `Rex`, `ShadowCreep`,
    `Shark`, `Sliph`, `Snuffle`, `Sumo`, `TikTok`, `Whisper` and `Yabu`. A port does not need it. Evidence: `analysis-notes/sessions/2026-12-26-inline-functions-flag.md`. Any other file needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-22: `GC_Engine` alone has two **stand-in functions** for code that the original linker stripped. Their
    bodies are guesses; only their constants are in the retail game. They sit behind `MATCHING_BUILD` (defined for this unit only) with a
    comment that says why, and `symfix.py` removes their code (`"stripped"` entry). Another unit needs the project owner's approval.
  - Exception, by decision on 2026-12-22: `GC_Input` alone has a **stand-in debug call** (`ReportPadError`, an empty inline function). Retail keeps the
    trace of a removed call there, but not its name or which of two errors it handled. Another unit needs the project owner's approval.
  - Exception, by decision on 2026-12-22: `HandleFootSphereCollision` of `PlayerObject` alone has a **stand-in block** for code of the original that left no
    instructions. It sits behind `MATCHING_BUILD` with a comment that says why, never runs, and a port does not compile it. Another unit needs
    the project owner's approval.
  - Exception, by decision on 2026-12-22: `GC_VRAM` alone keeps two **inferred `do { } while (0)` blocks** in `fn_8000CB58`. Only they give retail's register
    order in pure C++; the comment in the source explains them. `lint_fakes.py` still reports them. Another unit needs the project owner's approval.
  - Exception, by delegated decision on 2026-12-25: `PlayerObject` alone keeps two **inferred blocks that run once** (`do { } while (0)`), in `UpdateAirControlLockout` (0x80193624) and `AttemptToHandleFlareKick`
    (0x80197920). Only they give retail's registers and order; without them 7 of 36 and 2 of 24 instructions differ. They change nothing at run time, and a port can drop them. `lint_fakes.py` still reports them.
    Evidence: `analysis-notes/units/playerobject/index.md`. Another function needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-26, **to be reviewed again later**: `MiniGameCameraBehavior` alone keeps a constructor (0x801ADE40) with two **inferred blocks that run once** (`do { } while (0)`), an unread pointer, a second name
    without `const` for one constant, and a table of virtual functions that it stores itself. Only this gives retail's order (28/28); the ordinary constructor gives 19 of 28, and about 370 other forms at most 23. Nothing of it changes what the
    code does. A port must use the ordinary constructor from the comment. Evidence, and what to try at the review: `analysis-notes/units/minigamecamerabehavior/index.md`. Another function needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-23: `Light` alone has an **inferred counter** (`pairs` in `fn_800DE324`) that nothing reads. Retail keeps two
    traces of a deleted variable there, but not its name or purpose. The comment in the source explains it, and a port can drop it. Another unit
    needs the project owner's approval.
  - Exception, by decision on 2026-12-23: `AnimationCompressor` alone has an **inferred loop** (`BitInStream::skipAny`, used once in `fn_800F94A4`). Retail shows that something was
    compiled away before a skip of 4 bits, but not what. The loop is correct code for any number of bits and does nothing for 4. A port can call `skip` instead. Another unit
    needs the project owner's approval.
  - Exception, by decision on 2026-12-23: `SwooshSystem` alone has an **inferred block without effect** (`if (self->useHotpoint)` before the loop of `fn_800A8834`). Retail shows that a condition stood
    there and was compiled away, but not its body. The block only moves a local iterator that nothing reads. The comment in the source explains it, and a port can drop it. Another unit
    needs the project owner's approval.
  - Exception, by delegated decision on 2026-12-24: `fn_80180660` of `PlayerObject` alone has an **inferred value** (`phase` in case 85; the unit was `player_claw_slash`) that nothing reads. Retail shows a second read of the animation there that
    left no instructions, but not its purpose. The comment in the source explains it, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-24: `ShimmerEffectPS2` alone (before its join `snapshot_filter_reset`) has an **inferred value** (`level` in `fn_801F43CC`) that nothing reads. Retail keeps `self` in a saved register after the only
    call there, a trace of code that left no instructions. What stood there is a guess, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-24: `CountdownDisplay` alone (before its join `countdown_slide_update`) has an **inferred value** (`part` in the case 0 of `fn_801E6E58`) that nothing reads. The constant 0 comes before 1 in retail, a trace
    of code that left no instructions. What stood there is a guess, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-25, confirmed by the project owner: `PlayerClimb` alone has an **inferred reference** (`before` in `ClimbingArmIKResolve`) that nothing reads. Retail computes the place of
    the hand before a call, a trace of code that left no instructions. What stood there is a guess, and a port can drop it. Another function needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-24: `Creature` alone (before its join `enemies_creature_contact`) has an **unused vector** (`unused` in `fn_801C9D88`). Retail reserves 16 bytes of the stack for something that left no
    instructions. The comment in the source explains it, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-24: `fn_80187A78` of `PlayerObject` alone has an **unused collision record** (`unusedCollision`; the unit was `player_respawn_point`). Retail reserves 104 bytes of the stack there for
    something that left no instructions. The type is a guess, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-24: `Creature` alone (before its join `enemies_creature_update`) has an **unused array** (`unused[96]` in `fn_801C4A18`). Retail reserves 96 bytes of the stack there for something
    that left no instructions (92 to 96 bytes give an exact match, 100 do not). The type is a guess, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by delegated decision on 2026-12-24, **confirmed by the project owner on 2026-12-26 as final**: four vertex skinning functions of `DynamicMesh` (formerly `enemies_world_combat_tail`) contain **assembly**:
    `SetSkinningFormats` (2 of 15 instructions), `SkinOneBone` (70 of 165), `SkinTwoBones` (130 of 251) and `SkinThreeBones` (205 of 331). `SetSkinningFormats` writes graphics quantization registers, which has no C++ form or built-in.
    The others use paired singles on the same fixed registers (`r14`-`r20`, `f0`-`f31`) in all three. Built-ins (`__builtin_ps_*`, `__builtin_psq_*`) were measured in `SkinOneBone` only, and gave other registers, addressing and order. The rest of
    each function is C++. The functions count as matched; no further search for a form without assembly is planned.
    A port must replace all four with C++ loops; the comments give the formulas. Evidence: `docs/asm-exceptions.md`. Another function needs the same evidence and approval.
  - Exception, by delegated decision on 2026-12-24: `fn_800F5454` of `skeleton` (the matrices of all bones) contains **assembly**: one inline matrix product of 50 paired-single instructions, used three times (150 of 1749).
    Built-ins leave 367 instructions different. It writes GQR7, which has no built-in. Nothing in it is a guess, and a port replaces it with a C++ loop. Evidence: `docs/asm-exceptions.md`. Another function needs the same evidence and approval.
  - Exception, by decision on 2026-12-25: `Level` alone (before its join `scene_level_management_suite`) has a **block that never runs** at the end of `fn_8004F94C`: `return;` and then the loop of the same function in the PS2 game.
    Retail reserves the stack of its iterator. Only the `return` is a guess, and a port can drop the block. Another unit needs the same evidence and the project owner's approval.
  - Exception, by decision of the project owner on 2026-12-26, `Level` alone has an **unused array** (`unused[880]` in `CLevel_Render`) and an **inferred value**
    (`actor = 0;` in `UpdateRegularActors`) that nothing reads. Retail reserves 880 bytes of the stack for something that left no instructions (without it 19 of 194 instructions differ), and a statement without instructions stood
    in the other function (without it 1 of 251 differs). The type of the array and the statement are guesses, and a port can drop both. Fable checked both again on 2026-12-26: still necessary. If a form without them matches, use it and delete this entry.
    Evidence: `analysis-notes/units/scene_level_management_suite/index.md`. Another function needs the same evidence and the project owner's approval.
  - Exception, by decision of the project owner on 2026-12-26: `Portal` alone puts the unused separate copy of one inline function (`ActorIsNear`) in `.stripped`, and `symfix.py` removes it (`"stripped"` entry). Retail keeps its
    constant 0 at 0x8026924C, which nothing reads. The game runs the expanded copy; only the name is a guess. It sits behind `MATCHING_BUILD`, and a port keeps the function. Evidence: `analysis-notes/units/portal/index.md`.
    Another unit needs the same evidence and approval.
  - Exception, by decision of the project owner on 2026-12-26: `Scale` and `Move` of `Actor` alone (before its join `actor_hierarchy_behavior_suite`) keep one **inferred loop that never runs** each (`for (float wait = 0.0f; wait != 0.0f; wait = 0.0f) { }`
    as the first statement; it replaced a block that runs once). Without it 4 of 368 and 6 of 602 instructions differ, and the 0.0 is not the first constant of the two functions, as it is in retail. Behind `Move` stand **three
    constants that nothing reads** (`lbl_802677AC`). What the loops were, and which removed function used the constants, are guesses; a port can drop all of it.
    Evidence: `analysis-notes/units/actor_hierarchy_behavior_suite/index.md`. Another function needs the same evidence and the project owner's approval.
  - Exception, by decision of the project owner on 2026-12-26: `MoveWithoutStepping` and `MoveWithStepping` of `Actor` alone have two **inferred values** each that nothing reads (`first` and `nudge`; `stepper`, and `stride` in
    `StrideOf`). Without them 121 of 439 and 69 of 869 instructions differ. The names and the tests are guesses, and a port can drop all four.
    Evidence: `analysis-notes/units/actor/index.md` and `analysis-notes/units/actor_hierarchy_behavior_suite/index.md`. Another function needs the same evidence and the project owner's approval.
  - Exception, by decision of the project owner on 2026-12-26, **to be reviewed again later**: `PostRender` and `PostRenderAfterOverlays` of `ShimmerEffectPS2` alone (before its join `shimmer_effect_draw`) have the same **inferred values** that
    nothing reads: `speed`, chosen by the state in both arms, and `zero = 0.0f` in the else arm. Without them 82 of 530 and 84 of 525 instructions differ. The names, values and places are guesses, and a port can drop them.
    Evidence: `analysis-notes/units/shimmereffectps2/index.md`. Another function needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-25: `PreCacheManager` alone has an **inferred sum** (`memoryUsed[type] += MemoryNow();`, where `MemoryNow` returns 0) in `fn_80054B40`, `fn_80054BF4` and `fn_80054CA8`. The game prints
    "Memory Used in PreCache", but nothing adds to it. The name and the expression are guesses, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-25: `game_controllers_front` alone has an **unused array** (`unused[32]` in `fn_800445E0`). Retail reserves 32 bytes of the stack there and does nothing else (24 bytes give 2 different).
    The type is a guess, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-25: `Actor` alone (before its join `actor_collision_response`) has an **inferred value** (`isTurned = turned;` in `CActor::Update`) that nothing reads. Retail shows that a statement stood there and left no
    instructions. The value is the real result of `Turn`, but that it was kept is a guess, and a port can drop it. Another unit needs the same evidence and the project owner's approval.
  - Exception, by decision on 2026-12-23: `Particle` alone puts the unused separate copies of two inline functions (`RenderParticle`, `DiffersFromOne`) in `.stripped`, and
    `symfix.py` removes them (`"stripped"` entry). The original linker removed such copies but kept their constants. The game runs the expanded copies. Both names, and what the
    second function was, are guesses. The attribute sits behind `MATCHING_BUILD`, and a port keeps both functions. Another unit needs the project owner's approval.
  - Exception, by delegated decision on 2026-12-26, **to be reviewed by the project owner**: `Creature` alone puts the unused separate copies of two inline functions (`DensityOf`, `LeaveStun`) in `.stripped`,
    and has one **stand-in** (`UnreadProperties`) that keeps 16 bytes of 0 which nothing refers to. `symfix.py` removes all three (`"stripped"` entry). The game runs the expanded copies. The names, and all of the
    stand-in, are guesses. They sit behind `MATCHING_BUILD`; a port keeps the two functions and drops the stand-in. Evidence: `analysis-notes/units/creature/index.md`. Another unit needs the same evidence and approval.
  - Exception, by delegated decision on 2026-12-26, **to be reviewed by the project owner**: `PlayerLineMonitor` alone may put the unused separate copy of one inline function (`ComputeLineEndPoints`) in `.stripped`, and
    `symfix.py` removes it (`"stripped"` entry). Retail keeps its constants 0 and 1 at 0x80286C54, which nothing reads. The game runs the expanded copy, and the name is from the PS2 build. It sits behind `MATCHING_BUILD`, and
    a port keeps the function. Evidence: `analysis-notes/sessions/2026-12-26-request-spare-copies.md`. Another unit needs the same evidence and approval.
  - Exception, by delegated decision on 2026-12-26, **to be reviewed by the project owner**: `TikTok` alone puts the unused separate copy of the constructor of `CTikTok` in `.stripped`, and `symfix.py` removes it
    (`"stripped"` entry). Retail keeps its constants -1 and 0 at 0x802863E0, which nothing reads, and the PS2 build has the constructor. The game runs the copy expanded in `Make`. It sits behind `MATCHING_BUILD`, and
    a port has an ordinary constructor. Evidence: `analysis-notes/units/tiktok/index.md`. Another unit needs the same evidence and approval.
  - Exception, by decision of the project owner on 2026-12-26: 14 more creature files may put the unused separate copies of 20 constructors in `.stripped`, in the form of `TikTok`: `BlastBug`, `Flemblossom`, `Flopper`, `GooBeast`,
    `HobbleTrod`, `Mummy`, `ShadowCreep`, `ShadowMinion`, `Shark`, `Sliph`, `Snuffle`, `Sumo`, `Yabu` and `YabuGuard`. Retail keeps the constants of each, which nothing reads, and the PS2 build has each constructor. A port has
    ordinary constructors. The list with the addresses: `analysis-notes/units/tiktok/index.md`. Another unit needs the same evidence and approval.
  - Exception, by decision of the project owner on 2026-12-26: five more separate copies may go to `.stripped` in the same way. `Sumo`: `PlayerIsBehind` and `DoDashAttack`. `Mummy`: `GetMummyBallAttackTime` and the constructor and
    destructor of `CBaseMummy`. The first three left constants that nothing reads (0x80281E84, 0x80281EA8, 0x8028163C). The last two left none, and only the PS2 build shows them: that is weaker evidence, and no example for other
    files. The game runs the expanded copies, and a port keeps all five as ordinary functions. Evidence: `analysis-notes/sessions/2026-12-26-inline-functions-flag.md`. Another function needs the same evidence and approval.
  - Exception, by decision of the project owner on 2026-12-26: nine more separate copies of `Yabu` may go to `.stripped` in the same way. `RestartPeriod` is a second copy of `CRandomPeriod::Restart` (0x80254C58), whose constant is in
    `Yabu` (0x80282CF8); a port does not compile it. `ValueNow` and `RangeNow` of `CMonsterYabu` stand for two constants that nothing reads (0x80282CFC, 0x80282D00); which functions these were is a guess. The constructors of
    `CBaseYabu`, `CBaseYabuShadowWraith`, `CYabuShadowWraith2` and `CYabuSmallFireball` and the destructors of the first two left no trace, and only the PS2 build shows them: weaker evidence, and no example for other files. The
    game runs the expanded copies. Evidence: `analysis-notes/sessions/2026-12-26-inline-functions-flag.md`. Another function needs the same evidence and approval.
  - Exception, by decision of the project owner on 2026-12-26: the constructors of `CBoulderDasher`, `CKrunk`, `CModdax`, `CPuggle`, `CGhost`, `CWhisper` and `CSnicker` and the destructor of `CGhost` (files `BoulderDasher`, `Krunk`,
    `Moddax`, `Puggle` and `Whisper`) may go to `.stripped` in the same way. Retail has no trace of them, and could have none, because they use no constant; the PS2 build has all eight. The game runs the expanded copies, and a port
    has ordinary functions. Evidence: `analysis-notes/sessions/2026-12-26-inline-functions-flag.md`. Another function needs the same evidence and approval.
  - Exception, by decision on 2026-12-22: **SN's prebuilt libraries** (libm and libgcc) came from an SN compiler that is in no
    ProDG release we have. `tools/sn_library_cc` builds it from SN's published source, so `GC source code/` must be present.
    Those units use `toolchain_version=library_toolchain` with `cflags_libm` or `cflags_libgcc`, and are C, not C++. Use it only
    for code that is identified as an SN library function and that 3.9.3 cannot match. Do not change its patches to force a
    match: every library unit must stay exact with the same compiler. Evidence:
    [`2026-12-22-older-library-compiler.md`](analysis-notes/sessions/2026-12-22-older-library-compiler.md).
    - Library sources may come from the original releases (newlib's fdlibm, SN's `libgcc2.c`). Keep their licence notices.
  - Write SDK source from the retail disassembly. Do not copy it from `tools/ref/`: RE4's
    license excludes its SDK source and `dolsdk2001` has none
    (see [`docs/reference-projects.md`](docs/reference-projects.md)).
- A shared inline copy whose constants belong to an earlier file cannot own its `.rodata` (dtk reports a cyclic link
  order). Use `extern const` for its floats and strings. Only when the compiler makes the constant itself (such as the
  integer-to-float bias), add a `"rodata"` entry to `tools/sym_fixups.json`: `symfix.py` checks the bytes against the
  retail image, and a difference stops the build. Example: `fn_8022b8e0`.
- A unit is matched only when all gates pass:
  - `python3 tools/verify_unit.py <unit> --all` → `OK <SYMBOL> N/N`
  - `ninja build/GJXP51/main.dol && shasum -a 1 -c config/GJXP51/build.sha1`
    → `8b48e23a123a4a5509f5ee924bda11bfc780b76e`
  - `python3 tools/asmcheck.py <unit>` → 0 asm instructions
  - `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py`
- Do not modify the untracked `GC source code/` tree.
- **Never run `git checkout` / `git restore` / `git reset` / `git stash` on
  `configure.py` or `config/GJXP51/splits.txt` while work is uncommitted.**
  They hold the shared promotion set and split definitions; a whole-file revert
  silently demotes every uncommitted `Object(Matching, ...)` unit. Undo only the
  intended hunks, and **commit a verified promotion immediately** — see
  [`analysis-notes/sessions/2026-11-20-matching-regression-configure-checkout.md`](analysis-notes/sessions/2026-11-20-matching-regression-configure-checkout.md).

## Before you ask for an exception

The project owner requires this for **every** request to approve something that these rules forbid: stand-in code, assembly, another
compiler or flag, `do { } while (0)` blocks, or any new kind. A request without all three parts is not ready to send.

1. **Levers reviewed and tested.** Search the [playbook](analysis-notes/evidence/compiler-lever-playbook.md), `docs/matching-method.md` and the
   sources that already match for the same retail pattern. Compile every lever that could apply and give the measured result of each
   (`N/N`, or how many instructions differ), and also the result with the exception removed. If a form without the exception matches, use it and do not ask.
2. **Earlier approvals.** List every function and unit where the owner approved the same kind of exception, and say how this case is like or
   unlike them. Look in this file, `docs/asm-exceptions.md`, `LEGACY_PIN_EXCEPTIONS` in `tools/lint_fakes.py`, and with
   `grep -rn MATCHING_BUILD src configure.py`. If there are none, say so.
3. **What the code does, and the effect on a port.** Say in plain words what the function does in the game, what the exception adds or changes,
   which parts are guesses, whether it runs, and whether a port to another platform must keep, replace or drop it.

By decision on 2026-12-23, the project owner delegated these approvals to the **coordinating session** (the one that the owner talks to), for the kinds of exception that the
owner has approved before. The three parts are still required, a known lever still comes first, and every approval is recorded in this file and reported to the owner. A subagent
never approves its own request. A kind that has no earlier approval still goes to the owner.

An agent that works for another agent sends all three parts with its request, and the agent that relays it checks them first. Record the
request, the test results and the decision in the unit's `index.md`.

## Stuck on a near-match? Read these first

For a change that breaks a match, or a try to remove an exception.

1. **[`analysis-notes/evidence/compiler-lever-playbook.md`](analysis-notes/evidence/compiler-lever-playbook.md)**
   — symptom → verified source-lever index (diamond collapse, prologue `mr`
   order, frame padding, `cror` guards, FPR allocation, `.rodata` ownership),
   with minimal templates and pass-order references. **Start here.**
2. [`analysis-notes/units/fn_80196f8c/2026-11-13-match.md`](analysis-notes/units/fn_80196f8c/2026-11-13-match.md)
   — the three high-value levers in full: shared function-scope `tmp`,
   separate `container3` + `return v3`, two-argument helper call.
3. [`analysis-notes/units/fn_801a7a48/2026-11-13-rescue.md`](analysis-notes/units/fn_801a7a48/2026-11-13-rescue.md)
   — rescue-brief format for an open unit (FPR `f30`/`f31` allocation), with
   the allocator priority math and ranked experiments.
4. [`analysis-notes/sessions/blocked-registry.md`](analysis-notes/sessions/blocked-registry.md)
   — live list of blocked units, classes, and current counts.
5. [`analysis-notes/sessions/2026-11-12-near-match-triage.md`](analysis-notes/sessions/2026-11-12-near-match-triage.md)
   — bool-idiom/`cror` class, store scheduling, and the permuter C-mode
   recipe.
6. [`docs/sn_gcc_matching_guide.md`](docs/sn_gcc_matching_guide.md) —
   historical matching guide. Its asm/register-pin examples are for research
   only and must not be copied into game source.
7. [`docs/matching-method.md`](docs/matching-method.md) — triage order for a
   stuck function (inline/call set, control flow, register/schedule,
   masked/referent), helper recovery, and the fakematch table.

## Host: macOS (Apple Silicon)

- Use `python3` and `ninja` from Homebrew (`/opt/homebrew/bin`).
- The Windows ProDG executables run through the tracked wrapper `tools/wibo`,
  which execs the downloaded `build/tools/wibo` (x86_64, via Rosetta 2) and
  applies `tools/sym_fixups.json`. Never call `build/tools/wibo` directly and
  never use `wine`. The native cc1plus front end is disabled on this host
  (`build/compilers/ProDG/3.9.3-v1.79-off`), so every compile goes through wibo.
- Use `build/binutils/powerpc-eabi-objdump -dr -M broadway` (universal binary),
  not the system `objdump`.
- SHA-1 check: `shasum -a 1 -c config/GJXP51/build.sha1` (works everywhere;
  `sha1sum` also exists on recent macOS).
- BSD userland: `sed -i ''` (not `sed -i`), no `grep -P`, no `readlink -f`,
  no `timeout` (use `gtimeout` from coreutils if installed).
- Scratch files go in a temp dir (`$TMPDIR` or `mktemp -d`), never in the repo
  root.
- **Never search from `/` or the home folder** (`find`, `grep -r`, `rg`, `ls -R`): only inside this project, your worktree or `$TMPDIR`.

## Diagnostic commands & triage tools

```bash
# Prior art search (check ruled-out pad/frame/vector permutations first)
grep -l <unit> analysis-notes/runs/candidates/next-five-2026-11-19/*.json

# 1. Fast unified diff of retail vs local build
python3 tools/diff/objdiff_uni.py <unit>

# 2. Relocation-normalized side-by-side diff (survives branch/label/offset drift)
python3 tools/diff/objdiff_side.py build/GJXP51/obj/game/<unit>.o <candidate>.o

# 3. Parallel candidate shape prober (scores via verify_unit)
python3 tools/search/probe_shapes.py <unit> <candidate.cpp>

# 4. Disassemble one symbol from the retail object
build/binutils/powerpc-eabi-objdump -dr -M broadway --disassemble=<SYMBOL> build/GJXP51/obj/game/<name>.o

# 5. Export comprehensive stub bundles (symbols, rodata floats, disassembly, diffs)
python3 tools/diff/dump_stub_bundle.py <output_bundle.md> <unit1> [unit2 ...]
```

RTL / allocator dumps: take the compile line from `ninja -t commands` and add
`-dg -dl -df -dS -dc -dr` (global, local, flow, sched1, combine, raw). The files land
in `$TMPDIR` as `<first 3 letters of the source>*.TMP.greg`, `.lreg` and so on. Useful
dump reads: `x.i.greg` (`;; N regs to allocate`, dispositions,
conflicts), `x.i.lreg` (`Register N used R times across L insns` =
`REG_N_REFS`/`REG_LIVE_LENGTH`, plus RTL birth/death), `x.i.flow` (pre-combine
RTL), `x.i.sched` (prologue/store-order swaps).

## When you find a new lever

Document it, don't just patch the unit:

1. Add a symptom row and a short mechanism section to
   `analysis-notes/evidence/compiler-lever-playbook.md`.
2. Add a dated attempt bullet to the unit's `analysis-notes/units/<unit>/index.md`
   (and a `sessions/` note if the finding spans units).
3. Update `analysis-notes/evidence/blocked-registry.json`.
4. Keep changes incremental and commit with the verification result in the
   message.
