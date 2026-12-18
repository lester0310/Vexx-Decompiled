# Scene particle and link-event recovery, 2026-12-11

The GJXP51 split `game/scene_particles_link_events_suite` covers 467 functions
and 104,744 code bytes. Strict relocation-aware verification went from
5 functions and 192 bytes to **276 functions and 18,748 bytes**. The current
exact coverage is **59.10% by function count** and **17.90% by code bytes**.
The split remains `NonMatching`.

| Recovered code | Retail comparison |
| --- | --- |
| Factory allocation and constructor calls | 119 exact wrappers. Each forwards the observed object size and optional constructor argument. Unrecovered constructor bodies are excluded from that count. |
| Fragment nickname search | `FindNumberByNickName__15CLevelFragmentsCFPCc` 33/33. Entry at the loop test preserves the initial branch and one-based indexing. |
| Particle container initialization, rendering and update | `fn_80053A0C` 11/11, `CParticleContainer::Render` 66/66 and `CParticleContainer::Update` 37/37. |
| Default conditional and event application | `CLinkConditional::IsTrue` 2/2. Visibility and collision event applications each match 27/27 with the observed actor argument and variadic narration call. |
| Property handlers | 24 main parser wrappers match 26/26 each. The shared cause and conditional parsers match 68/68 and 20/20. Three two-table wrappers match 30/30 each. |
| Link tables and callbacks | Seven bitmask-based dispatchers match 38/38 each. Link-cause iterator setup matches 20/20. |

The particle initializer uses ordinary field assignments. Putting the
`+0x18` clear at the end of the source sequence produces retail's first clear
after the level pointer store. This supersedes the volatile-store candidate in
[argon-fragment-followup-2026-11-16.md](2026-11-16-argon-fragment-followup.md).

The particle update and render use a defined pointer-member test to retain
the materialized boolean. Update reads the scale, current time and prior
time before writing the three fields. Render retains its camera matrix local
and uses the retail diagnostic format and coordinate symbols. The unit's
symbol-fixup entry maps the recovered member definitions and cross-unit
calls to their retail names.

Constructor variants separated constant reads from independent stores. The
sweep produced 20 additional exact matches after the first reconstruction
pass. The compiler playbook's loop entry, store order, temporary lifetime,
compound guards and variadic ABI notes informed the probes.

## Follow-up on the particle lifecycle

`fn_80052FE8` matches 99/99 after giving the last particle-system handle
read its own local. This lets the first read feed the clear call directly.
`fn_80053408` matches 74/74 with the retail stack storage for the path,
a typed effect-system store and an early read of the previous particle
loader. Both routines pass the normal build with the unit's retail symbol
aliases applied. Reading the post-processing manager into a local before
storing the newly allocated shimmer effect restores the retail pointer
copy and argument setup in `fn_80053BAC` at 31/31.

## Follow-up on factory descriptors and actor events

Twenty more functions pass relocation-aware verification. These include the
three factory wrappers that copy a two-word descriptor before allocation,
their two constructors and shared reset, post-processing lookup, history
constructors, actor introduction, reset, animation, and condition checks.
Copying the descriptor as a pair made the compiler preserve the two loaded
words across the base constructor call. The shared reset emits the retail
pair of zero registers when the two aggregate assignments appear in reverse
source order.

The [level-event dispatcher candidate](../runs/sessions-work/near-match-open/scene_particles_link_events_suite/level_event_dispatch.cpp)
matches **693/775** at the retail size of 3,100 bytes. A separate final
level pointer restored the retail branch and pointer copy. The residual
differences begin with five persistent bit values and the current-level
pointer, then continue through the two level-creation call sequences.
An isolated build verifies the candidate with the five retail symbol
spellings. It is excluded from the exact coverage figures above.

The standalone recovery probes for particle spawning and its transform
wrapper compile to 996/980 and 220/224 bytes respectively. The wrapper
needs the separate address calculation for its actor pointer within the
spawn-variable frame. The three particle pre-cache loader candidates
compile to 184/180 bytes. Their extra saved register holds the address
of the string return storage. A direct by-value string return increased
them to 188 bytes.

## Remaining evidence

- `CParticleContainer::EnableParticleSystem` is **141/165** at the retail
  size of 660 bytes. The last initialization call now matches. The remaining
  differences cover the initial capacity clamps, early instruction
  scheduling and the signed-integer conversion constant relocation. The
  [standalone candidate](../runs/sessions-work/near-match-open/scene_particles_link_events_suite/enable_particle_system.cpp)
  retains the exact-sized source.

- `fn_800588B4` has a 736-byte reconstruction at **180/184**. All four
  residual instructions are the same repeat-count register difference.
  At `+0x150`, `+0x158`, `+0x160` and `+0x164` the compiler uses
  `r5` where retail uses `r9`. Materializing the signed loop-count range
  test restores the separate lower and upper bound comparisons. Narrowing
  the positive repeat count after subtracting one introduces a sign-extension
  or a different instruction count depending on the local type.
- `__pp__18CLinkCauseIteratorFv` is 156/160 bytes. Retail forms the embedded
  vector address early and carries a separate base into the loop.
  `fn_80057360` is 84/92 bytes and lacks the retail pre-loop base copy and
  loop-counter shape.
- `fn_80057594`, `fn_80057E68` and `fn_80059CCC` have reconstructed stores
  and counter updates. Their schedules still score 8/24, 5/21 and 6/34.
  The destructor probes have three differences each in the pre-call load
  order despite several cached-empty-string variants.
- The four small precache resource-handle wrappers remain one instruction
  over retail. The compiler keeps the handle address in a saved register.
  A first-call inline wrapper and a by-value return probe did not remove it.
- The five filename parser wrappers that call
  `MakeDataFileName__5CGameCFPCc` compile to 232 bytes against 228 retail.
  The compiler saves the stack-string address across calls. Inline forwarding,
  a different field address expression and a by-value return were tested.
- The heaviest remaining routines are
  `LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings`,
  `fn_80067660`, `fn_80064AF4`, `fn_80061730` and `fn_80056184`.
  Together they account for 14,804 retail bytes.

The normal ProDG build and report run passed. The retail DOL SHA-1 is
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`, a direct file comparison
against `orig/GJXP51/sys/main.dol` passed, and the source assembly audit
counted zero instructions.
