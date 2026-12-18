# Memory and character helpers — 2026-10-30

Verified total: **4728 / 2440188 code bytes, 66 / 10714 functions, 46 source objects linked**.
This adds 388 bytes and six exact functions to the 4340-byte milestone.

| Source object | Functions | Exact bytes |
| --- | --- | ---: |
| x_memory | x_memset, x_memcmp | 268 |
| x_memcpy_pointer | forwarding wrapper | 32 |
| x_case | x_toupper, x_tolower | 32 |
| x_strupr | in-place uppercase conversion | 56 |

The full rebuilt DOL retains SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.
`archived/tools/verify_source_milestone.py` checks all 46 linked source objects and that hash.
The full game's code coverage remains approximately 0.194%; this is a recovered
component library, not a playable Linux port.

## Recovered behavior

The original x_memcpy handles overlapping ranges by selecting forward or reverse
copying, including aligned word paths. Its portable reconstruction passes overlap
checks but is only 57.545456% instruction-similar and remains NonMatching.
The exact forwarding wrapper therefore still calls the original copy implementation
in the GameCube rebuild; Linux calls the reconstructed implementation.

x_memset repeats the low byte and preserves the original strict word-loop boundary.
x_memcmp returns -1, 0 or 1 using unsigned byte order after skipping equal words.
x_strchr returns null when searching for zero; x_strrchr returns the terminator.
The search parameter is reconstructed as a byte, consistent with observed truncation;
this is not proof of the original source declaration.
x_strupr processes subsequent input bytes even when a table lookup writes zero.
The native case tables retain original surrounding bytes for indexes -128 through
255. Negative signed-character accesses therefore retain observed binary behavior.

## Verification and remaining work

Ten native executables pass normally and with address/undefined-behavior sanitizers
(leak detection disabled for the traced host). The memory check covers 40,960 overlap
copy cases, fill alignment and lengths, comparison alignment and mismatch positions,
5,000 randomized character strings, all 384 retained case indexes and mapped-zero
uppercase processing. These are host behavioral checks, not original-game runtime
observations.

Character searches remain NonMatching: x_strchr 93.75%, x_strrchr 90.22727%.
x_strcat improved to 97.666664% but remains NonMatching. Allocator factory/core,
list insertion/erasure and earlier allocation near-matches remain pending as recorded
in the previous notes. No approximate function was enabled in the original-hash build.

Evidence: `evidence/memory-character-original-audit.s`,
`evidence/memcpy-original-audit.s`, `evidence/memory-character-candidate-report.json`,
`evidence/case-lookup-windows.json`, `evidence/source-link-report.json` and
`evidence/milestone-4728-manifest.json`.
