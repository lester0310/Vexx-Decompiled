# engine_actor_list_clear_bridge — near-match to promotion, 2026-12-12

Unit state before: `verify_unit --all` gave 6/10 exact (`NonMatching`).
Unit state after: **10/10 exact, promoted to `Object(Matching, ...)`** (commit `5f8f212`).

## Changes in `src/game/engine_actor_list_clear_bridge.cpp`

| Routine | Before | After | Change |
|---|---|---|---|
| `fn_8023ECD0` (actor-list clear) | 43/48 | **48/48** | Store order in both arms: null-next arm stores `+4` then `+0`; empty arm stores `+0`, `+4`, `+8`. |
| `push_back` (`fn_0x8023EDD8`) | 28/30 | **30/30** | Capacity test written as `if (self->capacity <= self->last)`. This gives retail's `cmplw cap,last` + `bgt`. |
| `fn_8023EDA0` (update-vector clear) | 52/56 B | **14/14** | Written as `x_std::vector::erase(first, last)` (`self->erase(self->first, self->last)`), with the tail-move loop from the game's own `erase`. |
| `__ct__` particle list (`fn_0x8023EB5C`) | 9/14 | **14/14** | Real `x_std::list` layout (`allocator_0`; `root { allocator_4; links }`; `count`), with the ctor `: root(root.allocator_4)` and a `RootStorage(allocator)` ctor that zeroes the links. The `extern "C"` wrapper calls it with an inline placement `new`. |

## Why the last two matched

**Update-vector clear: the reload of `last`.** Retail loads `first`, then `last`, computes the count, and then **reloads** `last` before storing the new end. No straight-line form reproduces this, because CSE reuses the first load. About 150 rewrites of the plain `last -= n` shape failed. A volatile reload gets the right load order, but it leaves the count and shift registers swapped (r11/r9 instead of r9/r11).

The game's `x_std` range `erase` (the same shape as `vector::erase(T*)` in `engine_camera_mesh_transform_suite.cpp`) has a tail-move loop, `for (moves = tail - count; moves; --moves) *dst++ = *src++;`, before `p = last - count`. At CSE time that loop's stores through `UpdateInfo*` invalidate the cached `last`, so a reload is emitted. Later passes fold `moves` to 0 and delete the loop, but the reload survives. Because the shift is created in a different place, the register numbering also comes out as in retail. No volatile is needed.

**Particle-list ctor: the r10/r11 pairing.** Retail copies a 1-byte allocator from `this+4` to the stack and zeroes the links through an `addi r10,this,4` base. That is the inlined `RootStorage(ParticleAllocator)` ctor taking `root.allocator_4` by value. Writing the same stores by hand with `volatile char` and `char*` bases gave every instruction except the register pair (9/14, about 120 shapes). The real constructor gives the right pseudo creation order. Store-order grid: root ctor `next = 0; previous = 0;`, then the body `next = &links; previous = &links; count = 0;` is the only exact order among 24.

## Method

1. `python3 tools/verify_unit.py game/engine_actor_list_clear_bridge --all` for scores. Rebuild with `ninja build/GJXP51/src/game/engine_actor_list_clear_bridge.o` first; the verifier reads the built object.
2. Fast harness: compile a small `.cpp` holding many `extern "C"` variants directly with `build/compilers/ProDG/3.9.3/cc1plus.exe -O2 -G0 -quiet` under `tools/wibo` (strip `//` comments first, since there is no cpp step). Score each function's `.s` against retail line by line. One compile covers about 100 variants in about a second, which is much faster than `probe_shapes.py`.
3. `-dl` dumps (`x.i.lreg`) showed that the `last` pseudo was live across the `if` (CSE merge). That pointed to "something must invalidate memory", and from there to the move loop.

## Gates (all pass)

- `verify_unit --all`: 10/10 OK.
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1`: OK.
- `tools/asmcheck.py game/engine_actor_list_clear_bridge`: 0 asm instructions.
- `ninja build/GJXP51/report.json && python3 tools/generate_dashboard.py`: ran clean.

## Levers for the playbook

1. `<=` capacity test with swapped operands (`push_back`).
2. A redundant reload of a member after a computed count means the source had an intervening loop with stores (often a library tail-move loop that later folds away). Recreate the library routine; don't fight CSE.
3. A register pair swapped on a hand-written inlined ctor means the original used a real member-init constructor. Rebuild the class layout and call the ctor; for an `extern "C"` wrapper, use an inline placement `new`.
