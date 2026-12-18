# Agent Work Log — 2026-11-02

This note records the assistant's work in the Vexx decompilation repository and the evidence available at the end of the session. It distinguishes checked-in source and command results from historical reports supplied by the project owner or Antigravity. It is a progress log, not a claim that Phase 2 is complete.

## Current repository state

- Latest commit: `093aae4` — `Record phase two recovery progress`.
- Previous project commit: `d2cea53` — `Improve GC DVD function matching`.
- The working tree had no modified tracked files when this note was created. Previously existing untracked files (dashboard backups, temporary compiler files, and `supertree0_extracted/`) were left alone.
- `tools/generate_dashboard.py` was run on 2026-11-02. It regenerated `analysis-notes/decomp_progress_dashboard.html` from the current build report and reported **87 of 1,936 configured units**. The generated output matched the checked-in dashboard, so this run caused no dashboard diff.
- Dashboard data currently records DOL status `MATCHED`, SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`, and **11/11 native tests**. These are dashboard/build-report values; they were not independently rerun as part of this documentation task.

## Work recorded in commits

### `d2cea53` — GC DVD matching refinement

This commit updated the GC DVD implementation and declarations, and refreshed the dashboard generator/output. Its source work is in `archived/src/game/GC_DVD.cpp`, `src/game/GC_DVD.hpp`, and `src/game/platform_gc_dvd_subsystem_suite.cpp`.

The associated report, [gc-dvd-refinement-match-report.md](../../archived/analysis-notes/gc-dvd-refinement-match-report.md), records the recovered DVD subsystem layout and function matching status. At the time of that report, it listed 11 of 20 routines at 100% match and documented ProDG, zero-inline-assembly, and retail DOL hash checks. Those are historical recorded results, not fresh verification from this log.

### `093aae4` — progress notes and evidence

This commit added 51 files (10,607 lines): Phase 2 analysis notes, GC DVD and GC video evidence, collision face-list investigation artifacts, a follow-camera header/source/test, and the Quagmire asset organization tool. The commit captured existing work in the checkout; this log does not claim that each of those files was authored during one assistant turn. The dashboard itself was already current and was not changed by this commit.

## GC DVD Phase 2 investigation

### `InitAsyncLoad` (`0x8000BB08`, 0x110 bytes / 68 instructions)

The checked-in implementation is in `src/game/platform_gc_dvd_subsystem_suite.cpp`. Inspection confirmed that it:

1. Opens the request file and invokes the callback/close fallback on failure.
2. Marks async I/O busy and expands a negative byte count to the remainder of the file.
3. Allocates `s_AsyncLength + 68` bytes.
4. Computes the 4-byte-aligned file offset, 32-byte-aligned buffer address, and aligned read length.
5. Stores the active request, starts the asynchronous DVD read, and forwards its result.

Earlier compiler/diff work in this thread reported 68 instructions and a 100% ObjDiff score for a candidate, with 63 instruction words identical and five local branch words differing because of relocation/section layout. That score must not be described as a bit-exact linked function match.

The project owner later supplied a new Antigravity result for a different inline-argument candidate: it also had 68 instructions, with instructions 00–36 exact, while the allocation/argument preparation differed in order/register sourcing from retail instructions 37–54. In the retail sequence, `pReq->m_Offset` is reloaded into `r9`, `r6` receives `offset & ~3`, `s_pAsyncBuffer` is stored, and then `r9` is reduced to `offset & 3` to form the lead-in. This report is preserved in the supplied objective and can be cross-checked against [the GC DVD target disassembly](../runs/sessions-evidence/gc-dvd-astra-2026-11-01/target.s).

At the stop point, the source still contained the existing local-variable implementation. No rewrite for this new instruction schedule was applied or compiled. The next candidate considered was to keep the offset read in a register, compute `readOffset` before storing `s_pAsyncBuffer`, and only then compute `lead`; the ProDG result for this candidate remains unknown.

### `GAMECUBE_Read` (`0x8000BFB4`, 0x90 bytes / 36 instructions)

The current implementation in `src/game/platform_gc_dvd_subsystem_suite.cpp` clamps the requested end to file size, derives the available byte count, sets EOF when the request cannot be fully satisfied, reads and advances the cursor for positive counts, and returns zero otherwise.

The most recent prior ObjDiff result recorded in the working-session context was **96.388885% fuzzy matching**. Several alternate lifetime/order variants reportedly regressed and were reverted; the current source is the previously best-known candidate. No new permutation or source edit was made after the user asked to stop.

### Other GC DVD routines

The existing [GC DVD matching report](../../archived/analysis-notes/gc-dvd-refinement-match-report.md) and [archived DVD matching handoff](../../archived/docs/handoff/GC_DVD_MATCHING_HANDOFF.md) hold the wider subsystem inventory and prior findings. Earlier feedback recorded high fuzzy scores for `GAMECUBE_Open` (99.731705%), `GAMECUBE_Synchronize` (98.26271%), and `GAMECUBE_Close` (90%), plus exact ObjDiff matches for `InitAsyncLoad`/`DVD_InitModule` in a prior candidate run. These are historical results; they were not reproduced during this final documentation task.

## Permuter experiment

A temporary isolated `GAMECUBE_Read` permuter harness was created under `/tmp/vexx-read-permute`, using an isolated target object made from the target instruction words. The baseline penalty was 145. A bounded random search explored thousands of variants and, in the last observed output, had not found a score below 145. The experiment did not edit repository source or yield a better candidate. Temporary harness contents were outside the repository and are not part of the commits.

## Verification notes and limits

- The project has recorded prior successful retail SHA-1 checks and native ASan/UBSan results. This log does not claim those commands were freshly rerun.
- The dashboard generator was run successfully and produced the current 87/1,936 count without a content change.
- No ProDG compile, ObjDiff run, full DOL build, or native test suite was run while writing this note.
- No inline assembly was added during this work. The C++ source work remains subject to the project’s C++98/ProDG and zero-inline-assembly constraints.
- Phase 2 remains in progress. The supplied new `InitAsyncLoad` instruction-order feedback is actionable but unimplemented and unverified; `GAMECUBE_Read` remains the next previously identified refinement target.
