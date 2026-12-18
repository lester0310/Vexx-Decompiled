# Phase 2 cleanup audit — 2026-11-03

The project is in Phase 2. The 1,936 configured game split units provide text
topology and retail fallback coverage; many C++ bodies are still placeholders
or partial reconstructions. On the pre-cleanup source tree, 1,615 of 2,002
`src/game/*.cpp` files contained 2,337 occurrences of `Subsystem routine`.
This marker count is a lower bound on unfinished behavior, not a semantic
coverage percentage. The three unconfigured platform source copies have since
been archived, without changing the configured build inputs.

The existing build report recorded 61,500 of 2,440,192 code bytes matched by
ObjDiff and 25,620 bytes in complete units. ObjDiff matching includes
NonMatching and assembly-backed objects; it does not by itself prove portable
C++ or linked-byte parity. The report listed 88 complete game units out of
1,936. The dashboard computes span values from the report and `splits.txt`;
its source-marker column is only a screening indicator.

On this date `ninja all_source` passed (204 targets rebuilt; others were
already up to date), and the existing `build/GJXP51/main.dol` passed
`sha1sum -c config/GJXP51/build.sha1`. Native sanitizer suites were not rerun
for this audit. The SHA-1 verifies the linked artifact, which can contain
retail fallback slices.

`python3 tools/asmcheck.py --all` returned 33 inline assembly instructions in
six units: `actor_list_init.cpp` (11), `allocator_callbacks.cpp` (4),
`allocator_context_allocate.cpp` (4), `allocator_context_debug.cpp` (6),
`allocator_context_release.cpp` (4), and `string_allocate.cpp` (4). The tool
separately reported assembly-bodied `AudioInstance.cpp` (7,929),
`bucket_core.cpp` (231), and `x_memcpy.cpp` (88); its default total excludes
them. These existing source units were preserved because some are configured
`Matching` and linked. Replacing them requires recovering equivalent C++ and
verifying the link; do not silently count them as pure C++.

The checker counts emitted instructions and ignores register pins, symbol
aliases, and empty assembly constraints. In particular,
`collision_octree_load_face_lists.cpp` contains register pins and empty
constraints even though those constraints emit no machine instructions.
Review such constructs separately against the strict pure-C++ policy.

The prior dashboard, instructions, historical handoffs, scratch outputs, and
unconfigured platform source copies are preserved in `archived/`. The retail
inputs, configured sources, matching evidence, and fallback build remain in
place. No game source was promoted or assembly-backed matching unit removed
during cleanup.
