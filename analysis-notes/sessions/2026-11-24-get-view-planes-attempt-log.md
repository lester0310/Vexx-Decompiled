# `GetViewPlanes` matching attempts — 2026-11-24

## Current result

Retail target: `fn_8000FAF0`, 1,392 bytes / 348 instructions.

The checked-in source currently verifies at **344/348**:

```text
python3 tools/verify_unit.py main/game/view_planes_and_rays --all
FAIL fn_8000FAF0 344/348 first@003c reloc=None/None
```

The four remaining word differences are at `0x03c`, `0x044`, `0x510`, and
`0x518`. They are the two output-reference homes and their reloads: current
source uses stack offsets `+104/+108`, while retail uses `+60/+64`. Other
instructions and function size match.

The best isolated candidate tested in this work session is
`/tmp/view-planes-isolated/frame-after-vectors-pad40/p.cpp`. It is 1,392 bytes
and scores **340/348**. It puts the output pointers in the target `+60/+64`
slots, but has eight differences:

```text
0x03c  0x040  0x094  0x508  0x50c  0x510  0x518  0x51c
```

At entry, it schedules the `r9` copy before the `r8` stack store; retail stores
`r8` first. At `0x94`, it uses `r0` for the frustum mask where retail uses
`r9`. At the tail, pointer reloads are hoisted around the output stores.

## Approaches tested

All candidate compiles were isolated under `/tmp`; none changed the repository
source.

- **Direct baseline and aliases:** the checked-in source is 344/348. Local
  pointer aliases and reference aliases for `BotD`/`LftD` did not change that
  score. Reordering their final scalar assignments changed the result to
  337/348 or worse.
- **Output-pointer frame:** an outer frame containing YFOV, `BotD`/`LftD`
  pointers, and 40 reserved bytes gave the correct `+60/+64` pointer slots and
  a 224-byte stack frame, but scored 340/348. Output-order permutations,
  swapped field initialization, volatile pointer fields, and reference-member
  forms did not improve it.
- **Frame variants:** using only one frame pointer produced a 1,396-byte
  function. Aggregate initialization produced 1,428 bytes. Array and union
  encodings of the two pointer fields remained 340/348. Constructor-based
  initialization also remained 340/348.
- **Helper shape:** passing YFOV by reference and moving it into the caller
  frame is part of the best candidate. Reordering the helper parameters,
  changing YFOV to a pointer, and identity/capture helpers did not improve the
  score. A helper returning an `LftN` pointer made the function 1,412 bytes;
  output-store dependency helpers scored 330/348.
- **Flags and register hints:** condition-expression variants and a local
  dirty-flags scalar remained 340/348. A 16-case combination sweep of
  standard `register` hints on existing scalar and point-pointer locals left
  the baseline at 344/348. A separate `register` hint on the `LftN` output
  pointer left the frame candidate at 340/348.
- **YFOV storage:** replacing the helper's padded struct with arrays of 1, 5,
  7, 11, and 12 radians produced scores between 322/348 and 344/348. Arrays
  of 11 and 12 stayed at 344/348. Moving a plain YFOV frame into the caller
  produced a 1,376-byte function.
- **Helper padding:** padding sizes 0 through 40 were compiled. With no
  padding, the compiler used `+60/+64`, but reduced the stack frame to 184
  bytes and scored 326/348. Sizes 4 through 36 scored 322/348. Padding 40
  restored the 344/348 baseline.
- **Live `LftN` pointer:** placing a normal or register-hinted `LftN` pointer
  between frame setup statements and using it for the output copy remained
  340/348.

The isolated corpus contains thousands of generated source variants; the
selected results above are the individually recorded representative shapes,
not a claim that every file in that corpus was independently reviewed.

## Compiler-dump finding

RTL / allocator dumps were generated directly with the repository's ProDG
3.9.3 compiler into `/tmp/planes-base.i.*` and `/tmp/planes-cand.i.*`. In the
baseline, `BotD` and `LftD` parameter pseudos remain live through the output
stores and spill to `+104/+108`. In the close candidate, frame-field accesses
let the compiler store the incoming `r8`/`r10` directly at `+60/+64`; combine
then removes the separate parameter-copy pseudos. That change in source shape
also changes the entry scheduler order and the output reload schedule.

The no-padding experiment confirms that reducing the helper's frame can move
those homes to `+60/+64`, but it also shrinks the whole frame to 184 bytes and
shifts saved-register and incoming-argument offsets. The unresolved task is to
keep the ordinary parameter spill behavior while obtaining the retail
`+60/+64` slots and retaining the 224-byte frame.

### Follow-up: why the no-padding score drops

