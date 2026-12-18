# String lifecycle candidates: Astra handoff

Prepared three ABI-level C++ candidates, each with its own source split and
NonMatching configuration entry. Existing callback declarations are reused in
x_string_lifecycle.hpp. Exact constructor/Delete symbol names were checked in
the emitted ELF symbol tables. No assembly body or binary patch is used.

| File | Original bytes | Candidate bytes | Initial objdiff similarity |
| --- | ---: | ---: | ---: |
| x_string_delete.cpp | 116 | 116 | 78.965515% |
| x_string_copy_ctor.cpp | 168 | 180 | 74.5% |
| x_string_cstr_ctor.cpp | 180 | 192 | 79.0% |

Candidates preserve the recovered paths: sentinel identity in Delete, current
release callback/fallback and final sentinel reload; deep-copy allocation and
source-field reload in the copy constructor; null-input handling and early
sentinel initialization in the C-string constructor. Both constructors preserve
length+10 capacity, length+19 allocation and length+1 copy. Initialization uses
two 32-bit metadata words; no complete class definition is asserted.

Validation: original-toolchain compilation succeeded, emitted public and external
symbols inspected, initial comparison retained in
 evidence/string-lifecycle-initial-report.json. Full ninja build with these units
NonMatching passes the original DOL SHA-1 gate. Linked source progress remains
39,640 bytes / 123 functions / 67 units. No native ownership API is introduced;
host behavioral equivalence has not been tested in this preparation stage.

Next model: Luna. Compare original/source instructions, tune one function at a
time, inspect emitted symbols as well as objdiff, and enable Matching only after
exact comparison. Verify the full DOL hash after enabling any candidate. Escalate
the specific difference to Sol after 3–5 unsuccessful attempts. This baseline
compile is preparation, not an exhausted matching loop. After this cluster is
linked, record actual totals in the step-six checkpoint (target: 40,104 bytes,
126 functions, 70 units).

## Luna iteration 1

Explicitly separated the null-input path in the C-string constructor, preserving
its required sentinel initialization before return. The revised source compiled,
but objdiff similarity fell from 79.0% to 69.888885%; Delete remains 78.965515%
and copy constructor 74.5%. All three remain NonMatching. Full ninja build passed
with current DOL progress 39,640 bytes / 123 functions / 67 units. Do not enable
any of these candidates yet. Continue Luna iterations against assembly, and after
3–5 failed attempts on the same divergence escalate that function to Sol.

## Luna iteration 2

Reversing the callback branch structure made Delete exact. It is now Matching,
linked, and included in a passing full ninja SHA-1 check. The copy constructor
improved from 74.5% to 77.71429%; the C-string constructor improved from the
iteration-one 69.888885% to 72.888885%. Both remain NonMatching. Current totals:
39,756 matching bytes / 124 functions / 68 linked units. Report snapshot:
evidence/string-lifecycle-iteration-two-report.json.

Next: continue Luna on the two constructors. In particular, match allocator
callback/fallback block placement and setup instruction ordering separately.
The Delete branch-order lesson is confirmed. Escalate a constructor to Sol after
3–5 further failed attempts on the same unresolved instruction pattern.

## Luna iteration 3

Factored the allocation callback/fallback dispatch into a shared helper in both
constructors. This compiled but was not useful: copy constructor reached 78.2619%
(up from 77.71429%), while C-string constructor fell to 70.48889% (from 72.888885%).
Both remain NonMatching. Delete remains an exact linked match at 116 bytes. The
latest pre-link objdiff snapshot is /tmp/life-iter3.json; the linked DOL remains at
the last verified 39,756 bytes / 124 functions / 68 units. Next Luna iteration
should focus on constructor prologue/control-flow and the target's callback branch
layout. After 3–5 failed attempts on one repeated instruction pattern, escalate
that function to Sol.

## Luna iteration 4

Replaced the helper dispatch with a direct conditional expression. Similarity fell
to 74.5% for the copy constructor and 69.888885% for the C-string constructor.
Both remain NonMatching; Delete remains exact and linked. The four iteration
scores demonstrate this dispatch-source search has not resolved the constructor
control-flow difference. Full ninja hash verification is run after this note.
Per routing policy, send the remaining constructor differences to Sol now; resume
Luna after identifying a source-level explanation or candidate transformation.
