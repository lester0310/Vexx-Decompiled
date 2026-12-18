# `InitAsyncLoad` Exact Linked-Byte Match

- **Target:** Vexx GameCube PAL GJXP51, `InitAsyncLoad` at `0x8000BB08`
- **Size:** 272 bytes (68 PowerPC instruction words)
- **Source:** `src/game/platform_gc_dvd_subsystem_suite.cpp`
- **Production object:** `build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o`

## Result

The function's linked bytes match the retail DOL exactly: all 272 bytes compared equal, with zero differing instruction words. The retail file range begins at offset `0x8B08`, corresponding to runtime address `0x8000BB08`.

The comparison used the production-flags ProDG object, not a separately compiled approximation. A temporary `ngcld` link placed the function at its retail address and supplied address mappings for references needed by the isolated function. `GCDVD_AsyncCallback` was resolved to its retail address, `0x8000C0B8`. The linked function range was then compared byte-for-byte with the 272-byte DOL range. The temporary linker inputs were removed; no build configuration or permanent C++ changes were required.

## Verification

- `ninja build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o` — production ProDG object used for the isolated link.
- `python3 tools/asmcheck.py src/game/platform_gc_dvd_subsystem_suite.cpp` — 0 inline assembly instructions.
- `ninja build/GJXP51/main.dol` — succeeded.
- `sha1sum -c config/GJXP51/build.sha1` — `build/GJXP51/main.dol: OK` (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).

The exact linked-byte comparison covers only `InitAsyncLoad`. Its enclosing source unit remains configured `NonMatching`; the rest of the DVD subsystem is not promoted by this result. The dashboard's DVD ledger now records 12 of 20 listed routines as matched, with the other eight DVD routines still in progress; no other function status changed. Native sanitizer suites were not rerun for this documentation/dashboard update.
