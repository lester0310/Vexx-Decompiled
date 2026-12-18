# Verified source replacement milestone — 2026-10-30

Current: **4728 matching and linked code bytes, 66 functions, 46 linked objects**.
See [sessions/memory-and-character-helpers.md](memory-and-character-helpers.md) for the
latest additions and ten native checks. Previous milestone:
[sessions/allocator-utilities-and-random.md](allocator-utilities-and-random.md).
The sections below retain historical results.

## Current milestone: actor handles

**764/2440188 code bytes, 13/10714 functions, eight source objects linked.**
Recovered safe_ptr<CActor> constructor (24 bytes at 0x802257A8), pointer conversion
(8 bytes at 0x802260E8), and destructor (68 bytes at 0x802257C0). All three
match 100% in objdiff and are linked. The destructor snapshots both neighbor
pointers, reconnects them when the actor field is nonzero, and conditionally
releases storage through the compiler's deletion flag. Local snapshots matter
for aliasing as well as obtaining the original instruction sequence.

Changed files for this increment: safe_ptr.hpp/.cpp, safe_ptr_access.cpp,
safe_ptr_destroy.cpp, splits.txt, symbols.txt, configure.py, native/build.py,
tests/safe_ptr_host.cpp, archived/tools/verify_source_milestone.py, and retained evidence.
The constructor, conversion, destructor and global delete labels now use the
ProDG-emitted symbols. The full DOL hash check verifies all rewritten references
resolve without changing the original executable bytes.

Validation: `ninja` passed; original DOL SHA-1 remains
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`. Independent milestone checker passed.
All three native test executables passed both normal and address/undefined
sanitizer builds. Leak detection remains disabled only because of host tracing.
Actor-handle tests cover nonzero storage initialization, all three cleared fields,
const pointer conversion, empty destruction, heap deletion, removal of a middle
node, and cleanup through two-node/self-node cases. Linked-node fixtures inject
valid host-pointer representations into the observed standard layout; no linking
API has been invented for production code.

Native pointers intentionally widen on Linux; this component is not a serialized
GameCube layout. Assignment/link creation and actor-lifetime invalidation remain
unrecovered. CActorAssociates still needs its list component and allocator before
its constructor/destructor can be enabled. No gameplay run or full port is claimed.

The remaining sections retain the earlier milestones and their context.

The original RVZ is preserved. This milestone rebuilds the GameCube executable;
there is no complete native Linux game yet and no gameplay execution evidence.

## Changes and verification

- CDamageInfo constructors were already byte-identical (64 bytes), but the
  symbol map used Metrowerks names rather than ProDG's emitted constructor names.
  Corrected both symbols and enabled the source object.
- Enabled the already matching VRAM height and print-handler objects (68 bytes).
- Replaced the malformed input queue pseudocode with a five-word event structure,
  256-entry queue, signed stable insertion, bounded capacity, and ring dequeue.
  All five functions (520 bytes), eight initialized bytes, and 5132 BSS bytes
  match according to objdiff. Four-byte words and signed comparison are observed;
  semantic names for the first four words remain unknown. The eight-byte init
  allocation has only its first word accessed in these functions.
- `python3 configure.py` and `ninja` passed, including the original build.sha1
  check. Wibo requires execution outside this environment's syscall sandbox.
- Result DOL SHA-1: `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
- `python3 archived/tools/verify_source_milestone.py` independently checks that the report
  marks all four objects linked with the expected matching byte counts and
  checks the DOL digest. Run ninja first so the report reflects current sources.
- Before: 80/2440188 matching code bytes, 3/10714 functions, zero source objects
  linked. After: 652/2440188 bytes, 9/10714 functions, four source objects linked.
  Complete retained objdiff reports are under `evidence/`.

## Linux behavior validation — completed

The compiler is now installed. `tests/inputq_host.cpp` passed 200000 deterministic
operations against an independent sorted-vector model, covering stable ordering,
duplicate/negative keys, capacity, empty dequeue, payloads and repeated wraparound.
`tests/view_host.cpp` passed field offset, value and surrounding-memory checks.
Both passed with AddressSanitizer and UndefinedBehaviorSanitizer, and without
sanitizers. Leak detection was disabled because LeakSanitizer cannot run under
this environment's tracing; no leak-check success is claimed.

A native static library now builds from the same recovered queue and view sources,
with separate test executables linked against it:

```
python3 native/build.py
ASAN_OPTIONS=detect_leaks=0 python3 native/build.py --sanitize
```

Output: `build/native/libvexx_recovered_core.a`. This is a tested component library,
not a playable game. The script needs Python, a C++ compiler and ar, avoiding an
additional CMake dependency. The incorrect four-pointer input_event placeholder
was replaced by the verified five-word declaration shared by both builds.

## Additional verified source replacement

Corrected the malformed float parameter in view.hpp, split the existing
view::SetZLimits(float,float) routine at 0x80011718..0x80011724, verified 100%
objdiff match, and enabled it. It writes floats at offsets 0xF0 and 0xF4.
This is distinct from the mislabeled eight-byte routine at 0x800ABACC.

Current result: **664 matching and linked code bytes, 10 matching functions,
five source objects linked**, 5140 matching data bytes. `ninja` and
`archived/tools/verify_source_milestone.py` pass. The original DOL SHA-1 is unchanged.
The retained current report and view disassembly are in `evidence/`.

## Next work and port prerequisites

1. Recover CActorAssociates layout and constructor/destructor callees. Its current
   empty C++ class does not resemble the original 220-byte implementation.
2. Correct the SetZLimits split/name: its original eight bytes store r4 at r3+24
   then return. The current no-argument empty stub is wrong. The symbol map also
   contains a separate float SetZLimits routine; do not conflate them or invent a
   recovered signature from the label alone.
3. AudioInstance remains a 31716-byte nonmatching object; split and validate
   smaller functions rather than enabling this object wholesale.
4. Most code remains in unsplit binary objects. Partition subsystems and recover
   types/calling conventions with retained binary evidence. Existing symbol names
   derived from PS2 material are hypotheses where signatures conflict.
5. The remaining native Linux work needs an explicit pointer-width/endian strategy,
   asset readers using the user's disc, graphics/audio/input/platform replacements,
   startup and game-loop recovery, and gameplay validation against the original.
   A matching GameCube build alone does not supply these components.

Earlier health/damage slot interpretations remain unproven; this milestone does
not promote them to recovered behavior.
