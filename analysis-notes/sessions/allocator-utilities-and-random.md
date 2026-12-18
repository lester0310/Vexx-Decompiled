# Allocator dispatch, strings and random helpers — 2026-10-30

## Verified milestone

**4340/2440188 matching and linked code bytes (0.177855%), 60/10714 functions,
42 linked source objects.** This pass adds 1240 exactly matching bytes and
18 functions from the preceding 3100-byte / 42-function milestone.

| New linked unit | Address(es) | Bytes | Functions |
|---|---|---:|---:|
| allocator_debug_dispatch | 8013890C | 44 | 1 |
| allocator_install | 8015971C | 148 | 1 |
| allocator_flush | 80159A3C | 52 | 1 |
| allocator_ensure | 80159AB4 | 32 | 1 |
| allocator_debug_print | 80159B54 | 48 | 1 |
| bucket_create_page | 8020838C | 60 | 1 |
| x_string (length/copy) | 801398F0 / 80139920 | 108 | 2 |
| x_strcompare | 80139A04 / 80139A4C | 160 | 2 |
| x_strstr | 80139B78 | 116 | 1 |
| x_stricmp | 80139B34 | 68 | 1 |
| x_strnicmp | 80139AA4 | 144 | 1 |
| x_random (seed/integer/range) | 801397F4 / 80139800 / 80139830 | 136 | 3 |
| x_frand | 8013987C | 116 | 1 |
| SetZLimits.cpp (opaque word setter) | 800ABACC | 8 | 1 |

`ninja` passes the original DOL SHA-1 check:
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
`archived/tools/verify_source_milestone.py` passes all 42 expected linked units. The floating
random helper also owns its exact 16-byte original constant range at
80271C40..80271C50. Reported complete source data is 5156 bytes; named matching-data
progress remains 5140 bytes. The RVZ is preserved. No original gameplay run is
claimed.

Current full report and identity/source hashes are retained in `evidence/` as
`source-link-report.json` and `milestone-4340-manifest.json`. Previous report:
`before-utilities-report.json`. Original disassemblies for the new units and the
signed-index table/vtable audit are retained beside them. Ghidra seeds were
refreshed from the current map, retaining all 10714 function addresses.

## Allocator dispatch and installation

The backend vtable at 802B21A0 was independently read from the DOL. After two
reserved words its entries are:

- adjustment 0 / target 80159910: allocation;
- adjustment 0 / target 80159970: allocation with two diagnostic arguments;
- adjustment 0 / target 801599E0: release.

The unknown middle virtual slot was replaced by a size/tag/detail allocation
interface. The 8013890C dispatcher forwards these arguments through the global
callback at 802A6668, and now matches exactly. Linux supplies a heap callback by
default; integration tests replace it temporarily to verify all forwarded values.
The original meaning of diagnostic metadata beyond this forwarding is not assumed.

The 8015971C installation routine matches exactly, including low-level configuration
calls with 5000/3300/2200/1200, conditional debug-hook registration, pool creation,
string/general callback installation and the termination-hook pointer. Linux runs
the recovered callback/pool installation portion, retaining native heap/debug-hook
adapters for the low-level calls that are not yet ported. This does not imply that
the full original heap-policy/startup infrastructure has been reconstructed.

The flush wrapper dispatches empty-page cleanup to both pools; the ensure wrapper
invokes the pool factory. The debug printer passes the original `%s\n` constant
and incoming string to the original output boundary. The bucket helper creates
one page and self-links its page-list pointers. These all match exactly.

Three additional backend wrapper candidates were implemented and tested on Linux:
allocation 80159910 (97.5%), diagnostic allocation 80159970 (97.85714%), and release
801599E0 (68.695656%). They remain NonMatching in the GameCube link.

## String routines and signed indexing

Length, copy, compare, bounded compare, substring search, uppercase-table compare
and bounded lowercase-table compare match exactly. Comparisons return signed-byte
differences, which differ from unsigned-byte libc ordering for high-bit characters.
For ASCII punctuation, uppercase-fold and lowercase-fold ordering also differ;
tests model the two operations separately.

