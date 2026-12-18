# Bucket pools, allocator lifecycle and list mutation — 2026-10-30

## Current result

**3100/2440188 code bytes (0.12704%), 42/10714 functions, 28 linked source
objects.** Added 1116 exactly matching bytes and 13 functions from the preceding
1984-byte / 29-function milestone. Matching data remains 5140 bytes.

| Newly linked component | Address(es) | Code bytes | Functions |
|---|---|---:|---:|
| Small-block destruction, allocate, free | 80139F78 / 80139FE4 / 8013A03C | 288 | 3 |
| Bucket availability | 802083C8 | 72 | 1 |
| Pool allocation routing, release, empty-page cleanup dispatch | 8024F6EC / 8024F7DC / 8024F81C | 396 | 3 |
| Bucket empty-page cleanup | 8020858C | 128 | 1 |
| Handle copy construction | 80251B7C | 56 | 1 |
| EndGameAllocators | 80159AD4 | 112 | 1 |
| MakeGameAllocator / TestGameAllocator | 80159B44 / 80159B50 | 16 | 2 |
| TerminateGameAllocator | 80159B84 | 48 | 1 |

`ninja` passed the original DOL SHA-1 check:
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
`python3 archived/tools/verify_source_milestone.py` checks all 28 linked source objects.
The original RVZ is preserved. GameCube gameplay has not been executed.

Current complete objdiff report: `evidence/source-link-report.json`. The preceding
report is `before-bucket-lifecycle-report.json`; current source/DOL hashes are in
`milestone-3100-manifest.json`. Original disassemblies for all new components are
retained beside these reports. Ghidra seeds remain 10714 entries and were refreshed
from the changed symbol map.

## Bucket internals recovered

The pool routes positive sizes to eight-byte size classes. It first checks the
requested bucket. If that bucket has no available storage, it searches up to five
larger buckets, then grows the requested bucket when needed. Release obtains the
owning page from metadata preceding the payload and routes by that page's actual
payload size, so an allocation from a larger class returns to the correct bucket.
These routing functions match exactly and are linked on GameCube.

Each bucket has three circular page lists: empty, full, and partial. Allocation
pops a free slot, increments its page's use count, and moves pages between lists.
Freeing links the slot back, decrements the use count, and reclassifies the page.
Empty pages may be retained or returned to their arena/heap. Cleanup at 8020858C
frees only empty pages, allowing active allocations to survive a cache flush.

The underlying fixed-block arena is a free-pointer chain over caller-owned
storage. Allocate updates current/peak/available counts; Free accepts addresses
within the observed extent and updates the chain/counters. Its destructor walks
the free chain without owning/releasing the backing storage. The original dummy
UNREF call is retained for matching; its symbol and the unsigned max helper were
renamed to assembler-safe labels, with full-DOL hash verification.

The page allocator and allocation/free state machine are implemented for Linux
but remain NonMatching in the GameCube link. Their original GameCube metadata is
four-byte-pointer based. Linux uses widened pointers and aligned page/slot prefixes
so callback payloads can hold native pointer-bearing objects. These are portable
in-memory reconstructions, not parsers for serialized GameCube layouts.

`native/bucket_pool_runtime.cpp` supplies Linux construction and explicit ownership.
It can use caller-owned arenas or heap pages. Linux-owned pools release pages
before releasing their arena/storage, and clean partially constructed buckets on
allocation failure. The original full pool constructor/destructor at 8024F5F8 and
8024F95C are still audit evidence rather than enabled source replacements.

## Allocator lifecycle

The pool factory at 80159658 was reconstructed: it establishes two pools with
maximum payload 256 and 32 buckets, requesting reserved backing of 1030 and 225
4096-byte pages, and creates the backend object. This candidate is 89.729164% in
objdiff and remains NonMatching. Linux uses explicit pool ownership helpers for
that behavior instead of reproducing the original vtable layout.

The exactly matching teardown resets string/general callbacks, destroys the
primary pool, and releases the backend object. It does **not** clear the secondary
pool or `_g_GameAllocator`. Terminate invokes teardown only when `_g_GameAllocator`
is nonnull; Make returns the backend pointer; Test is an observed four-byte no-op.

