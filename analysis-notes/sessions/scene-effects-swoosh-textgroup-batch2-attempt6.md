# CTextGroup Batch 2 Attempt 6

Neon, the combined stock-flag candidate passes **28/30** with the six scratch symbol mappings from Attempt 5. `fn_80083878` now matches 113/113 using a separate reference-parameter `InRangeRef` for the history function. Using that reference template globally regressed `fn_80082BD8` to 236/232, so the combined candidate retains by-value `InRange` for that function.

`fn_80082CC0` remains 86/88 after introducing `assignName`; `fn_80082AB0` remains 284/296 and was kept from Attempt 5. No exact general C++ idiom for that integer CR0 lifetime was established by the lookup: the Matching collision query does show `mfcr r29` at 0x1e8 and `mtcrf 128,r29` at 0x3d0 across code and calls, but it involves a floating-point comparison. `view_convert_point` also uses CR save/restore in its prologue/epilogue, which is not the same evidence. See [collision disassembly and source](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt6-precedent.md).

For symbol conventions, existing Matching `x_string_search.cpp`, `x_string_mutation.cpp` and `x_string_copy_ctor.cpp` declare or define the retail spelling with `extern "C"`; class-scoped compiler spellings in this experiment are mapped only in a separate scratch object via objcopy. `tools/symfix.py` supports per-object symbol mappings. Any future integration must prove these mappings in a full retail link. No asm or production change was made.

| Function | Result |
| --- | --- |
| `fn_80082434` | OK 113/113 |
| `fn_800825F8` | OK 115/115 |
| `fn_800827C4` | OK 122/122 |
| `fn_800829AC` | OK 65/65 |
| `fn_80082AB0` | FAIL size 284/296 |
| `fn_80082BD8` | OK 58/58 |
| `fn_80082CC0` | FAIL 86/88 first@0944 reloc=None/None |
| `fn_80082E20` | OK 7/7 |
| `fn_80082E3C` | OK 5/5 |
| `fn_80082E50` | OK 6/6 |
| `fn_80082E68` | OK 6/6 |
| `fn_80082E80` | OK 46/46 |
| `CTextGroup::Unload` | OK 16/16 |
| `fn_80082F78` | OK 15/15 |
| `fn_80082FB4` | OK 6/6 |
| `fn_80082FCC` | OK 21/21 |
| `fn_80083020` | OK 44/44 |
| `fn_800830D0` | OK 30/30 |
| `fn_80083148` | OK 13/13 |
| `fn_8008317C` | OK 23/23 |
| `fn_800831D8` | OK 28/28 |
| `fn_80083248` | OK 115/115 |
| `fn_80083414` | OK 132/132 |
| `fn_80083624` | OK 149/149 |
| `fn_80083878` | OK 113/113 |
| `fn_80083A3C` | OK 9/9 |
| `fn_80083A60` | OK 20/20 |
| `fn_80083AB0` | OK 34/34 |
| `fn_80083B38` | OK 14/14 |
| `fn_80083B70` | OK 54/54 |

[Two remaining source/disassembly comparisons](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt6-diffs.md) · [Attempt 5 fn_80082CC0 scheduler trace](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt6-sched2.md). Candidate: `batch2-attempt6-combined.cpp` / `batch2-attempt6-combined-fixed.o` in the work folder. No promotion; retail DOL SHA-1 remains OK.
