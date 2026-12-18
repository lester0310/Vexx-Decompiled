# `ProcessFilename` Linked-Byte Investigation

- **Target:** Vexx GameCube PAL GJXP51, `ProcessFilename` at `0x8000B538`
- **Retail size:** 248 bytes (62 PowerPC instruction words)
- **Source unit:** `src/game/platform_gc_dvd_subsystem_suite.cpp`
- **Status:** NonMatching; no source change retained

## Result

The current ProDG object reports **92.33871% ObjDiff fuzzy similarity**, but
its `ProcessFilename` symbol is 252 bytes, four bytes larger than retail. An
isolated `ngcld` link placed the candidate function at the retail address.
Comparing the first 248 linked bytes with the retail DOL at file offset
`0x8538` found **37/248 bytes and 4/62 instruction words identical**. This
linked comparison is not exact parity; the fuzzy score must not be interpreted
as byte equality.

The DOL header maps `0x8000B538` to file offset `0x8538` in the retail image.
The isolated candidate's `.text` began at `0x8000B31C`; its symbol offset
`0x21C` therefore placed `ProcessFilename` at `0x8000B538` (candidate DOL
offset `0x31C`). The retail DOL input SHA-1 is
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

## ProDG source experiments

Each variant was compiled with the production ProDG settings and compared
through the refreshed ObjDiff report. The temporary changes were reverted;
the original `for` loop and prefix assignment remain in the source.

| Variant | Candidate symbol size | ObjDiff fuzzy result |
|---|---:|---:|
| Existing `for` loop and `s = "/" + s` | 252 bytes | 92.33871% |
| Named `prefixed` string temporary | 252 bytes | 92.33871% |
| Local reference alias for the string | 252 bytes | 91.8871% |
| Equivalent explicit `while` loop | 252 bytes | 92.33871% |
| Return the prefixed expression directly from the branch | 240 bytes | 78.51613% |
| Conditional result temporary (`condition ? "/" + s : s`) | 252 bytes | 78.935486% |
| Pointer alias for the normalized string | 252 bytes | 91.69355% |

The conditional-result candidate's isolated link found 42/248 equal bytes and
6/62 equal words; this is not exact parity. The pointer-alias variant did not
improve the baseline fuzzy score and was not linked for byte comparison. All
variants were reverted. No tested return-lifetime or control-flow rewrite
improved on the 92.33871% baseline, so `ProcessFilename` is parked rather than
receiving another equivalent source rewrite.

## Isolated-link evidence

The candidate suite object was linked with `.text` based at `0x8000B31C`, so
the function's object offset `0x21C` landed at the retail address. The eight
external references used by this function (the string constructors, uppercase
helper, prefix operator, assignment operator, empty-string object, and delete
helper) were resolved to their retail symbol addresses. Other unresolved
symbols from the enclosing suite were assigned temporary link-only values;
they are outside the compared function range.

The linked candidate DOL section header placed the function at file offset
`0x31C`. Byte comparison against the retail range at `0x8538` yielded
**37/248 equal bytes, 4/62 equal words**, with the candidate function four
bytes longer than the retail symbol. No function-level exact match is claimed.

The direct-return experiment produced a 240-byte symbol and a worse 78.51613%
ObjDiff score. Its isolated linked comparison over the candidate's full
240-byte body found **45/240 equal bytes and 4/60 equal words** against the
start of the retail body. This is not a like-sized function match: the
candidate was eight bytes shorter than retail, so its trailing bytes were not
counted. The direct-return source was reverted.

## Verification and limitations

- `ninja build/GJXP51/src/game/platform_gc_dvd_subsystem_suite.o` — passed
  for the production ProDG object.
- `ninja build/GJXP51/report.json` — passed; reports 92.33871% fuzzy for the
  function and leaves the enclosing unit `NonMatching`.
- Isolated `ngcld` link plus DOL conversion — passed; linked comparison is
  37/248 bytes and 4/62 words equal, not exact.
- Direct-return isolated link — passed; candidate body 240 bytes, with 45/240
  bytes and 4/60 words equal; ObjDiff regressed to 78.51613%.
- Conditional-result isolated link — candidate body 252 bytes, with 42/248
  bytes and 6/62 words equal; ObjDiff regressed to 78.935486%.
- Pointer-alias variant — production object built at 252 bytes and 91.69355%
  fuzzy similarity; regressed from baseline and was reverted without an
  isolated link.
- `python3 tools/asmcheck.py src/game/platform_gc_dvd_subsystem_suite.cpp` —
  zero inline assembly instructions.
- Host `g++ -std=c++17 -fsyntax-only` on the entire suite does not pass because
  of the existing pointer-to-`u32` cast in `GCDVD_AsyncCallback` at line 534;
  that unrelated code was not changed.
- Native sanitizer suites were not rerun.

## Assignment handoff

- **Source/worktree:** No C++ experiment was retained; `ProcessFilename` is
  still `NonMatching`. The source file has no diff.
- **Commit/worktree:** The report, dashboard generator, and regenerated
  dashboard were committed as `66fe61af3d185a913d1edaf7511726e0a87591be`.
  The only remaining `git status --short` entries are two pre-existing deleted
  files under `analysis-notes/dashboard-backups/`; they were excluded.
