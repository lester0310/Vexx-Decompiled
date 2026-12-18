# CTextGroup Batch 2 Attempt 3

Neon, the stock `-O2 -G0` scratch candidate passes **23/30** relocation-aware checks. The five previously equal-size misses are now exact: `fn_80082434` 113/113, `fn_800825F8` 115/115, `fn_80082E3C` 5/5, `fn_80083020` 44/44, and `fn_80083148` 13/13. All 18 prior passes remained green.

Seven functions remain. All were compared individually against the retail suite object after renaming `CTextGroup_Unload` on a separate scratch object. See [their full current source and both disassemblies](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt3-diffs.md).

The scoped `XStringLocal` candidate uses `reinterpret_cast<XString*>(&path)` for the existing string API. `IsValidHistIndex` is used with the original positive guard; the requested inverted warning-first branch layout was not yet applied, so it remains a separate targeted test. The current `fn_80082BD8` is the exact supplied block. `fn_80082AB0` uses the requested `int loaded` form. All test source is scratch only, with no production edit or promotion.

| Function | Result |
| --- | --- |
| `fn_80082434` | OK 113/113 |
| `fn_800825F8` | OK 115/115 |
| `fn_800827C4` | FAIL size 480/488 |
| `fn_800829AC` | FAIL size 268/260 |
| `fn_80082AB0` | FAIL size 284/296 |
| `fn_80082BD8` | FAIL size 236/232 |
| `fn_80082CC0` | FAIL size 348/352 |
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
| `fn_80083624` | FAIL 61/149 first@11f0 reloc=None/None |
| `fn_80083878` | FAIL 40/113 first@14bc reloc=None/None |
| `fn_80083A3C` | OK 9/9 |
| `fn_80083A60` | OK 20/20 |
| `fn_80083AB0` | OK 34/34 |
| `fn_80083B38` | OK 14/14 |
| `fn_80083B70` | OK 54/54 |

Candidate: `analysis-notes/runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt3.cpp` and `batch2-attempt3-fixed.o`; prior 18/30 candidate remains intact. The DOL SHA-1 remains OK.
