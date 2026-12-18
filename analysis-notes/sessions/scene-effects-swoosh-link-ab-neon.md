# CSounds linker isolation A/B

Neon, both one-object changes crash the linker, and a control adding one empty object to the unchanged baseline response file also crashes. The baseline response and the same direct linker command succeed. This strongly implicates a count or response-processing limit in ngcld/wibo for this input set; the exact internal threshold and mechanism are not proven.

| Configuration | Result | rsp lines / words / bytes |
| --- | --- | --- |
| Baseline | link succeeds; retail DOL SHA-1 OK | 2001 / 2002 / 76746 |
| A: text-only CSounds split, NonMatching | ngcld segfault | 2002 / 2003 / 76782 |
| B: rodata-only ownership, original text, NonMatching | ngcld segfault | 2002 / 2003 / 76789 |
| Baseline response plus one empty GNU PowerPC object | ngcld segfault, exit 139 | 2003 / 2003 / 76778 |

The control includes an extra blank line and one extra object argument; the blank line does not add a word. The baseline response was captured with `ninja -d keeprsp` because Ninja removes it after a successful link. The baseline response was also passed directly to ngcld with a temporary output path and linked successfully. The three generated linker scripts for baseline, A, and B are byte-identical. In Test A the response-file diff adds only `build/GJXP51/obj/game/sounds_tail.o`; in Test B it adds only `build/GJXP51/obj/auto_03_802620B8_rodata.o`. Other object contents do change due to the splits, which is why the empty-object control matters.

The Matching precedent `game/fn_801a5484.cpp` owns `.text 0x801A5484..0x801A5534` and `.rodata 0x8027FD18..0x8027FD20`. Symbol boundaries in this case are `IsSoundSuppressed` 0x80082410 size 0x18, `CSounds::UnSuppressSound` 0x80082428 size 0xC, `fn_80082434` 0x80082434 size 0x1C4; `lbl_802620A8` size 4, `lbl_802620B0` size 8 aligned 8, and `lbl_802620B8` size 0x30.

The previous failed combined split had two extra objects; its response file was not retained, so its exact response byte count cannot be reconstructed as a measured result. No inference about a 2048-object or 64-KiB boundary is established by the word/byte counts alone.

Both edited files were restored from pre-test copies, configure regenerated, and the full fallback DOL hash passed. No sound promotion, production source edit, dashboard update, or commit was made. Retained baseline and test response files, logs, script diffs, and the empty-object control are in `analysis-notes/work/scene-effects-swoosh-batch1/link-diag-ab/`.

Suggested follow-up: determine whether a verified merge of existing adjacent input objects or a linker configuration change can reduce the number of linker inputs without changing code/data order, then verify the full retail SHA-1. Do not infer that merely increasing a buffer or changing the threshold is safe without identifying the actual tool constraint.
