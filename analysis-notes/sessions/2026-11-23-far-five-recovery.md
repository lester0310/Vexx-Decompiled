# Five far-match recoveries — 2026-11-23

All five units were worked on; **zero whole units were promoted**. The four
empty routines now contain full scalar C++98 reconstructions. This is source
recovery progress, with the limitations below, rather than certified gameplay
equivalence or exact matching. Configure and split definitions were unchanged.

| Unit | Previous approximate ObjDiff similarity | Current ObjDiff similarity | Strict result |
| --- | ---: | ---: | --- |
| `view_math_suite` | 0.04% | 74.17408% | Multiple function size/instruction failures |
| `fn_80164168` | 0.09% | 27.335773% | 4,392 / 4,372 bytes |
| `fn_8018b1a8` | 0.07% | 52.5625% | 5,912 / 5,760 bytes |
| `fn_8018ca1c` | 0.13% | 50.039684% | 3,128 / 3,024 bytes |
| `fn_8018d5ec` | 0.06% | 29.667933% | 5,680 / 6,324 bytes |

Similarities are ObjDiff fuzzy scores, **not exact matched-byte percentages**.
The retained `analysis-notes/runs/candidates/far-five-2026-11-23/verification.json`
records final source digests, strict output, report measures, and DOL hashes.
The complete-unit counter remains 1,434 and complete code remains 183,760
bytes. ObjDiff recognizes one additional matching 72-byte function (the view
cleanup helper), bringing reported matched code to 188,028 bytes. This does not
make its containing suite a Matching unit.

## Binary analysis

Original input was `orig/GJXP51/sys/main.dol`. The installed Ghidra 12.2 and
Gekko/Broadway language were used with the project's 10,714 declared seeds;
all seeds were mapped, with 10,713 functions created and one existing. The
GameCube loader requested a GUI in headless mode, so the original DOL's 18
possible initialized sections were copied to their virtual-address offsets in
a raw memory image at 0x80003100–0x80321580. Gaps were zero filled. Decompiled
exports are under the candidate directory's `ghidra/` subdirectory. This was a
local CLI fallback, not a connected REA Evidence record. A CodeWarrior
demangler analyzer raised an error; the target pseudocode exports succeeded.

Retail `objdump -dr -M gekko` listings are authoritative for instruction and
paired-single interpretation. Generic `objdump -dr` misidentifies some paired
single instructions as instructions from newer PowerPC variants. The Ghidra
exports have incomplete ABI inference and paired-single/GQR warnings and were
cross-checked against the instruction listings.

## Math-suite recovery and symbol audit

The old source emitted 31 text functions for 15 retail entries. Helper and
out-of-unit method bodies now use inline definitions, the emitted functions
follow retail order, and `tools/sym_fixups.json` maps their compiled spellings
to the observed retail entries. The final object has exactly the same 15 text
symbol names as the retail slice. These renames change identity, not code
bytes, and do not constitute matching evidence.

| Retail entry | Recovered body |
| --- | --- |
| 0x8000EAD0 | Pivot |
| 0x8000F160 | LookAt |
| 0x8000F3B8 | SetMatrix |
| 0x8000F4F8 | GetW2VMatrix |
| 0x8000F7F0 | GetV2WMatrix |
| 0x8000F944 | GetProjection |
| 0x8000FAF0 | GetViewPlanes |
| 0x80010060 | GetScreenRay |
| 0x8001020C | GetViewEdges |
| 0x80010508 | Sphere/frustum intersection (SphereInView) |
| 0x800106A0 | OrientedBBoxInView |
| 0x80010FAC | BBoxInView |
| 0x800111B4 | Sphere strict-containment rejection |
| 0x80011350 | HorizLookAt |
| 0x8001166C | Clear first word; conditional delete |

The previous PointInView guess at 0x80010508 was incorrect: retail consumes a
radius in f1. The SphereInView body now occupies that entry. The second sphere
routine at 0x800111B4 was absent and is now reconstructed separately; it
returns rejection for a sphere that is not strictly contained by the near/far
and adjusted side-plane tests. PointInView remains an unused inline helper.
Other body recovery changes follow explicit retail stores: LookAt writes basis
columns, keeps positive forward Z, and does not separately normalize X;
SetMatrix copies translation into world position and dirties 0xFF;
GetV2WMatrix uses direct affine translation additions; cleanup clears four
bytes and deletes only when flag bit zero is set.

The suite still has significant unresolved source shapes, constant ownership,
register allocation and instruction differences. The standalone strict checker
reports the cleanup helper as 17/18 because it compares an absolute section
branch addend across shifted function offsets; ObjDiff resolves that branch
and reports 72 matched bytes. The checker was not weakened or modified, and
the whole suite remains NonMatching.

## Verification and boundaries

- Full production Ninja build and ObjDiff report: pass.
- `sha1sum -c config/GJXP51/build.sha1`: pass;
  `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
- Compiler-based asmcheck: all five units have **0 asm instructions**.
- The four new standalone routine bodies pass host C++98 pedantic syntax
  checks. The suite's host behavioral harness uses `-std=c++98`; adding
  `-pedantic-errors` rejects a pre-existing trailing enum comma in shared
  `view.hpp`, which this batch did not edit.
- All five strict unit checks were run; all fail, as retained in the manifest.
- `fn_8018b1a8_behavior.py`: 80 deterministic cases against a retail Gekko
  instruction interpreter; maximum absolute error 2.3935e-7.
- `fn_8018ca1c_behavior.py`: 80 analogous cases; maximum error 2.3842e-7.
  Math/collision hooks are stubbed; dirty transform callbacks and GameCube
  runtime behavior were not exercised.
- `fn_8018d5ec.math-test.cpp`: host inverse/rotation/normalization invariant
  checks pass. These do not establish complete routine equivalence.
- `view_math_suite.math-test.cpp`: focused host checks pass for LookAt basis,
  SetMatrix position/flags, camera cache, cleanup flags, sphere intersection,
  and strict-containment boundaries. Clean and coordinate conversion are
  stubbed; these checks are not a complete suite equivalence proof.
- Dashboard regenerated from the final report.

The three actor-matrix routines contain retail paired-single blocks replaced
with scalar C++98 products. Exact compilation of those blocks remains an open
source/toolchain problem under the no-assembly rule. `fn_80164168` has no such
matrix blocker; its frame, saved condition register, register allocation and
instruction scheduling differ. It is five instructions longer, but that
small size difference must not be mistaken for a near-exact instruction match.

See the individual `fn_80164168`, `fn_8018b1a8`, `fn_8018ca1c`, and
`fn_8018d5ec` dated evidence notes for detailed routine boundaries.
