# Counted assignment and resize: semantic handoff

The constructor/Delete cluster is complete and linked: 40,104 bytes, 126 functions,
70 units. This next bounded cluster adds 552 bytes and three functions. Evidence is
original-address disassembly in evidence/string-region-original.s. This is static
recovery, not a runtime validation or a matching claim.

| Routine | Range (end exclusive) | Bytes | Proposed source |
| --- | --- | ---: | --- |
| fn_80015E00 | 80015E00–80015ED8 | 216 | x_string_assign_count.cpp |
| assign__Q25x_std6stringFUic | 80015ED8–80015FAC | 212 | x_string_assign_fill.cpp |
| resize__Q25x_std6stringFUic | 80016020–8001609C | 124 | x_string_resize.cpp |

## Recovered behavior

`fn_80015E00` takes object in r3, source pointer in r4, count in r5, and returns
object in r3. It behaves as counted byte assignment. Keep its existing symbol;
its original C++ method name is not established. Zero count calls resize(0, 0).
Nonzero count reads capacity at data-4. Capacity zero or capacity<count triggers
Delete followed by a new allocation of count+19 bytes. The new header holds
capacity=count+10, length=0 and first byte=0. Allocation callback/fallback behavior
is the same as the exact constructors. Sufficient capacity is retained.

Before copying, it stores length=0, reloads the destination pointer, copies exactly
count bytes with x_memcpy_pointer, reloads again, writes data[count]=0, reloads
again and stores length=count (80015E80–80015EA8). Preserve these reloads initially.
It does not scan for a terminator and it has no source-null or alias check.
A source inside the old buffer can be freed by Delete before copying if growth
is needed; do not introduce an alias-safe temporary or claim supported self-copy.

`assign(count, char)` has the same capacity/replacement policy and returns object.
Zero count also calls resize(0, 0). For nonzero count it resets length, calls
x_memset(data, character, count), writes the terminator and then stores count.
The character arrives in r5; preserve the char signature and existing x_memset
prototype rather than adding a speculative sign extension instruction.

`resize(count, char)` compares old length and count unsigned (80016044). Growth
calls reserve(object, count), then fills exactly count-old_length bytes starting
at the reloaded data+old_length. It terminates at count and stores the new length.
Shrink only terminates and stores length; equal length performs no write and no
call. Its body does not establish an object return value; use void initially.
The zero-count assignment paths therefore retain allocated capacity, including
when the old length is already zero. They do not invoke reserve(0).

All count/header arithmetic is 32-bit. No allocation-failure handling or overflow
check is visible in these routines. The metadata layout and sentinel contract
remain as documented in sessions/string-storage-step-three.md.

## Dependencies and compilation handoff

Delete, allocation callbacks, x_memcpy_pointer and x_memset already have recovered
source. reserve at 80014EA8 remains an assembly dependency; it need not be recovered
to independently link these three routines. Its invalid/null-state path is outside
this batch. Recover resize first, then fill assignment, then pointer assignment.
Use separate function-aligned splits and literal extern-C ABI identifiers, following
the exact lifecycle sources. Keep each candidate NonMatching until objdiff is exact.

For allocation initialization, reuse the successful constructor formulation:
explicit unsigned zero used for both header length and first character; if needed,
bind allocation result to r3 and zero to r9 as in the copy constructor. Do not copy
register hints into unrelated paths without an object-code comparison.

Candidate semantic sketches are in evidence/string-mutation-candidates.cpp.txt.
They are deliberately not configured source units. Next is Luna compilation and
objdiff refinement, escalating one unresolved difference after 3–5 failed attempts
to Sol. After independent exact matches, enable Matching and check the full DOL
SHA-1. If all three match, expected checkpoint: 40,656 bytes / 129 functions /
73 linked source units. No build was necessary for this analysis-only handoff.

## Sol resize lifetime refinement