The no-padding candidate's **326/348** score is not evidence that ObjDiff
stopped matching the function body. Its 22 differing words are concentrated
in frame-dependent instructions: stack allocation/save setup, incoming
stack-argument offsets, and the matching epilogue restores. The remaining 326
words match, including the body scheduling and output-pointer spill/reload
behavior. The no-padding `.flow` dump reports output-reference pseudos 87 and
89 each used twice and live across 14 calls; the `.greg` dump's first spill
decisions are insns 15 and 19. Thus those two parameter pseudos still exist
in this experiment. Their final slot placement changes when the helper's
40-byte reserve no longer contributes to the function frame.

The candidate frame shrinks from 224 to 184 bytes. That changes stack-relative
addresses throughout the prologue and epilogue and for incoming stack
arguments, producing the 22 differences even though the middle body remains
identical. The two output slots move to the retail `+60/+64`, but this alone
does not restore the retail frame or make the candidate promotable.

The ProDG compiler does not provide a usable post-reload `.flow2` dump for
this unit: the normal `-dr -dg -dl -df -dc` invocation succeeds and writes
populated `.rtl`, `.greg`, `.lreg`, and `.flow` files, but `.flow2` remains
zero bytes; the composite `-dF` option also leaves it empty. Therefore these
dumps establish the live output spills and the frame-size effect, but do not
establish whether other transient spill gaps are removed after reload. No
sibling source search found another `reserved[...]` frame reserve; related
view units use different YFOV arrays/frames, so they do not establish a shared
40-byte reservation convention.

### Follow-up: post-spill summary, sibling frames, and flag diagnostics

The complete no-padding `.greg` spill section contains many allocator spill
decisions, not only the initial output-reference spills: its `Spilling for
insn` lines run from insns 15/19 through later insns up to 942, with repeated
`Spilling reg 65` and a few `Spilling reg 0` / `Spilling reg 9` entries. The
`.greg` register-disposition table omits pseudos 87 and 89, consistent with
their being stack-spilled, while `.flow` says each is used twice across 14
calls. The final no-padding assembly has `stw 8,60(1)` and `stw 10,64(1)` and
reloads from those offsets, but its frame is `stwu 1,-184(1)`. The dump does
not label later spill slots with final offsets or say which spill requests
reuse slots, so the large spill count alone cannot account for 40 bytes of
surviving frame allocation. `.flow2` remains zero bytes; whether caller-save
or secondary-memory allocations leave an unused gap is still unproven.

Sibling retail objects show a suggestive pad/FPR-size correspondence, but no
shared spill-before-gap pattern:

| Function/source shape | Source reserve | Retail frame/save evidence |
|---|---:|---|
| `GetViewPlanes` | 40 B | 224 B; saves f27–f31 (40 B); `stmw r14` at `+112` |
| `GetScreenRay` (`fn_80010060`) | 24 B (`pad[6]`) | 104 B; saves f29–f31 (24 B); coefficient locals at `+24..+36`; `stmw r28` at `+64` |
| `LookAt` (`fn_8000F160`) | 24 B (`char pad[24]`) | 128 B; saves f29–f31 (24 B); `stmw r27` at `+84` |
| `SphereInView` (`fn_800111B4`) | 40 B (`pad[10]`, after two floats) | 120 B; saves f27–f31 (40 B); saves r31 at `+76` |
| `GetViewEdges` (`fn_8001020C`) | 28 B (`YFOV[7]`) | 120 B; saves f29–f31 (24 B); `stmw r22` at `+56` |
| `GetProjection` (`fn_8000F944`) | no matching synthetic reserve identified | 88 B; saves f30–f31 (16 B); `stmw r27` at `+52` |
| `view_box_tests` (`fn_800106A0`) | unrelated large local frame | 456 B; saves f30–f31 (16 B); `stmw r19` at `+388` |

For `GetScreenRay`, local data occupies `+8` and `+24..+36`; the 24-byte
unused area is `+40..+63`, immediately before the GPR save area. For
`GetViewPlanes`, the no-padding output-reference spills occupy `+60/+64`, and
the otherwise untouched `+68..+111` region precedes the GPR save area at
`+112`. The sibling prologues inspected do not show analogous reload-generated
parameter spills immediately before an unused 24/40-byte gap. The equal pad
and FPR-save sizes in four examples support padding as frame shaping, but do
not prove that saved FPRs cause the local reserve or identify who allocated
the `GetViewPlanes` gap.

A diagnostic compile sweep on the **0-padding preprocessed source** found:

