# `GAMECUBE_Read` Matching Investigation

**Target:** Vexx GameCube PAL GJXP51, `GAMECUBE_Read` at `0x8000BFB4`
**Retail size:** 144 bytes (36 PowerPC instruction words)
**Source:** `src/game/platform_gc_dvd_subsystem_suite.cpp`
**Reference object:** `build/GJXP51/obj/game/platform_gc_dvd_subsystem_suite.o`
**Candidate object:** `build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o`

## Result

No exact match was established. The refreshed ObjDiff report gives `GAMECUBE_Read` a **96.388885% fuzzy similarity**; this is not byte parity. In the current production-flags ProDG object, its function symbol is only 140 bytes (35 words), compared with the 144-byte reference symbol. The reference's instruction at word 5 (`mr r11,r5`) is absent, and the following register allocation and conditional path differ. Because the candidate object function is shorter than retail, it cannot link to the same 144-byte body without a source/compiler change; an isolated linked-byte comparison was therefore not presented as proof.

## Source variants tried

All variants were temporary experiments and have been reverted; the checked-out source is unchanged.

| Variant | ProDG function size | Result |
|---|---:|---|
| Existing `register` locals (`pos`, `requestedEnd`, `actualBytes`) | 140 bytes | Closest candidate; 4 bytes shorter than retail, missing the argument-preservation move and with register-schedule differences |
| Ordinary locals using `fileSize` then `actualBytes` | 136 bytes | Regressed by another instruction relative to the existing candidate |
| Explicit `requestedBytes` / `dest` register locals with reordered lifetimes | 136 bytes | Same shorter layout; no improvement |

The object-level comparisons above are useful for rejecting these candidates but do not claim a linked match. The recorded prior permutation search in `analysis-notes/sessions/2026-11-02-agent-work-log.md` also did not find a better score; it is historical work, not a fresh reproduction.

## Verification and next step

- `ninja build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o` — current production-flags ProDG object built successfully.
- `ninja build/GJXP51/report.json` — regenerated ObjDiff report; `GAMECUBE_Read` reports 96.388885% fuzzy similarity.
- `python3 tools/asmcheck.py src/game/platform_gc_dvd_subsystem_suite.cpp` — 0 inline assembly instructions.
- `ninja build/GJXP51/main.dol` — succeeded.
- `sha1sum -c config/GJXP51/build.sha1` — `build/GJXP51/main.dol: OK` (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`).

Next, keep the function in standard C++ and adjust source-level value lifetimes/order to make ProDG preserve the original byte-count argument and produce a 144-byte function. Only after the candidate object reaches the retail size should it be isolated-linked at `0x8000BFB4` with `ReadProxy` resolved at `0x8000B318` and compared byte-for-byte with the retail DOL. The enclosing source unit remains `NonMatching`; the platform matched-function and matched-byte counters are unchanged by this investigation.
