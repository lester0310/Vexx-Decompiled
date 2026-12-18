# Round 18A results — /tmp/vexx-r18a-1

Worktree gates (whole tree): `ninja build/GJXP51/main.dol` OK,
`sha1sum -c config/GJXP51/build.sha1` → `build/GJXP51/main.dol: OK`.
`asmcheck` = `TOTAL asm instructions: 0` for all four units.
Unit gate 1 (verify) fails for all four; none promoted.

Shell budget: 14/14 used. Codegen experiments: 1 (gc_dvd, symbol-name fixups
only; no C body changes were made).

## platform_gc_dvd_subsystem_suite — BLOCKED
775/909 matched (6 OK / 14 FAIL of 20 functions). Remaining, exact:

- ReadProxy: compiled 540 insn / retail 544. Frame 64 vs 72, saves r22.. vs
  r20..; register-matrix + frame-size class (stop-on-sight).
- ProcessFilename: 252/248 (1 insn long); local temporary/reg ordering class.
- GAMECUBE_Open: 116/123; first diff @0x3c4, call to ProcessFilename is
  section-relative in our object (retail R_PPC_REL24 ProcessFilename).
  Offset differs only because ProcessFilename starts at 0x21c vs 0x220
  (cascade from ReadProxy being 4 bytes short).
- GAMECUBE_AsyncLoad: 60/69 @0x530; same intra-unit call cascade.
- GAMECUBE_Synchronize: 464/472; branch/reloc naming + block placement.
- InitAsyncLoad: 50/68 @0x804; call/reloc layout.
- DVD_InitModule: 75/91 @0x918; call/reloc layout.
- DVD_KillModule: 18/31 @0xa84; `beq` target 0xad0 vs our site (layout).
- GC_CheckDriveStatus: 32/66 @0xaf8; case-block placement.
- GAMECUBE_Close: 26/43 @0xc00; register matrix / store order.
- GAMECUBE_Read: 140/144; one missing insn + load scheduling order.
- GAMECUBE_Seek: 14/19 @0xd4c; layout.
- GCDVD_KillModule1 / GCDVD_KillModule0: 10/11 each @0xdf4/0xe20; call to
  DVD_KillModule is section-relative (retail names the global; offsets
  0xa5c vs 0xa64 after upstream size drift).

Root cause is a single layout/register-allocation cascade rooted in
ReadProxy (−4 B) and ProcessFilename (+4 B), all in stop-on-sight classes.
Symbol-name mismatches (class 5) were fixed and are listed below.

## smem — BLOCKED
225/354. All 7 functions still differ:

- InitializeSection__Fv 144/328; SMEM_StackAlloc__Fi 140/320;
  SMEM_StackPopToMarker__Fv 136/316 — retail bodies are ~2x the source
  size; missing stat-update/marker work (body-shape mismatch, not regalloc).
- SMEM_InitModule__Fi 132/140; fn_8000DB34 116/92; SMEM_Toggle__Fv
  160/164; SMEM_StackPushMarker__Fv 72/56.
Retail relocations reference only `__dt__8CPosTypeFv`, `ENG_BeginRenderMode`,
`fn_801386E4`, `InitializeSection__Fv`; our source calls operator new/delete
and `ENG_WaitForGraphicsSynch`, i.e. the reconstructed bodies do not correspond
to the retail implementation.

## level_fragments_suite — BLOCKED
164/580 (15 OK / 17 FAIL). Missing bodies (empty 4-byte stubs):
fn_80052340 (292), fn_800525D8 (88), fn_80052644 (44), fn_80052670 (212),
LoadActorResources__FP6CActor (132), fn_80052A14 (164), fn_80052AB8 (168),
fn_80052B60 (64), fn_80052BA0 (176).
Wrong-size bodies: HashedId 32/44, fn_800524D4 4/7, fn_800524F0 116/132,
fn_80052574 72/52, RemoveFromRenderList 48/36,
SetRendered__14CLevelFragmentFi 52/228, SetUpdated__14CLevelFragmentFi 60/232,
fn_8005299C 116/120.

## platform_audio_hardware_driver_suite — BLOCKED
2,459/4,804 (7 OK / 101 FAIL). Retail ~19 KB across ~110 functions; the
majority are 1-instruction stubs (fn_80017CA8 143 insn, fn_80017F34 428 insn,
fn_80018944 832 insn, etc.). Exact per-function tgt/cur/bad lines are in
/tmp/d_audio.txt. Not finishable in the experiment budget; no half-fix applied.

## Symbol changes (class 5)
`tools/sym_fixups.json`, key `platform_gc_dvd_subsystem_suite.o`:
- GC_CheckForReset → fn_8000511C
- DVDGetDriveStatus → fn_80023B28
- x_printf → x_printf__FPCce

These names are correct per `symbols.txt`; the object still compiles and the
tree links + hashes OK.