| Flags | Frame | Output spill homes |
|---|---:|---|
| `-O2 -G0` | 184 B | `+60/+64` |
| `-O2 -G0 -fcaller-saves` | 184 B | `+60/+64` |
| `-O2 -G0 -fno-gcse` | 184 B | `+60/+64` |
| `-O2 -G0 -fschedule-insns` | 184 B | `+60/+64` |
| `-O1 -G0` | 160 B | `+68` for first output store; other layout differs |
| `-O0 -G0` | 120 B | substantially different code/layout |

The broad individual toggle sweep also tested `-O3`, `-Os`, frame-pointer
toggles, both scheduling passes, regmove, strength reduction, expensive
optimizations, rerun CSE/loop optimizations, strict aliasing, fast math,
exceptions, and inline-functions toggles. Every accepted flag with `-O2`
retained the 184-byte frame; none produced the 224-byte frame with both
`+60/+64` stores. `-fno-omit-frame-pointer` changed the output spill pattern;
the optimization-level changes (`-O1`, `-O0`) changed the layout and shrank
the frame. This is an individual toggle sweep, not every combination or every
possible target option. The compiler advertises only `-malign-functions=` as
an `-m` option here, which does not target this frame layout. Neighboring
view-unit build rules use the same ProDG 3.9.3 target flags.

### Follow-up: natural source-expression variants

Three natural expression changes were compiled from copies of the no-padding
preprocessed source. Replacing the six expanded plane-distance dot products
with `vector3::Dot` kept the 184-byte frame and `+60/+64` spills, but changed
function size from 1,392 to 1,384 bytes. Replacing the output-reference
frustum helper with direct reads of the cached SX/SY fields kept both spill
homes but reduced the frame to 168 bytes. Constructing `FarPt` and `NearPt`
with vector constructors instead of default construction plus `Set` kept the
184-byte frame and spill homes, but scored 306/348. Replacing all normal
component stores with vector constructor assignments increased the frame to
200 bytes but removed the two spill stores and produced a 1,536-byte function.
Changing `Eye` construction to default construction plus `Set` kept the 184-
byte frame, `+60/+64` spills, and 326/348 score. None of these variants
reproduced the 224-byte frame while retaining the ordinary parameter spills.

### Follow-up: paired-single switch reproduces the exact retail unit

The v1.79 native ProDG 3.9.3 `cc1plus` accepts `-mps-float`; the option is not
listed in its short target-help section, but the binary contains the paired-
single target strings and `no-ps-float`. Compiling the zero-padding `.i` with
the normal `-O2 -G0` options plus `-mps-float` changes the frame from 184 to
224 bytes, shifts the five FPR saves to `+184..+216` and `stmw r14` to `+112`,
and leaves `BotD`/`LftD` stores at `+60/+64`. After assembling and normalizing
the function symbol, the relocation-aware check reports:

```text
OK fn_8000FAF0 348/348
```

This is the first exact candidate in the experiments and strongly identifies
paired-single mode as the missing frame-layout behavior behind the 40-byte
increase. The project's generated `ninja -t commands` for
`view_planes_and_rays.cpp` does not include `-mps-float`; neither do the
neighboring `AudioInstance.cpp` rules. The stock wrapper invocation could not
be independently exercised in this environment (`tools/wibo` returned `Bad
system call` for the Windows ProDG front end), so the exact diagnostic result
is established with the native v1.79 `cc1plus`, not yet the configured
Windows-front-end path.

Three complete non-view `AudioInstance` retail functions were also inspected.
With two saved FPRs each, `QueueInstance` has local stack references through
`+84` and starts `stmw` at `+92`; `UpdateInstancePlayStatus` has a stack spill
at `+212` immediately before `stmw` at `+216`; and `FillPlayingList` has local
references through `+60` before `stmw` at `+68`. They show no repeated
16-byte empty gap below the GPR-save area. This makes the observed gap a
view-function/source-shaping issue in these examples, rather than a universal
visible gap in retail prologues. It does not by itself establish whether the
retail build enabled paired-single mode globally or whether an equivalent
compiler configuration produced the same frame behavior.

Per `AGENTS.md`, production build flags must not be changed to force a match.
Therefore `-mps-float` remains a diagnostic finding; the checked-in source,
build configuration, dashboard, promotion metadata, and commit state were not
changed as part of this experiment.

## Promotion status

No source or configuration change was promoted. The exact verifier still
fails, so the DOL hash gate, asmcheck, dashboard regeneration, and commit were
not run for this unit. The pre-existing edit to
`analysis-notes/decomp_progress_dashboard.html` was left untouched.

Related generated bundle: [view-planes-and-rays-stub-bundle-2026-11-24.md](../runs/sessions-bundles/2026-11-24-view-planes-and-rays-stub-bundle.md).
