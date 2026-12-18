# CTextGroup Attempt 7

Neon, the full constructor-return candidate remains **28/30**. Neither constructor return type nor inline group initialization changed the 86/88 scheduler swap in `fn_80082CC0`. Four count/source variants for `fn_80082AB0` were tested: int, unsigned, and signed-int-count remained 284/296; narrowing count to short produced 292/296, but can change behavior for large counts and is an exploratory result, not a promotion candidate.

The Matching-object scan found integer condition mnemonic windows in `AudioInstance.o` and an adjacent `srawi.`/branch in `text_iterator_seek.o`. The first AudioInstance window does not establish that the saved condition crosses the call; the second shows a `cmpwi`/`mfcr`/conditional branch, calls, `mtcrf`, and branch. The [precedent bundle](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt7-precedents.md) includes these windows and corresponding source. We have not established a transferable source idiom or a definitive combine-pass explanation. [Full requested sched1 and combine traces](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt7-rtl.md) are preserved for independent analysis.

Existing Matching string code uses explicit `extern "C"` retail symbol spellings; `tools/symfix.py` permits per-object mappings. Attempt 7's six mappings are scratch-only and will require integration and a successful full retail link before promotion.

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

[Remaining disassemblies](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt7-diffs.md) · [All six targeted probe results](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt7-probes.txt). The retained 28/30 candidate is `batch2-attempt6-combined.cpp`; no production edits or promotions were made.
