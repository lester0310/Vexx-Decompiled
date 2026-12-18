# CSounds linker limit and partial-link experiment

Neon, a scratch partial link of **17 contiguous retail split objects** produced a DOL with retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. Adding two empty objects to the chunked response also linked and produced the same SHA-1. This is a promising workaround for this exact baseline, not yet a general build-system solution.

## Response-file controls

The baseline response has **2,002 tokens, all `.o` paths**, and no flag/value pairs. Ninja's link rule in `tools/project.py` writes `$in_newline` to `$out.rsp`, then invokes ProDG `ngcld.exe` under wibo with `-T ... -o ... @response`; `dtk elf2dol` converts the ELF.

A scratch response with 100 existing paths prefixed by repeated `./` components had the same 2,002 paths and **78,747 bytes**, above the previously crashing 76,789-byte response. It linked successfully; its DOL SHA-1 matched retail. Thus response length at those sizes does not explain the crash. The requested flag-removal control is inapplicable: there are no non-object tokens. We cannot separate object-count from total argument-count limits on that evidence.

## Partial linking

- A 60-object contiguous mixed retail/compiled slice was tried first. Native `ngcld.exe -r` exited **99**, reporting unresolved `_SDA_BASE_`/`_SDA2_BASE_` and other patching errors. It emitted a file despite failure; that file was discarded. This does not establish whether native `-r` is supported correctly under other options.
- GNU `powerpc-eabi-ld -r` on the same 60-object slice failed: `collision_octree_might_touch.o` has a local symbol at index 4 beyond `.symtab`'s `sh_info` of 4, which GNU ld rejects.
- A separate contiguous run of 17 retail split objects (indices 1939 through 1955, zero-based, in the saved baseline response) successfully partial-linked with GNU ld. None of those paths or basenames appears in the linker script. Replacing the run with the resulting object gave **1,986 input objects**, final ngcld link success, and the retail DOL SHA-1.
- The headroom control added two empty GNU PowerPC objects to the chunked response (**1,988 object arguments**). Final link and DOL SHA-1 both passed. Both added arguments referenced the same empty object; this confirms headroom for two input arguments but does not test independent nonempty objects.

The 17 exact input paths, response files, GNU and native logs, and partial object are in `analysis-notes/work/scene-effects-swoosh-batch1/link-diag-partial/`. Temporary response files refer to `/tmp/csounds-link-diag25/`; regenerate paths for reuse. No tracked project configuration was changed. The existing project DOL independently verifies OK.

Next, design a deterministic build rule around a validated contiguous compatible object run, preserve linker input order and section semantics, and verify both the split CSounds DOL and future incremental builds. The mixed-object failure shows that arbitrary chunks cannot safely be assumed GNU-compatible, and the 17-object run alone buys only 16 slots rather than proving unlimited scaling.
