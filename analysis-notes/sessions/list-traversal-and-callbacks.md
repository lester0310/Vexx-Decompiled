# List traversal, actor links and callbacks — 2026-10-30

## Verified progress

**1984/2440188 matching and linked code bytes (0.08130521%), 29/10714
matching functions, 20 source objects linked.** Before this pass: 1312 bytes,
18 functions, 11 objects. Added 672 verified source bytes and 11 functions.

| Source | Original address | Verified bytes | Functions |
|---|---:|---:|---:|
| CActorAssociates_destroy.cpp | 800FDFD4 | 120 | 1 |
| actor_list_clear.cpp | 8023EA30 | 188 | 2 |
| allocator_callback_release.cpp | 80159810 | 80 | 1 |
| string_release.cpp | 801598C0 | 80 | 1 |
| string_allocator.cpp | 80015C1C | 20 | 1 |
| safe_ptr_link.cpp | 802260F0 | 68 | 1 |
| safe_ptr_copy_assign.cpp | 80226134 | 72 | 1 |
| actor_list_begin.cpp | 8023EEA0 | 16 | 1 |
| actor_list_const.cpp | 8023EEBC | 28 | 2 |

All are 100% in objdiff and enabled as Matching. `ninja` passed the original
GameCube executable SHA-1 check:
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
`python3 archived/tools/verify_source_milestone.py` passes for all 20 source objects.
The original RVZ is preserved; no original executable execution is claimed.

## What the recovered routines establish

The association destructor's list call passes ProDG destructor flag 0, whereas
ordinary C++ member or explicit destruction emits flag 2. The reconstruction
now manages that list's lifetime explicitly in aligned storage: global placement
construction, a declared GameCube ABI call with the observed flag, and ordinary
C++ destruction on Linux. Both association construction and destruction match
exactly. This is a reconstruction choice preserving the observed boundary, not
proof of the original C++ field declaration.

List clear removes links, decrements count, destroys each handle and releases its
node exactly as the already recovered destructor does. Size reads count. Mutable
begin, const begin and const end return one-pointer iterator records; end points
to the embedded sentinel. Iterator increment/dereference and insertion are not
implemented by these records.

Handle linking first removes an existing live handle from its intrusive chain,
then updates its actor pointer and inserts it through the actor's leading pointer.
Copy assignment performs the same operations, reading the source actor after
unlinking the destination. This load order is retained, including self-assignment.
The native implementation accesses the actor's established leading pointer through
its representation, avoiding an invented full CActor definition. The Linux actor
used by tests is only a sentinel fixture. Actor destruction/invalidation remains
unknown. Implicit bitwise handle copying is blocked until its copy constructor
has been recovered.

Both allocator-release callbacks examine a size prefix and route small blocks to
the corresponding pool release function, or larger blocks to array deletion.
The string callback setter stores two function pointers. Its inherited symbol
was updated to the compiler-emitted name, with full-DOL hash verification.

## Additional reconstruction still NonMatching

`allocator_callbacks.cpp` and `string_allocate.cpp` reconstruct the 96-byte
allocation wrappers. Each is 97.5% in objdiff, differing at its pointer-zero-test
instruction. They remain disabled in the GameCube link. The allocation routines
add a size prefix, try the associated pool for totals <=256, fall back to array
allocation, store total size, and return the payload after that prefix.

Linux uses a max_align_t-sized prefix rather than the original four bytes. This
keeps the returned payload aligned for native pointers and objects. It also rejects
32-bit prefix-size overflow and converts a failed fallback into bad_alloc before
writing the header. These are explicit Linux portability choices; GameCube code
is unaffected. The native callbacks have unresolved pool dependencies until a
real bucket-pool implementation is supplied. Tests supply controlled dependencies
and do not establish that the original pool has been ported.

`actor_list_init.cpp` remains 98.21429% due to register allocation. Its original
code's allocator-byte-to-stack copy is retained only for GameCube; Linux avoids
reading the uninitialized byte.

## Corrected misleading symbol

The inherited symbol at 80226AA8 claimed to be safe_ptr assignment from CActor*.
Its body instead clears words at object+0/+4, invokes link on object+8, and clears
words at +24/+28. This requires a larger object than the recovered 12-byte handle
and does not use the apparent incoming actor argument. Its actual type is unknown.
It was renamed `fn_80226AA8`; the original disassembly is retained as
`mislabeled-safe-ptr-assignment-audit.s`. No pointer-assignment API was fabricated.
All 10714 Ghidra seeds were regenerated from the current symbol map, preserving
addresses and correcting stale labels.

## Native validation

Both commands pass all five test executables:

```
python3 native/build.py
ASAN_OPTIONS=detect_leaks=0 python3 native/build.py --sanitize
```

Tests cover the prior 200000 queue operations and camera setters, plus:

- Repeated clear on empty/populated lists and destruction after clear, using
  0, 1, 2 and 257 nodes with callback/fallback deallocation.
- Mutable and const begin/end on empty and populated lists, and restoration of
  sentinel equality after clearing.
- Linking multiple handles to an actor, moving between two actor chains, copy
  assignment, self-assignment, same-target relinking, null assignment/unlinking,
  reciprocal neighbor links and precise chain membership.
- Both pool callback pairs: zero size, exact threshold and threshold+1, large
  payloads, alignment, stored size, null release, callback isolation, pool rejection
  followed by fallback, and overflow rejection without a pool call.
- String callback installation/use/reset, and the recovered list-clear -> recovered
  release-callback path using correctly prefixed/aligned node allocations.

Pool internals in these callback tests are controlled boundary fixtures, including
foreign-pointer release acceptance. This verifies observed routing, not real pool
metadata handling. Bucket release reads allocator metadata before the allocation;
its actual ownership/fallback behavior still needs recovery. Original bucket and
setup/lifecycle disassemblies are retained as audit evidence.

AddressSanitizer and UndefinedBehaviorSanitizer pass. LeakSanitizer is disabled
because the host runs under tracing; deallocation counts are still checked.
Tools: dtk 1.8.0 (af19c923835d5f054619252b8afce6eac29ee7c7), objdiff-cli 3.5.1,
Linux GCC 13.3.0. Retained current report: `evidence/source-link-report.json`;
previous milestone: `evidence/before-list-traversal-report.json`.

## Next pending recovery

1. Bucket pool and underlying block allocator operations (8024F6EC, 8024F7DC,
   8024F81C, and their callees), then replace controlled native test dependencies.
2. Pool construction at 80159658 and allocator installation at 8015971C; shutdown
   at 80159AD4/80159B84. Audit shows two pools and callback installation, but no
   source implementation was enabled for those routines.
3. List insertion/erasure and iterator advancement/dereference, recovering actual
   actor-list call sites instead of assuming another template instance is identical.
4. Handle copy construction and actor-lifetime invalidation.
5. Resolve the three near-matching constructor/allocation wrappers.

No user-action blocker exists. This remains a small native component library;
the playable Linux port still needs most game code, asset handling, platform
backends, startup/game loop and runtime comparison.
