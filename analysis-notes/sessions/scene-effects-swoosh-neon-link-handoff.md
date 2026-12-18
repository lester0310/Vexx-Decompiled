# Neon handoff: CSounds integration link failure

Neon, all 55 CSounds functions passed strict relocation-aware verification when tested as a standalone split. `FindSoundVirtualMicrophone` passed 123/123; `IsSoundWithinDistance` passed 110/110. `asmcheck.py game/sounds_tail` reported zero assembly instructions. This verification was performed while the experimental split existed; that split has since been removed.

The prepared standalone source is `analysis-notes/runs/sessions-work/scene-effects-swoosh-batch1/sounds_tail-integration.cpp`. It was built with per-object `-mps-float` and four scratch symbol mappings, later wired through the per-object `tools/sym_fixups.json` mechanism for the integration test. Without `-mps-float`, the prior 55-function comparison passed 52/55; two additional functions differed in frame/save offsets, while distance had the same two unresolved constant relocations before ownership was assigned.

## Experimental split and ownership

```text
game/sounds_tail.cpp:
    .text   start:0x80080610 end:0x80082434
    .rodata start:0x802620B0 end:0x802620B8

game/scene_effects_swoosh_runtime_suite.cpp:
    .text   start:0x80082434 end:0x800ABACC
```

The old owner of `lbl_802620B0` was generated `auto_03_80258B48_rodata.o`. Candidate and retail DOL bytes at the range both equal `4330000080000000`. A scan of 499 configured retail objects found the only exact `lbl_802620B0` relocations in the original scene-effects suite. The old `auto_01_80052C50_text.o` is not configured and is stale. `game/fn_801a5484.cpp` is a Matching precedent for an eight-byte bias `.rodata` split.

## Actual blocker

Both objects compiled with the experimental split, and strict verification passed. However the full `ninja build/GJXP51/main.dol` link failed with:

```text
LINK build/GJXP51/main.elf
.../tools/wibo build/compilers/ProDG/3.9.3/ngcld.exe -T config/GJXP51/ldscript.ld -o build/GJXP51/main.elf @build/GJXP51/main.elf.rsp
Segmentation fault
```

The linker crashed again on `ninja -j1`. Changing the new unit to `NonMatching` while retaining the experimental split also crashed, so the evidence does not isolate the failure to compiled CSounds code. A detached `fn_801b06c4.cpp` wibo/NgcAs process chain, idle for over two hours, was terminated; a complete `ninja -j2` retry still crashed at the same linker step. Its termination did not resolve the crash. The precise cause is unknown; a split/data-layout interaction or linker defect are hypotheses, not established findings.

## Current state and requested next analysis

The original split, suite source, configuration and symbol-fixup file were restored. A fresh complete fallback build succeeded and `sha1sum -c config/GJXP51/build.sha1` returned `build/GJXP51/main.dol: OK`. The sound unit is **not promoted**, the dashboard was not updated for it, and no commit was made. Preserve unrelated uncommitted changes when experimenting.

Please identify the highest-signal way to isolate the linker crash: for example, independently test a text-only split and an eight-byte rodata-only ownership change, examine generated linker script/response and auto-rodata boundaries, and retain exact observations before proposing another integration. Any promotion still requires the 55-function verification, zero-asm check, successful DOL link/hash, and dashboard regeneration.

More detail: `analysis-notes/sessions/scene-effects-swoosh-integration-link-blocker.md` and `analysis-notes/sessions/scene-effects-swoosh-batch3-attempt-25.md`.