The growth path must reload object data after reserve and after x_memset, while
shrink can use the initial pointer. A cached pointer extending through the fill
call either caused an unnecessary saved register or encouraged the compiler to
merge terminator blocks. Moving each length update into its own growth/shrink
branch gives the optimizer different block boundaries; it can share the final
metadata update while retaining more of the target layout. The equal case falls
through without a separate early-return comparison. Removed speculative volatile
stores and bound the old-length temporary to r30, following its observed lifetime.
This source improves objdiff from 85.3226% to 93.5484%, still NonMatching.
No native runtime behavior was tested. Next: Luna for the remaining register and
instruction scheduling differences. Current evidence: evidence/resize-sol-report.json.

## Compiler scheduling follow-up

A destination temporary and an inline helper with count/value source arguments
reordered both compile to the same 93.5484% candidate. The helper and temporary
were discarded. Earlier explicit r4/r5 locals likewise did not change instruction
order. Current remaining visible instruction difference is the interchange of
`mr r4,r28` and `subf r5,r30,r31` before x_memset. These operations are independent;
local source sequencing does not constrain backend scheduling here. Matching is
still unproven and resize remains NonMatching. Next investigate the compiler's
pre-scheduling RTL/assembly output and the unit's exact flags rather than repeat
these equivalent expression rewrites. Do not use instruction patches or change
shared build flags merely to raise this score.

## Intermediate-output inspection

ProDG identifies its backend as GNU C++ 2.95.3 SN BUILD v1.76. Resize uses the
standard game flags, with no per-unit override: -O2 (duplicated by base/game
configuration), -G0, -x c++, TARGET_GC, NDEBUG and normal include/version defines.
The compiler supports -S -da -fverbose-asm. Captured dumps and annotated assembly
are in evidence/resize-compiler/. Production build flags were not changed.

The first scheduling pass already chooses the observed wrong order. In its block
1, instruction 40 (destination load) and 46 (value move to r4) issue at cycle 3;
instruction 48 (count subtraction to r5) issues at cycle 4; instruction 44
(destination addition) follows at cycle 5. Global-register allocation preserves
that order. Thus this is not introduced solely by final register allocation.
The count subtraction initially exists as a pseudo-register calculation, then
is folded into call-argument setup. The temporary's source declaration order
therefore does not force the final schedule. Both scheduling passes are enabled
by -O2, along with interblock/speculative scheduling.

Current match remains 93.5484%, NonMatching. Next experiment should target the
count calculation's dependence/lifetime before scheduling (or compare diagnostic
scheduler dumps for a controlled variant). Do not blindly add register hints or
change shared flags. No runtime tests or new full-DOL checksum run were performed
for this inspection-only step.

## Count lifetime investigation

Initial RTL gives fill_count a distinct pseudo-register (87) before the destination
load. The call expansion subsequently copies it to r5 after setting r4. Optimization
folds the subtraction into that r5 assignment, removing the original separate
calculation. Thus moving its source declaration alone cannot preserve an earlier
subtraction. A pointer-difference formulation folds to the same 93.5484% schedule.
Binding requested length to r31 instead of binding old length to r30 regresses to
88.1613%; restored the 93.5484% source. Neither experiment is retained.
A useful next diagnostic is isolating the optimization pass that folds the count
pseudo into r5, using per-invocation diagnostic flags and comparing the intermediate
instruction dependencies. No production flags have changed.

## Identified folding pass: RTL combine

The last dump before combination (`x_sA5E9.TMP.flow`) still contains instruction
36 computing pseudo-register 87 as new_length-old_length, followed later by
instruction 48 copying pseudo 87 to hard register r5. The first dump showing the
fold is `x_sA5E9.TMP.combine`: instruction 36 becomes NOTE_INSN_DELETED, while
instruction 48 directly sets r5 to the subtraction. This identifies RTL combine
as the folding pass, before regmove and the first instruction scheduler. Earlier
cse2 also retains both instructions, so this is not merely inferred from final
assembly or from the scheduler's output. The first scheduler then places the
independent value move ahead of the combined subtraction.

Next focused experiment: preserve a meaningful second use of the count in the
source so combine cannot trivially substitute its sole use; inspect the resulting
combine/sched dumps and discard candidates that add instructions or alter valid
resize behavior. Shared compiler flags remain unchanged. This inspection adds no
new match; resize remains NonMatching at the established 93.5484% checkpoint.

## Count second-use experiment

