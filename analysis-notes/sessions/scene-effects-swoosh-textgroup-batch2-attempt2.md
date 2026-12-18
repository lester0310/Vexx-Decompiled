# CTextGroup batch 2, attempt 2

Neon, the combined stock-flag scratch candidate passes **18/30** relocation-aware comparisons. All 17 passes from the first combined build remained green; iterating the entity table by pointer promoted `fn_80082E80` to 46/46. The `begin`/`end`/`back` shape brought `fn_80083020` to retail size and 40/44 words; the indexed-pointer spelling left `fn_80083148` at 12/13.

The Batch 1 fixes also promoted `fn_80082E20` 7/7, `fn_800830D0` 30/30, `fn_80083A60` 20/20, `fn_80083B38` 14/14, and `fn_80083B70` 54/54. `fn_80082E3C` remains 3/5 after the store-order change. Batch 2 functions `fn_80083248` and `fn_80083414` matched 115/115 and 132/132 respectively.

The combined candidate incorporates your supplied structures and bodies, with `XString::length()` and a typed `_g_Game` declaration to resolve the combined declarations. It was compiled with stock `-O2 -G0`; `CTextGroup_Unload` was renamed only on a separate scratch object to the raw retail symbol. All 30 names were selected from the retail split object in the address range; each was verified individually with relocation-aware `verify_unit.py` logic.

| Function | Result |
| --- | --- |
| `fn_80082434` | FAIL 85/113 first@0010 reloc=None/None |
| `fn_800825F8` | FAIL 109/115 first@027c reloc=None/None |
| `fn_800827C4` | FAIL size 480/488 |
| `fn_800829AC` | FAIL size 264/260 |
| `fn_80082AB0` | FAIL size 276/296 |
| `fn_80082BD8` | FAIL size 204/232 |
| `fn_80082CC0` | FAIL size 360/352 |
| `fn_80082E20` | OK 7/7 |
| `fn_80082E3C` | FAIL 3/5 first@0a0c reloc=None/None |
| `fn_80082E50` | OK 6/6 |
| `fn_80082E68` | OK 6/6 |
| `fn_80082E80` | OK 46/46 |
| `CTextGroup::Unload` | OK 16/16 |
| `fn_80082F78` | OK 15/15 |
| `fn_80082FB4` | OK 6/6 |
| `fn_80082FCC` | OK 21/21 |
| `fn_80083020` | FAIL 40/44 first@0c38 reloc=None/None |
| `fn_800830D0` | OK 30/30 |
| `fn_80083148` | FAIL 12/13 first@0d38 reloc=None/None |
| `fn_8008317C` | OK 23/23 |
| `fn_800831D8` | OK 28/28 |
| `fn_80083248` | OK 115/115 |
| `fn_80083414` | OK 132/132 |
| `fn_80083624` | FAIL size 588/596 |
| `fn_80083878` | FAIL size 436/452 |
| `fn_80083A3C` | OK 9/9 |
| `fn_80083A60` | OK 20/20 |
| `fn_80083AB0` | OK 34/34 |
| `fn_80083B38` | OK 14/14 |
| `fn_80083B70` | OK 54/54 |

Full retail and candidate disassemblies for all 12 remaining misses: [batch2-attempt2-diffs.md](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt2-diffs.md). The first combined build is also preserved as `batch2.cpp` / `batch2-fixed.o` / `batch2-results.txt`; the current best is `batch2-attempt2.cpp` / `batch2-attempt2-fixed.o` / `batch2-attempt2-results.txt` in the same work folder.

No production source, split, configuration, or promotion changes were made. The existing DOL hash remains OK.
