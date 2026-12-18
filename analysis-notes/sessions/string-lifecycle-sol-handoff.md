# Sol constructor analysis and handoff

Both constructor candidates remain NonMatching. Latest objdiff similarity:
copy constructor 95.809525%; C-string constructor 90.55556%. Delete remains exact
and linked. Full ninja build passes the original DOL SHA-1. Linked progress is
39,756 code bytes, 124 functions, 68 source units.

## Changes and diagnosis

- Introduced an explicit two-word StringBufferHeader in x_string_lifecycle.hpp.
  This names established length/capacity fields and the start of character storage.
  The trailing characters[1] is a target layout marker, not a complete portable
  variable-length allocation abstraction.
- Computed request as capacity+9, giving the same length+19 arithmetic but a shared
  request value for both callback paths. This removes repeated argument setup.
- Bound the temporary allocation-result pointer to the target return register r3,
  preserving the lifetime used in the original. This emits no inline instruction.
- Restored the C-string constructor's if(length) body and common return, improving
  branch structure relative to the previous early-return candidate.
- Used chained zero initialization. Remaining mismatches include zero-value
  register selection, store/argument scheduling and corresponding code size.

The prior notes claiming callbacks skipped setup or null input reached an invalid
path were not established. ELF .rela.text has R_PPC_REL14/REL24 branch relocations;
the raw disassembler's displayed targets were misleading before relocation.
Use relocation-aware objdiff and readelf -rW (or linked addresses) to reconstruct
those branches. Do not “fix” semantics solely from unresolved display labels.

## Next matching batch

Use Luna for small source-expression and initialization-order variations based
on these improved candidates. Inspect exact function size, emitted symbols,
relocation-aware branch structure and objdiff. Keep NonMatching until exact;
then enable each independently and run the full DOL checksum. No behavioral
claim beyond static source recovery was tested on a native runtime here.

Latest evidence: evidence/string-lifecycle-sol-report.json. Candidate sources:
x_string_copy_ctor.cpp and x_string_cstr_ctor.cpp. Expected lifecycle-complete
linked checkpoint is still 40,104 bytes / 126 functions / 70 units.

## Luna follow-up

The first post-Sol refinement pass tried explicitly sequencing the copy
constructor's header writes. The candidate fell from 95.8095% to 82.8571%, so
that experiment was reverted. A volatile-store variant reached 88.5714% and was
also discarded. The preserved copy candidate remains 95.8095%; the C-string
candidate remains 90.5556%. Both remain NonMatching and unlinked.

The C-string disassembly indicates remaining differences around initialization
store order and duplicate zero-register setup. Do not interpret raw branch labels
as resolved targets; use its `.rela.text` entries. Latest object-diff snapshot:
`evidence/string-lifecycle-luna-followup-report.json`.

The full link and original DOL SHA-1 check pass. Current linked checkpoint is
39,756 code bytes / 124 functions / 68 units, with 68 of 70 configured game units
linked; the two constructors account for the remaining 348 bytes / 2 functions.

## Exact lifecycle completion

Both constructors now match 100% and are configured Matching. Using an explicit
unsigned zero for both length and character initialization removed the redundant
zero load. Binding the copy constructor's zero temporary to r9 also reproduced
its pointer register allocation. The C-string constructor required no additional
register binding. These are source expressions and register hints, with no inline
instruction body or binary patch.

Full ninja link and original DOL SHA-1 check pass. Linked progress is now 40,104
code bytes / 126 functions / 70 source units (1.64% of total DOL code). All 70
configured game units match; this does not represent the whole game recovered.
Evidence: evidence/string-lifecycle-exact-report.json. The lifecycle cluster is
complete. Next: inventory and select the next bounded string ownership/mutation
cluster, then recover its semantics before another compilation pass.
