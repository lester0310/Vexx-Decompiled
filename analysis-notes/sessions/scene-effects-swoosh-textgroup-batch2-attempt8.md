# CTextGroup Batch 2 Attempt 8

Neon, the inline `LoadDefault` helper brings `fn_80082AB0` to **73/74**, exact 296-byte size. The only mismatch is the word at retail object offset 0x720. `fn_80082CC0` remains 86/88. All other 28 functions still pass; source and scratch-symbol-renamed objects are retained.

The explicit-return helper variant was 312/296 bytes. The candidate `existing` pointer and `operator=` return-type changes did not close `fn_80082CC0`. Follow-up count probes on the 73/74 base (`int`, unsigned, and `>0 || <0`) stayed 73/74; byte division grew to 300 bytes and a short count to 304. Narrowing has potentially different behavior and was diagnostic only.

A scan of 1,456 report-Matching objects whose immediate source contains no `asm` or `__asm__` tokens found no window satisfying the requested integer cmpwi/mfcr/branch/call/mtcrf/branch pattern, and one `srawi.`/branch window. This excludes immediate-source asm only; transitive headers were not audited. See [precedents and source](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt8-precedents.md).

ProDG rejected `-fsched-verbose=9` as invalid, so no priority/weight conclusion can be drawn from it. [Non-verbose sched1/sched2 traces](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt8-scheduler.md) are preserved. [Attempt 7 short-count disassembly](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt8-short-disassembly.md) is also included. Existing string units use direct `extern "C"` names and `tools/symfix.py` supports per-object mappings; the experiment's six aliases remain scratch-only.

| Function | Result |
| --- | --- |
| `fn_80082434` | OK 113/113 |
| `fn_800825F8` | OK 115/115 |
| `fn_800827C4` | OK 122/122 |
| `fn_800829AC` | OK 65/65 |
| `fn_80082AB0` | FAIL 73/74 first@0720 reloc=None/None |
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

[Remaining source and disassemblies](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt8-diffs.md) · [Targeted probes](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt8-probes.txt) · [Signed-count probes](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt8b-probes.txt). No production edit, split, or promotion was made.
