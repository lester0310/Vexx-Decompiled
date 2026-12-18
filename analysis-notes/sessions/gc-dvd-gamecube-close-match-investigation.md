# `GAMECUBE_Close` Linked-Byte Investigation

- **Target:** Vexx GameCube PAL GJXP51, `GAMECUBE_Close` at `0x8000BF08`
- **Retail size:** 172 bytes (43 PowerPC instruction words)
- **Source:** `src/game/platform_gc_dvd_subsystem_suite.cpp`
- **Production object:** `build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o`
- **Retail DOL:** `orig/GJXP51/sys/main.dol`, SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`

## Result

The function is **not an exact match**. The production ProDG candidate is 172 bytes, the same size as retail. An isolated `ngcld` link placed it at `0x8000BF08`; comparison against the retail DOL range at offset `0x8F08` found 35 of 43 instruction words equal and eight differing words. The 35/43 value is a raw linked-word equality count, not a fuzzy match score.

The object-only comparison before linking had 30/43 equal words; relocation of calls and data references accounts for some of the difference. Linking does not remove the remaining register-allocation and instruction-order differences. No byte-for-byte match is claimed.

## Isolated-link method

The temporary linker script placed the suite `.text` at `0x8000B320`; the candidate symbol begins at object offset `0xBE8`, giving the retail address `0x8000BF08`. `.bss` was placed so the suite's `s_pFileList` resolves to `0x802E64C0`. The function's list-method references were mapped through `config/GJXP51/symbols.txt`. Other unresolved references in the enclosing suite object were assigned temporary placeholder addresses solely to permit linking; they are outside this function's code range.

```sh
ninja build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o
build/tools/wibo build/compilers/ProDG/3.9.3/ngcld.exe \
  -T /tmp/vexx-close-isolate/close.ld \
  -o /tmp/vexx-close-isolate/close.elf \
  @/tmp/vexx-close-isolate/close.rsp
```

The retail address maps to file offset `0x8F08` when read from the DOL section headers. The DOL SHA-1 confirms the retail input identity, not the C++ candidate's parity.

## Source experiments and verification

The existing goto-based source was retained. Temporary variants swapped the local declaration order, removed the `register` qualifier from the list pointer, compared directly against `pFile`, accessed the global list directly, used the list-pointer local for all operations, and changed the goto loop into a structured `while`. These either left the ProDG object unchanged, reduced object-word similarity, or shortened the function to 168 bytes. All variants were reverted.

- `ninja build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o` — passed; production ProDG object built.
- Isolated `ngcld` link and DOL comparison — 35/43 equal words; eight differing words; **not exact**.
- `python3 tools/asmcheck.py src/game/platform_gc_dvd_subsystem_suite.cpp` — 0 inline assembly instructions.
- `sha1sum orig/GJXP51/sys/main.dol build/GJXP51/main.dol` — both have the expected retail SHA-1; this does not prove that the C++ candidate is linked into the full DOL.

`GAMECUBE_Close` remains in progress and the enclosing source unit remains `NonMatching`. The current strongest DVD candidate remains `GAMECUBE_Open`, with three linked store-order deltas documented in `sessions/gc-dvd-gamecube-open-match-investigation.md`.
