# Step five: selected next cluster — string lifecycle

## Decision

Continue within the string subsystem before opening a separate engine subsystem.
The selected cluster is the three contiguous lifecycle functions at
0x80015C30–0x80015E00: 464 bytes total. These establish creation and release of
buffers used by the newly matched leaves. Their names are supported by the
existing symbol map; ownership conclusions are supported by instruction/data
accesses documented in sessions/string-storage-step-three.md.

| Address range (end exclusive) | Bytes | Original ABI symbol | Planned source |
| --- | ---: | --- | --- |
| 80015C30–80015CA4 | 116 | Delete__Q25x_std6stringFv | x_string_delete.cpp |
| 80015CA4–80015D4C | 168 | __ct__Q25x_std6stringFRCQ25x_std6string | x_string_copy_ctor.cpp |
| 80015D4C–80015E00 | 180 | __ct__Q25x_std6stringFPCc | x_string_cstr_ctor.cpp |

Split the functions independently so each can be enabled after exact matching.
Keep the next function at 80015E00 outside this batch; its membership and source
signature require separate recovery. Avoid declaring a complete class layout
from three ABI wrappers. Constructors return the incoming object pointer in r3.
Delete resets the object's buffer but does not deallocate the object itself.

## Verified dependency boundary

- Both constructors reference the allocation callback at 8029CB70 and the shared
  empty-data pointer at 8029CB6C. A null allocation callback selects the original
  __nwa__FUiPCci entry at 801388B4. This entry is not allocator_factory.
- Both constructors call the exact linked x_memcpy_pointer at 80139CBC. The C-string
  constructor also calls the exact linked x_strlen at 801398F0.
- Delete references the empty-data pointer and release callback at 8029CB74. A null
  release callback selects the original __builtin_vec_delete at 80138938.
- No constructor in this cluster calls reserve or any unnamed string routine.
  Thus reserve's problematic null-state branch is outside this batch.
- The fallback allocation/release functions remain original assembly dependencies;
  callbacks and primitive helpers being matched does not prove their source recovery.

Evidence: actual instruction addresses and callback paths in
build/GJXP51/asm/auto_01_80015C30_text.s; callback installation in
src/game/string_allocator.cpp; fallback addresses in config/GJXP51/symbols.txt.

## Current reference evidence

The active build-unit assembly files contain 409 direct calls to Delete, 63 to
the copy constructor, and 79 to the C-string constructor. These are static call
sites, not runtime counts. All active code units had corresponding assembly.
Individual caller addresses/files/lines are retained in
[evidence/string-lifecycle-active-callgraph.json](../runs/evidence-data/string-lifecycle-active-callgraph.json).

The earlier step-two index scanned every assembly file in the build tree. Stale
files from old split configurations inflated some incoming-call counts (547 for
Delete and 115 for the copy constructor). Those counts are superseded here. The
new scan selects only units from build/GJXP51/config.json and deduplicates sites
by instruction address. Apply that rule to future whole-DOL call inventories.

## Semantic tasks before the next matching loop

Use Astra with medium reasoning to prepare implementation candidates and verify:

1. Delete: sentinel identity check, data-8 release address, optional callback versus
   original fallback, and the order of resetting the object pointer. Preserve the
   fallback's check of the computed base pointer; do not add a new data-null guard.
2. Copy constructor: empty source uses the sentinel; nonempty source gets a fresh
   allocation, capacity length+10, request length+19, initialized header and first
   byte, length+1 copy, then final length store. There is no prior-object cleanup.
3. C-string constructor: null input yields length zero without calling x_strlen;
   object is set to the sentinel before optional allocation; nonempty input uses
   the same capacity/request policy and returns this. Preserve initialization
   and store order instead of merging it with the copy constructor prematurely.
4. Reuse existing callback declarations and exact external symbols. Carry the
   step-four lesson forward: use exact ABI identifiers and inspect emitted ELF
   symbols before linking. Do not rely solely on objdiff's function pairing.

Then hand the three candidates to Luna for compilation and comparison. Mark them
NonMatching until exact instructions, symbol resolution and the full DOL hash
are verified. Escalate one difference to Sol after 3–5 unsuccessful iterations.
No source splits or new implementation files were added during this selection.

## Expected checkpoint

Starting verified linked baseline: 39,640 bytes / 123 functions / 67 units.
If all three lifecycle units match and link, the expected linked total becomes
40,104 bytes / 126 functions / 70 units. This is a target, not current progress.
Capture actual report values and DOL SHA-1 at step six. No extra model switch is
needed for selecting this cluster; the next model is Astra at medium reasoning
for the new implementation/semantic pass, followed by Luna for matching.
