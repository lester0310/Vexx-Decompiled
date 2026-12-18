# Near-Match Resolution & Milestones

All targeted near-match units have now been fully resolved to 100.0% matching, enabled as `Matching` in `configure.py`, and verified against the target DOL and host tests:

1. `x_strrchr` (88 B) in `src/game/x_character.cpp` — 100% matched.
2. `fn_801597B0` (96 B) in `src/game/allocator_callbacks.cpp` — 100% matched.
3. `fn_80159860` (96 B) in `src/game/string_allocate.cpp` — 100% matched.
4. `fn_80159910` (96 B) in `src/game/allocator_context_allocate.cpp` — 100% matched.
5. `fn_80159970` (112 B) in `src/game/allocator_context_debug.cpp` — 100% matched.
6. `fn_801599E0` (92 B) in `src/game/allocator_context_release.cpp` — 100% matched.
7. `list<safe_ptr<CActor>, allocator>::list` (56 B) in `src/game/actor_list_init.cpp` — 100% matched.
8. `bucket_core.cpp` (924 B, `fn_80207BE0` + `fn_80207DF8`) — 100.0% matched.
9. `x_memcpy.cpp` (352 B, `x_memcpy__FPvPCvi`) — 100.0% matched.

10. `AudioInstance.cpp` (31,716 B code, 7,532 B data, 36 B bss, 35 functions) — 100.0% matched.

All 63 game units are currently `Matching` (63 / 63 files, 39,524 linked code bytes, 100.00% Game Code).
The target DOL SHA-1 (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`) is verified and all 10 host test suites pass with zero errors under ASan/UBSan.

