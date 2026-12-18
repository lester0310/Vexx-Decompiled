# Actor-association list and allocator — 2026-10-30

## Result

Five additional functions are reconstructed, exactly matching and linked:

| Component | Original address | Bytes |
|---|---:|---:|
| Class scalar allocation | 8004448C | 80 |
| Class array allocation | 800444DC | 80 |
| Class release | 8004452C | 88 |
| Actor-association construction | 800FDF70 | 100 |
| Actor-list destruction | 802462A8 | 200 |

Progress: **1312/2440188 matching and linked code bytes, 18/10714 matching
functions, 11 linked source objects**. Previous milestone: 764 bytes, 13
functions, eight objects. The original RVZ was not modified.

`ninja` passed, including the original DOL SHA-1:
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
`python3 archived/tools/verify_source_milestone.py` checks all 11 source objects and hash.
The current full objdiff report and original disassemblies are retained in
`analysis-notes/evidence/`; the preceding report is `before-actor-list-report.json`.
No runtime GameCube observation is claimed.

## Observed boundaries and reconstruction choices

- Allocation dispatch reads `_g_GameAllocator`; when present it invokes the
  virtual entry at vtable +8/+12 (signed this adjustment / target). Release uses
  +24/+28. The unused intervening virtual slot's signature is unknown and remains
  a placeholder. The implementation does not take ownership of the backend.
- The allocator's second identical allocation wrapper at 800444DC is consistent
  with a class array-allocation operator. This interpretation compiles to exactly
  the original bytes, including references. The original map had no useful name.
- Fallback allocation calls `__nwa__FUiPCci` without initializing argument
  registers beyond size. The wrapper therefore exposes only the observed size
  argument under that symbol. No debug-string/line semantics are invented.
- Fallback release skips null and uses array deletion. A configured backend
  receives null release requests too. Node destruction uses an independent global
  callback, `_5x_std.x_std_deallocator_function`, or array deletion.
- The list's observed GameCube sentinel links are at offsets 8 and 12, count at
  16, and node payload at node+8. Nonempty destruction removes each link, decrements
  count, destroys its actor handle (including unlinking it from the handle chain),
  then releases node memory. The sentinel is not freed.
- Association construction creates handles at 4, 16, 36, 48, constructs the list at
  60, and clears words 28 and 32. Other field semantics remain unknown. ProDG's
  empty base occupies a leading word; Linux reserves that word explicitly because
  its compiler applies empty-base optimization. Linux pointers widen naturally:
  this is an in-memory implementation, not a GameCube serialized representation.

## Deliberately not linked yet

`actor_list_init.cpp` reconstructs the 56-byte constructor and establishes a
self-linked sentinel with zero count. It is currently 98.21429% in objdiff due to
register allocation differences, so the GameCube build retains the original.
The original copies a byte from its own allocator storage to the stack; the
candidate retains that observed artifact only for TARGET_GC. Linux initialization
avoids reading that uninitialized byte. The reference argument is not read by the
original constructor; allocator state semantics beyond this remain unknown.

`CActorAssociates_destroy.cpp` recovers reverse member destruction and custom
class deletion, but the generated list destructor call passes flag 2 where the
original passes 0. This source remains NonMatching. A C++ reconstruction using
ordinary members is valid for native lifetime tests; the original source-level
reason for the explicit flag difference is unknown. No flag rewriting or
unverified replacement was enabled.

## Native validation

Commands both passed:

```
python3 native/build.py
ASAN_OPTIONS=detect_leaks=0 python3 native/build.py --sanitize
```

All four executables pass: queue (200000 operations), camera, actor handles,
and actor-list/allocator lifetimes. New lifetime coverage includes:

- Circular lists of 0, 1, 2, and 257 nodes, with both callback and fallback frees.
- Sentinel/count restoration and unlinking all payload handles from a separate
  anchor chain before their nodes are freed.
- Zero-, one-, and 4096-byte allocation requests, scalar/array wrapper paths,
  backend dispatch, exact release counts and pointers, and null-release behavior.
- Backend allocation failure and a size beyond 32 bits on the Linux host.
- Real association construction/destruction with fallback and custom allocation;
  a failed native new expression returns null without constructing an object.

The failure-path test initially exposed the Linux compiler's non-null assumption
for throwing allocation declarations. Native allocation operators now use
`noexcept`, fallback uses nothrow allocation, and size uses the host compiler's
size type. These native ABI choices preserve the observed return value rather
than silently truncating 64-bit sizes. GameCube code generation is unchanged.
Backends must return null on failure under this native declaration; exception
semantics of the original backend remain unknown.

Tests populate observed private layouts through standard-layout fixture images;
these are test fixtures, not invented production insertion APIs. Insertion,
erasure APIs, allocator setup/ownership and actor-lifetime invalidation remain
unrecovered. Corrupted count/sentinel combinations are not assigned new behavior:
the original destructor can loop if count stays positive at the sentinel.

AddressSanitizer and UndefinedBehaviorSanitizer pass. LeakSanitizer was disabled
because host tracing prevents it from operating; callback counts and sanitizer
memory-access checks still run. No leak-sanitizer result is claimed.

## Changed files and remaining work

Sources: `actor_list.hpp/.cpp`, `actor_list_init.cpp`, `game_allocator.hpp/.cpp`,
`CActorAssociates.hpp/.cpp`, new `CActorAssociates_destroy.cpp`, shared
`safe_ptr_destructor_impl.hpp`, and `safe_ptr_destroy.cpp`. Build/evidence:
`configure.py`, `config/GJXP51/splits.txt`, `symbols.txt`, `native/build.py`,
`native/platform_memory.cpp`, `tests/actor_list_host.cpp`, milestone verifier,
and retained reports/disassemblies.

Next: resolve the two remaining compiler differences, recover list insertion and
allocator setup from original code, then expand actor-lifetime behavior. There is
no user-action blocker. A full playable Linux game still requires extensive code
recovery, assets, platform backends, startup/game loop and gameplay validation.
