# Names for the two areas with the fewest names (research for step 7, 2026-12-25)

884 functions had an address for a name (718 + 166). 860 have a proposal, 24 stay open (`open.tsv`).

| Evidence | high | medium | total |
|---|---|---|---|
| PS2 (real name of the game) | 27 | 2 | 29 |
| INFERRED | 766 | 65 | 831 |
| STRING | 0 | 0 | 0 |

Of the INFERRED rows, 720 are official names of the Dolphin SDK, C library, compiler library and SN debugger stub
(note starts with "library function"). The others describe game or stub code in our own words (note says so).

## How the library names were found
- Sequences of function sizes compared with the public symbol lists of three reference projects (RE4, Sims 2, Turok), then each unit read.
- Independent check: our own source already declares many of these functions by name (`asm("fn_...")`). 169 agree.
  The differences were read; the proposal stayed in each case.
- `tools/ref/t4_research` was not opened.

## Look at these first
1. **Names that exist already and look wrong** (not changed, not in my rows):
   - 0x80043114 `DeleteLevel__5CGameFP6CLevel` is `FlushMemory__5CGameFv`; the real `DeleteLevel` is 0x80043048 (2 of 2 callees, 4 of 4 callers). Rename both together.
   - 0x8000C94C `ENG_BeginRenderMode` waits for the graphics chip: `ENG_WaitForGraphicsSynch__Fv`. The real one is 0x80006164 (proposed). Do 0x8000C94C first.
   - 0x80006244 `APP_Quitting` returns the frame count: `ENG_GetPageFlipCount__Fv`.
   - 0x800442A4 `CShadowManager::IsCollectingShadows` returns the string that 0x800442AC sets: `FingeredLevelFileName__5CGameCFv`.
   - 0x8000A1F8 `MEMORY_UNIT_GetSaveGameList` returns the required blocks, not a list.
   - 0x80017560 `_InitSys` is `AXQuit`; 0x8001A2B4 `Clear__17CRealTimeProfilerFv` is `PPCMfhid2`; 0x8003550C `x_GetTimerTicks__Fv` is `OSGetTime`.
   - 0x800355B0 `Exit` = `exit`, 0x80035604 `_Exit` = `_ExitProcess`, 0x800335FC = `Reset`, 0x800048EC/F0/F8 = `__div2i`, `__shl2i`, `__shr2i`.
   - 0x80003350: our comment says "exit", but it passes its arguments to host call 4 (`PCread`), so it is probably `read`.
2. **Memory card manager** (0x80008508-0x8000B298, 53 rows): the methods match `PS2MemoryUnitManager`, but the GameCube class name is not
   proved. I did not use a class: the names are `MC_...`, after `MC_PRINT` of the same file. The type names in the parameters come from
   our source (`GCMemoryUnitManager`, `void*`, `char*`). If you accept a class name, change the rows together.
3. **SN debugger stub** (0x80003380-0x80004830): names of the later stub in other games, or our own. All medium.
   Seven 4-byte "functions" and two labels are probably parts of their neighbours (open).
4. `vsprintf` (0x8003C0AC) is in `rejected.tsv`. New evidence: the body of `x_sprintf` without `va_start`, size 0x5C as in RE4 and Sims 2.
5. `sbrk` (0x80004830): our source calls it `_sbrk`; the exact spelling is not proved.
6. `PSMTXInvXpose`: size and place agree, but our comment and one declaration say "inverse".
7. PS2 rows where the source passes a pointer and the PS2 name says reference (same machine code): `ENG_SetActiveView`,
   `VRAM_Register`, `VRAM_Activate`, `VRAM_ActivateStage`.
8. `ENG_SetActiveView` and `INPUT_CheckDevices` have other bodies than on PS2; callers and place agree.

## For the one who applies the rows
- 151 proposed names also occur as identifiers in `src/` (declarations with `asm("fn_...")`, built-ins such as `memcpy` and `abort`,
  typedefs such as `AlarmHandler`, short names such as `Read`, `Run`, `cb`, `Callback`). A build must show if they clash.
- Static functions with one name in several files have the address as suffix (`WriteCallback`, `EraseCallback`, `AlarmHandler`, `OnReset`).
- dtk can rename SDK functions by itself when a neighbour gets its name: check `git diff config/GJXP51/symbols.txt` after a build.

## Check of 40 random rows
0 of 40 names would change. The sample had only 3 game rows and 2 stub rows, so it says little about our own names. Reading about
200 more rows found no wrong name, but wrong or imprecise descriptions in the disc code and a few others; those were corrected.
No build was run, so nothing here is tested with `rename.py`.

## State and checks by the coordinating session (2026-12-25)

- **Applied on 2026-12-25**, with the owner's approval ("Apply them after"): all 860 rows, and 15 corrections of wrong names (item 1) with `rename.py --correct`. `main.dol` is identical, no function was lost.
- The rows are in `analysis-notes/runs/name-proposals-2026-12-25/` (`proposals.tsv`, `open.tsv`) on the owner's computer, git-ignored. Applied rows go to `tools/names/names.tsv`.
- No name is used twice, none is in `symbols.txt` at another address, and all 860 functions still have an address for a name.
- **Wrong names, item 1:** read in the retail code, and the corrections fit (`mfhid2` in 0x8001A2B4, the time base loop in 0x8003550C, the calls of `AXQuit`, the jumps of 0x800048EC/F0/F8). Do these first.
- **Trial of `rename.py` (nothing written):** it stops at 151 names that the sources already use. Nearly all are the same function, declared with `__asm__("fn_...")`: `thp_draw`, `thp_player` and the shadow manager
  call `GXSetTevOrder`, `DVDOpen`, `OSDisableInterrupts` and so on by their real names. This supports the names. `rename.py` now accepts the functions listed in `tools/names/reviewed.tsv`.
- Too general, so they get the address as suffix: `ReadCallback`, `Callback`, `Read`, `Run`, `cb`.

## What the build showed

- **One real clash:** a helper of ours was called `entryToPath`; it is `DVDConvertEntrynumToPath` (the text of its own error message says so).
- **`memcpy` in `x_vsprintf`:** the compiler expands copies of a few bytes when it knows the name; retail calls it. The file uses `CopyBytes ... __asm__("memcpy")` there. No other function in the game changed.
- **dtk** recognises SDK functions by name and then renames and resizes about 70 variables in `symbols.txt`, but not in the sources. `symbols_known: true` in `config.yml` stops this.
  Its names are official and useful for step 5b (`BootInfo`, `FstStart`, `RunQueue`, `LastResetEnd`): `analysis-notes/runs/data-survey-2026-12-25/splitter_names.txt`. Some occur twice (static variables of different files).
- Three 8-byte variables were split in two halves in `symbols.txt`; 0x80320428 (`LastResetEnd`) is joined. The other two are 0x803204E8 (`__OSStartTime`) and 0x80320530 (`__OSLastInterruptTime`).
- `vsprintf` left `rejected.tsv`: it has the same body as `x_sprintf` without `va_start`.