Used old_length+fill_count as the growth terminator index, giving fill_count a
second semantic use after x_memset. Compiled code retains the subtraction result
in callee-saved r29 across the call and copies it into r5 for the call. Thus the
single-use substitution is avoided in the emitted code, but this extends both
count and old-length lifetimes, adds a saved register, increases the frame to
32 bytes and the function to 132 bytes, and adds a post-call addition. Similarity
regresses to 84.3226%. Reverted to the 93.5484% source. A second use across the
fill call is unsuitable for reproducing this original routine's register pressure.
Next analysis should seek a pre-call dependence that does not extend a temporary
across x_memset; no new Matching flag or production build flags were changed.

## Pre-call dependency experiment

Derived destination as data+new_length-fill_count. This uses count before the
call and needs no lifetime after it, but the optimizer reduces the destination
to data+old_length and emits exactly the prior instruction sequence (93.5484%).
Restored the simpler source. No useful dependency was retained by this variant.
Further algebraically equivalent address rewrites are unlikely to constrain the
scheduler if simplification removes their dependence before scheduling. Next
investigate call declaration/inlining context or scheduler tie-breaking with
intermediate dumps, rather than preserving an artificial dependency with extra
instructions. Resize remains NonMatching.

## Call declaration / inlining context checked

Resize includes x_memory.hpp via x_string_lifecycle.hpp. Its only visible x_memset
declaration is `void *x_memset(void *, int, int)`, with ordinary external linkage;
the body is in separately compiled x_memory.cpp and is not available for inlining.
The build invokes ngccc independently per unit, with no link-time optimization.
The captured call uses the return-value call RTL pattern even though r3's result
is unused. A diagnostic exact-ABI declaration with void return emits the same
93.5484% score, so return-value modeling did not fix this scheduling difference.
Discarded that diagnostic declaration and restored the existing shared prototype.
The prior inline wrapper experiment likewise did not change the schedule. The
unrelated char-argument placeholder in AudioInstance.cpp is not visible to this
translation unit and does not establish x_memset's original signature.

Next useful diagnostic: compare instruction-scheduler priorities and ready-list
selection for the count subtraction versus r4 move. Avoid further duplicate
prototype or wrapper experiments, which have now produced identical output.

## Scheduler ready-list / priority inspection

At cycle 3 after reserve, the first scheduler reports ready instructions 48
(count subtraction), 46 (character move), and 40 (destination load). It issues
40 and 46 in cycle 3, leaving 48 for cycle 4. Both 46 and 48 feed the fill call;
there is no dependence requiring 46 before 48. Instruction 46 has a REG_DEAD
annotation for the character pseudo, whereas 48's old-length operand remains
live for destination addition 44. Choosing 46 first therefore ends a pseudo's
lifetime earlier; register-pressure preference is a plausible explanation, not
established as the backend's exact tie-break rule by these dumps.

The installed compiler rejects -fsched-verbose=5, so numeric priorities and
explicit tie-break traces are unavailable through that option. Compiler scheduler
source is not included in the installed toolchain. Do not claim a proven numeric
priority relationship from ready-list order alone. Production files and flags
were unchanged by this inspection. Next bounded diagnostic: use the character
again before the call in an equivalent expression, inspect whether its REG_DEAD
position and scheduler selection change, and reject any extra instructions.

## Additional pre-call character use

Tested zero/nonzero character branches, each calling x_memset with equivalent
arguments. This makes the count subtraction precede the character comparison,
but retains the comparison, two call paths and extra branches. Function size
increases from 124 to 160 bytes and similarity falls to 62.4194%. Restored the
93.5484% candidate. The experiment changes scheduling but fails the instruction
count constraint. Stop this family of artificial-use rewrites. A productive next
batch is the two already analyzed assignments, retaining resize as NonMatching
and linking their calls to the original routine until resize is exact.

## Counted assignment source pass

Added isolated NonMatching candidates for fn_80015E00 and
assign__Q25x_std6stringFUic. Current object similarities are 93.8889% (216 bytes)
and 93.7736% (212 bytes), respectively. The resize unit remains NonMatching at
93.5484% (124 bytes). The candidates preserve observed growth allocation, delete,
metadata reset, copy/fill, terminator and length stores. These initial candidates
are based on static disassembly; alias-sensitive source behavior has not been
runtime tested. Next refine each match independently with Luna.