`initialize_native_game_allocators()` creates real reconstructed pools, installs
the recovered callbacks and native backend, and `shutdown_native_game_allocators()`
cleans both pools and clears the backend. Those host adapters are port choices,
not a claim that the full original startup at 8015971C is recovered. The unknown
backend virtual slot throws if invoked rather than pretending it is implemented.

## List insertion/erasure and copy construction

A bounded scan found functions allocating 20-byte nodes through the x_std callback.
Candidates were checked against actual payload construction, not just node size:
8023AE88 copies a plain three-word value, whereas 80251D74 constructs a three-word
intrusive handle and appends its node. Adjacent 80251AD0 erases one node and returns
the successor iterator; erasing the sentinel returns it without changing the list.
80251B7C is the compatible handle copy constructor and matches exactly.

`actor_list_push.cpp` and `actor_list_erase.cpp` implement those observed operations
for the recovered handle list. They are tested on Linux but remain NonMatching
(91.489365% and 99.76744%). Erasure retains the original's two separate successor
loads. Copy construction now participates in handle chains; the earlier implicit
bitwise-copy prohibition was replaced by the recovered constructor. A full CActor
layout and actor-lifetime invalidation are still unknown. Original template names
for the formerly unnamed routines are inferred from compatible layouts/operations;
byte identity establishes code replacement, not the original C++ type spelling.

## Original three near-matches: still unresolved

| Routine | Current objdiff score | Remaining difference |
|---|---:|---|
| actor_list_init.cpp | 98.21429% | scratch-register allocation |
| allocator_callbacks.cpp | 97.5% | zero-test instruction |
| string_allocate.cpp | 97.5% | zero-test instruction |

All remain NonMatching. A bounded comparison of eight compiler configurations
per routine (24 compilations) found no exact match; the complete measures are in
`evidence/near-match-flag-audit.json`. No compiler flag changes, register-forcing
experiments, assembly substitutions, or binary patching were retained.

Additional native reconstructions not yet linked: small-block initialization
98.84615%, page construction 96.61429%, bucket allocation/free 84.1039%, and the
factory/list mutations listed above. SetZLimits and AudioInstance remain earlier
unrecovered work.

## Native verification

Both final commands pass all seven executables:

```
python3 native/build.py
ASAN_OPTIONS=detect_leaks=0 python3 native/build.py --sanitize
```

- Existing queue (200000 operations), camera, handle, and list lifetime tests pass.
- `bucket_pool_host.cpp`: 30000 deterministic randomized allocations/releases,
  payload preservation and non-overlap, native alignment, full/partial/empty page
  transitions, retention and reuse, nearby-class selection, cache flush with live
  allocations, arena exhaustion/foreign-pointer rejection/peak counters, and real
  callback integration across small/large thresholds.
- `allocator_lifecycle_host.cpp`: 10000 list append/erase operations compared with
  a vector model, actual callback + reconstructed pool allocations, handle copies
  participating in actor fixture chains, successor return values, sentinel erasure,
  repeated clear, constructor/destructor allocation, idempotent initialization,
  callback installation/reset, exact recovered teardown globals, and repeated host
  shutdown/reinitialization.
- The earlier controlled callback-boundary test remains as a separate check for
  fallback routing; the new real-pool tests do not substitute pool entry points.

AddressSanitizer and UndefinedBehaviorSanitizer pass. LeakSanitizer is disabled
only because host tracing prevents it from operating; no leak-sanitizer result is
claimed. Tests observe reconstructed Linux behavior, not original GameCube runtime.

Native helper boundary choices: zero-sized direct pool requests are rejected to
avoid the original unsigned index underflow (the real callbacks add a positive
prefix); explicitly configured one-slot pages are rejected because the observed
list classification assumes the default multi-slot geometry. Original fixed-block
Free checks an extent, not arbitrary-pointer alignment or double-free validity.
These limits are not assigned new GameCube behavior.

## Remaining work

Resolve the original three near-matches and new mutation/factory/core compiler
differences; recover the original pool constructor/destructor and full startup
installation; extend iterator operations and actor invalidation. The port still
needs most game logic, assets, platform backends, startup/game loop and gameplay
comparison. There is no external blocker requiring user action.
