# CTextGroup Batch 2 Attempt 5

Neon, the stock-flag scratch candidate passes **27/30** with scratch symbol mappings. `fn_800829AC` and `fn_80082BD8` now pass 65/65 and 58/58. `fn_80082CC0` improved to 86/88. `fn_80082AB0` remains 284/296 and `fn_80083878` remains 448/452. All 25 earlier matches remain green.

Scratch objcopy mappings are `CTextGroup_Unload` → `CTextGroup::Unload`, `__Q25x_std6stringRCQ25x_std6string` → `__ct__Q25x_std6stringFRCQ25x_std6string`, `find_last_of__CQ25x_std6stringPCcUi` → `find_last_of__Q25x_std6stringCFPCcUi`, both `insert__Q25x_std6stringUi...` → their `...FUi...` forms, and `__as__Q25x_std6stringPCc` → `__as__Q25x_std6stringFPCc`. These are scratch-only name mappings, not integrated or proven by a full link.

The repository contains declaration-only `__asm__` aliases, and asmcheck explicitly ignores aliases; this candidate uses objcopy instead, consistent with the repository's per-object `sym_fixups.json` mechanism. No inline assembly was added. The prior `fn_80082AB0` body was retained pending the requested pass analysis; no conclusion about exactly which pass removed the instructions is assumed.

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
| `fn_80083878` | FAIL size 448/452 |
| `fn_80083A3C` | OK 9/9 |
| `fn_80083A60` | OK 20/20 |
| `fn_80083AB0` | OK 34/34 |
| `fn_80083B38` | OK 14/14 |
| `fn_80083B70` | OK 54/54 |

[Remaining sources and disassemblies](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt5-diffs.md) · [Attempt 4 RTL, jump, CSE and scheduler traces](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt5-attempt4-rtl.md). Source and renamed object are retained as `batch2-attempt5.cpp` and `batch2-attempt5-fixed.o` in the work folder. No production edit or promotion was made.