## Chained zero-expression refinement

Reversed the assignment expression to `base->characters[0] = (base->length = 0)`.
The compiler now uses one zero load for both fields, and the allocation setup
matches the target store order and object pointer install. Both assignment objects
improve to 99.8% similarity: counted pointer assignment 99.8148% (216 bytes), fill
assignment 99.8113% (212 bytes). The candidates remain NonMatching; the remaining
single-instruction differences are outside the allocation initialization block.
Evidence: evidence/assignment-zero-chain-report.json.

## Assignment exact matches

Direct ELF text comparison after normalizing RELA branches found two differing
words in each assignment object: the final pointer reload and store used r9 in the
candidate, while the original uses r11. Binding that last pointer temporary to
r11 made both 216-byte counted assignment and 212-byte fill assignment byte exact.
Both are now configured Matching and linked. Full DOL SHA-1 check passes.
Current linked progress: 40,532 code bytes / 128 functions / 72 units. Resize
remains the only unmatched function in the bounded string mutation cluster.
Evidence: evidence/assignment-exact-report.json.

## Direct resize object comparison after assignment completion

Normalized original/current ELF text comparison confirms exactly two differing
words, at offsets 0x34 and 0x38: target has subf r5,r30,r31 then mr r4,r28;
current has these in the reverse order. All other normalized instruction words
match. Binding the destination temporary to r3 reduced similarity to 86.6129%,
so restored the 93.5484% source. Resize remains NonMatching. No additional
assignment changes or production flag changes were made.

## Isolated scheduling settings matrix

Built eight diagnostic objects under /tmp/resize-scheduling, leaving production
source/flags unchanged. All tested flags are accepted by ProDG. Baseline,
-fno-schedule-insns, -fno-sched-interblock, -fno-sched-spec, -fno-regmove and
-fno-expensive-optimizations each produce 124-byte text with the same two swapped
instructions at 0x34/0x38. Disabling -fschedule-insns2 (alone or with the first
scheduler) produces 116-byte text with substantially different layout. None match.

This qualifies the earlier attribution to the first scheduler: although its dump
shows that order, disabling it alone does not change the final object. The later
scheduler/other passes can reproduce the same final ordering. Turning off the
second scheduler also changes block layout; it is not a focused two-instruction
fix. Saved machine-readable results: evidence/resize-scheduling-settings.json.
Next bounded diagnostic is CPU/tuning selection, with no production changes
unless supported by broader toolchain evidence.

## Isolated CPU/tuning settings

Tested baseline, -mcpu=powerpc/750/740/603/603e/604/604e/gekko and
-mtune=750/603e/604e. All compile successfully and retain 124-byte text. No exact
match. The 603/603e variants add a prologue scheduling difference at 0x14/0x18;
all others retain exactly the original two swapped words at 0x34/0x38. No tested
CPU/tuning selection fixes the argument setup order. Production settings unchanged.
Results: evidence/resize-cpu-tuning.json.

Next source-context diagnostic: compile a real class-method formulation with the
established one-pointer layout and compare its RTL/scheduling against the current
literal extern-C ABI entry. Ensure exact symbol spelling before considering it
for linkage; prior class-method leaf experiments had mangling suffix issues.

## Isolated class-method comparison

Compiled a real x_std::string::resize method with one char-pointer member, a
reserve method declaration, the same old-length register hint and branch-local
length updates. It emits the same normalized 124-byte instruction sequence as
the raw ABI candidate, including the swapped words at 0x34/0x38. No scheduling
improvement from this source context alone.

The class formulation emits resize__Q25x_std6stringUic and references
reserve__Q25x_std6stringUi (missing the expected F markers). Thus normalized
instruction equality is not linkage equivalence; this diagnostic object must not
replace the production unit. No production source/configuration was changed.
Source and comparison results: evidence/resize-class-method/.

Recommended productive continuation: recover reserve source/semantics as the next
bounded cluster, retaining this resize candidate NonMatching. This builds useful
string coverage and may later provide evidence about the original call/inlining
context. A reserve declaration alone does not establish that context.
