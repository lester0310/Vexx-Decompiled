# `GAMECUBE_Open` Linked-Byte Investigation

- **Target:** Vexx GameCube PAL GJXP51, `GAMECUBE_Open` at `0x8000B630`
- **Retail size:** 492 bytes (123 PowerPC instruction words)
- **Source:** `src/game/platform_gc_dvd_subsystem_suite.cpp`
- **Production object:** `build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o`
- **Retail DOL:** `orig/GJXP51/sys/main.dol`, SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`

## Result

The function is **not an exact match**. The latest aligned isolated link places `GAMECUBE_Open` at `0x8000B630` and matches 120 of 123 retail instruction words. The differences are the call to the candidate `ProcessFilename` entry (four bytes before the retail fallback) and two adjacent stores. Retargeting that call to the retail helper would leave 121/123 matching words. The earlier source had three adjacent stores in a different order:

| Word | Address | Retail | Candidate |
|---:|---:|---|---|
| 93 | `0x8000B7A4` | `stw r10,0x50(r1)` | `stw r0,0x8(r9)` |
| 94 | `0x8000B7A8` | `stw r0,0x8(r9)` | `stw r8,0x44(r10)` |
| 95 | `0x8000B7AC` | `stw r8,0x44(r10)` | `stw r10,0x50(r1)` |

The retail DOL header maps `0x8000B630` to offset `0x8630`; the earlier expected offset `0x6630` is not correct for this DOL. The DOL SHA-1 identifies the retail input but does not establish candidate-function parity.

## Isolated-link method

The production-flags ProDG object was linked temporarily with `ngcld`. The script placed the suite `.text` at `0x8000B318`, which puts `GAMECUBE_Open` at `0x8000B630`, and placed `.bss` so the suite's `s_pFileList` resolves to its retail address `0x802E64C0`. Undefined references were mapped from `config/GJXP51/symbols.txt`; the `DVDClose` reference was mapped to retail `fn_800219BC`.

The candidate object's `ProcessFilename` is 252 bytes and starts at suite offset `0x21C`, while retail `ProcessFilename` starts at `0x8000B538` (suite offset `0x220`). For this function-only comparison, a temporary copy of the object had only the `R_PPC_REL24` addend at `.text+0x3C4` adjusted from `0x21C` to `0x220`, resolving the helper call to the retail address rather than the candidate helper's different layout. No repository object, linker configuration, or source was modified for that adjustment.

The temporary link command was:

```sh
build/tools/wibo build/compilers/ProDG/3.9.3/ngcld.exe \
  -T /tmp/vexx-open-isolate/open.ld \
  -o /tmp/vexx-open-isolate/open.elf \
  @/tmp/vexx-open-isolate/open.rsp
```

## Source experiments and verification

The direct `owner_ptr(new CBufferedFile(...))` source remains unchanged. Earlier tested variants included an explicit raw-pointer temporary, default-constructing `owner_ptr` before assigning its pointer, assigning through a temporary `owner_ptr`, removing the `register` qualifier from `fileSize`, passing `fileInfo.length` directly, changing constructor parameter register qualifiers, and reversing constructor argument order. None reordered the three stores while retaining the 492-byte object; pointer-assignment variants expanded the function to 496 and 568 bytes.

Further schedule experiments also failed to improve the candidate:

| Variant | Candidate size | Object-word result |
|---|---:|---|
| Declare `DVDFileInfo` before the filename string | 488 bytes | 9/123 equal words |
| End the filename string's scope before allocation | 488 bytes | 7/123 equal words |
| Reorder constructor member initializers without changing member order | 492 bytes | unchanged 105/123 raw object words |
| Assign zero fields before copying `DVDFileInfo` in the constructor body | 492 bytes | 80/123 raw object words |
| Explicit allocation plus placement construction | Did not compile | ProDG has no `<new>` include and rejected placement lookup against the class-specific `operator new` |

These are object comparisons; only the unchanged production-source baseline was isolated-linked. All experimental source and header changes were reverted.

- `ninja build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o` — passed; production ProDG object rebuilt.
- Isolated `ngcld` link and DOL comparison — 120/123 equal words; three differing words listed above; **not exact**.
- Reproduced the isolated link after restoring the baseline source — differing word indices remain exactly `[93, 94, 95]`.
- `python3 tools/asmcheck.py src/game/platform_gc_dvd_subsystem_suite.cpp` — 0 inline assembly instructions.
- `sha1sum orig/GJXP51/sys/main.dol build/GJXP51/main.dol` — both report the expected retail SHA-1. This is artifact identity only, not evidence that the C++ candidate is linked into the full DOL.

The next useful experiment is to change only the source-level construction/copy scheduling that controls the owner-pointer spill relative to the final `DVDFileInfo` and EOF stores. Do not mark the function or its enclosing `NonMatching` suite as matched until an isolated linked comparison has zero differing bytes.

A `register` qualifier on the local `owner_ptr<CBufferedFile>` was also tested under the production compiler. It left the 492-byte function and store schedule unchanged; the qualifier was removed.

The three stores are now tied to source fields: `stw r10,0x50(r1)` spills the
newly allocated pointer into the local `owner_ptr`; `stw r0,0x8(r9)` finishes
copying `DVDFileInfo`; `stw r8,0x44(r10)` zeroes `CBufferedFile::m_bEOF`.
Changing the owner-pointer constructor from a member initializer to a body
assignment did not alter the schedule. The header was restored and the
production object rebuilt.

Eight isolated pure C++ caller variants were compiled with production ProDG
flags: copy initialization, const and const-register file size, volatile file
size, an explicit owner-pointer temporary, a const raw-pointer temporary,
direct `fileInfo.length`, and a redundant pointer cast. Six preserved the
492-byte baseline and its 105/123 raw object-word matches. The volatile-size
variant grew to 500 bytes; direct `fileInfo.length` kept 492 bytes but fell to
96/123 raw object-word matches. None improved the three linked store-order
differences, so no source variant was retained.

A fresh full temporary link using the current suite object placed
`GAMECUBE_Open` at `0x8000B630` and confirmed the three store differences at
offsets `0x174`–`0x17C`. That full link also moved `ProcessFilename` to
`0x8000B534` and `s_pFileList` to `0x802F6700`; it therefore produced 14
additional relocation/address differences in this function. The earlier
120/123 figure applies to the specially aligned isolated link described
above. The current source did not acquire a new exact match.

The repeatable aligned-section checker at
`analysis-notes/runs/sessions-evidence/gc-dvd-open/isolated-link-check.py` links the suite
object alone with `s_pFileList` at its retail address. After moving the EOF
initialization from the `CBufferedFile` constructor to both `GAMECUBE_Open`
call sites, it reports 120/123 matching words: `0xAC` (helper call), `0x174`
(last `DVDFileInfo` copy store), and `0x178` (owner pointer spill) differ.
`0x17C` now matches the retail EOF store. The normal suite stays `NonMatching`.