The original case-comparison instructions sign-extend bytes before table indexing.
This can address bytes preceding the declared quickUpper/quickLower arrays. Linux
uses exact 256-byte windows spanning indices -128..127 from the verified DOL, with
the exposed pointer at window+128. This preserves physical instruction behavior
without accessing outside a native allocation. The window addresses and digests
are recorded in `case-lookup-windows.json`; the data is in `native/case_tables.cpp`.
For example, quickUpper[-128] is 120 and quickUpper[-1] is 0 in this executable.
These are compatibility observations, not conventional locale case mapping.

Bounded copy and concatenation are also implemented and checked against their
observed conventional behavior, but remain NonMatching (49.814816% and 77.666664%).
The case-insensitive bounded routine was previously unnamed; its compatible type
and name were assigned from its operations and matching code, not recovered source.

## Deterministic random behavior

The shared 32-bit state starts at 1 in the original data. Each step computes:

```
state = state * 0x7ff8a3ed + 0x2aa01d31  (modulo 2^32)
```

The integer return is the signed absolute value using hardware wraparound. In
particular, seed D116822B produces state 80000000, whose negation still returns
INT_MIN. Linux uses unsigned arithmetic to preserve this rather than invoking
signed-overflow undefined behavior. The old x_rand2 no-argument label was corrected:
the routine takes two signed bounds and uses signed remainder with upper-lower+1.
Native invalid/wrapped spans are rejected instead of attempting invalid division.

Float generation rounds the integer conversion to float, scales by exactly 2^-31,
and uses a fused single-precision multiply-add with the rounded bound difference.
Linux uses std::fma for that final operation. Its result can be -1 for bounds 0..1
at the INT_MIN-producing seed; this original edge behavior is retained and tested.
The original bias double and scale float, including padding, were split into the
source object's .rodata. The complete original DOL hash proves the linked constants
and references remain byte-identical.

## Corrected mislabeled setter

The old `view::SetZLimits` label at 800ABACC was incorrect as a source description:
its complete body stores the incoming word at object+0x18 and returns with the
original object pointer still in r3. The stub in SetZLimits.cpp is now that minimal
opaque operation, renamed fn_800ABACC. Its original class, field semantics and C++
return declaration remain unknown. The native adapter explicitly returns the object
pointer and uses memcpy for the word store. This is separate from the already
verified float camera-depth setter at 80011718.

## Native validation

Both final commands pass all nine executables:

```
python3 native/build.py
ASAN_OPTIONS=detect_leaks=0 python3 native/build.py --sanitize
```

In addition to previous queue (200000 operations), real pool (30000 operations),
list mutations (10000 operations), handle and lifecycle coverage:

- Allocator lifecycle tests verify diagnostic-slot forwarding of size/tag/detail,
  pool-success bypass of the diagnostic fallback, context release including null,
  ensure/flush behavior and installed termination callback.
- String tests cover 20000 randomized binary strings, exact signed differences,
  bounded comparisons, substring offsets, copy/padding/truncation/concatenation,
  return pointers, untouched buffer guards, zero-count null boundaries, ASCII
  folded ordering and original high-bit signed-index quirks.
- Random tests compare 50000 raw outputs against a 64-bit arithmetic model,
  10000 bounded integer outputs, and 10000 float bit patterns against explicit
  rounding/fused-operation expectations. They cover reseeding, zero-width ranges,
  invalid native integer spans and the INT_MIN-producing seed.
- The word-setter test checks the returned pointer, exact field value and all
  surrounding bytes.

AddressSanitizer and UndefinedBehaviorSanitizer pass. LeakSanitizer remains disabled
because this host is traced; no leak-sanitizer result is claimed. All runtime tests
are on reconstructed Linux components, not the original GameCube program.

## Pending work

The original list constructor and two allocation callback near-matches remain
unlinked. So do the factory, page/core allocation candidates, list append/erase,
small-block initialization, three context backend wrappers, bounded copy and
concatenation. Original full pool construction/destruction, low-level heap/debug
startup, iterator advancement/dereference, actor invalidation and most game systems
still need recovery. AudioInstance remains a large unrecovered object.

There is no user-action blocker. The deliverable remains a tested native component
library; a playable Linux port still needs extensive game-code recovery, assets,
platform backends, startup/game loop and gameplay comparison.