- **Follow-up:** The direct-return experiment also regressed and was reverted.
  The source remains unchanged; no dashboard regeneration was needed because
  exact-match counts and displayed progress data have not changed.
- **Evidence commit:** The experiment data and this handoff were committed as
  `fc0457459320580778728fc668ffbd6f8a71a48c`.
- **Blocker / next step:** The tested C++ lifetime and control-flow rewrites
  did not improve the 92.33871% baseline. A next pass should inspect the
  prefix-expression temporary and hidden return-object construction schedule
  before attempting another source variant.

## Refreshed baseline check — 2026-11-02

The previous checked-in assembly listing was stale: the C++ source was newer
than `build/GJXP51/asm/game/platform_gc_dvd_subsystem_suite.s`. I rebuilt the
production ProDG object and ran `tools/fdiff.py` against the current object.
The current result is still 248 target bytes versus 252 candidate bytes,
92.33871% fuzzy similarity, with 4/63 exact opcode matches.

The instruction diff narrows the next source experiment to local string
lifetimes and register allocation. The loop body and exit logic align. The
target keeps the normalized string in `r30` and the prefix temporary in
`r31`; the candidate reverses those roles and emits one extra stack-address
setup. It also resolves the prefix literal through `.rodata` rather than the
named retail literal symbol. `InitAsyncLoad` is unrelated and already reports
100.0% in the current ObjDiff report.

This refresh did not change source or dashboard metrics. The next candidate
should target the normalized-string and prefix-temporary lifetimes, then be
compiled and compared with `fdiff`.

## Const prefix lifetime candidate — 2026-11-02

Tried a branch-local `const x_std::string prefixed = lbl_80258618 + s;`
followed by `s = prefixed`. ProDG emitted the same 252-byte / 63-instruction
diff as the direct assignment (92.33871%; 4/63 exact opcode matches), so the
temporary declaration did not alter allocation. Reverted it and rebuilt the
best-known source. The direct symbol reference to the retail slash literal is
retained; it gives the target relocation name but does not change ObjDiff's
score.

## Return-flow candidates — 2026-11-02

Two additional ProDG candidates were tested and reverted. Returning `s` from
the leading-slash branch and assigning the prefix afterward increased the
function to 296 bytes / 74 instructions (4/74 exact opcodes). Returning an
explicit `x_std::string(s)` copy produced the same 252-byte / 63-instruction
baseline as `return s`; GCC optimized the explicit copy to the same code.
The source was restored and rebuilt, leaving the known 92.33871% baseline.

## Data-pointer lifetime candidate — 2026-11-02

Tried testing the leading slash through a local `const char *normalizedData =
s.c_str()` before prefixing. ProDG again emitted the same 252-byte / 63-
instruction baseline at 92.33871%; the pointer alias was optimized away. The
source is restored and the baseline object rebuilt.

## Branch-local pointer candidate — 2026-11-02

Tried keeping `x_std::string *pNormalized = &s` live through the prefix branch
and returning through that pointer. ProDG emitted the same 252-byte / 63-
instruction result and 92.33871% fuzzy score. The alias was optimized away and
did not change register allocation. Reverted and rebuilt the direct-symbol
baseline.

## Retail literal reference — 2026-11-02

Replaced the `"/"` prefix expression with `lbl_80258618 + s`, declared as an
external C string symbol. The retail DOL confirms that `lbl_80258618` begins
with `/`, and the refreshed ProDG disassembly now uses the same named literal
relocation as retail. The object still measures 252 bytes / 63 instructions
at 92.33871%; local string register allocation remains the dominant diff.
The full `report.json` build completed successfully. No dashboard update was
needed because the exact-match count did not change.

## Root-helper candidates — 2026-11-02

Tested an inline helper returning `lbl_80258618 + filename` and a void helper
that assigned the prefixed string by reference. Both produced 248-byte /
62-instruction bodies, but their refreshed ObjDiff scores regressed to
82.98387% and 82.66129%, respectively. Both were removed; the register and
temporary schedule still differed from retail. The direct prefix expression
remains the best-known source at 92.33871%.

## Copy-initialized return local — 2026-11-02

Changing the local to `x_std::string result = pFilename` and using that name
through normalization produced the same 252-byte / 63-instruction baseline
and 92.33871% ObjDiff result. The source was restored to direct initialization.

## Branch-scoped reference — 2026-11-02

Tried a reference to `s` confined to the prefix branch. ProDG emitted the same
252-byte / 63-instruction baseline (4/63 exact opcode matches); the inner
scope did not affect temporary allocation. Reverted and rebuilt the direct
symbol-prefix source.

## Register-qualified alias — 2026-11-02

Tried `register x_std::string *pNormalized = &s` through the prefix operation
and return. ProDG optimized it to the same 252-byte / 63-instruction baseline
(4/63 exact opcode matches). The source is restored and the baseline object
rebuilt.

## Prefix ABI and local-pointer probes — 2026-11-02

ProDG rejected a direct declaration of the operator's encoded name as invalid
operator syntax. A local `const char *root = lbl_80258618` also compiled to the
same 252-byte / 63-instruction baseline (4/63 exact opcodes). Both probes were
removed; the direct overloaded expression remains in source.
