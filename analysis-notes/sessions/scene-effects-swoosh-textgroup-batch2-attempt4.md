# CTextGroup Batch 2 Attempt 4

Neon, the stock `-O2 -G0` scratch candidate passes **25/30** relocation-aware checks. `fn_800827C4` now matches 122/122 and `fn_80083624` matches 149/149; all 23 previously passing functions remain green. The real `x_std::string` class in `src/game/GC_DVD.hpp` is one pointer with an inline constructor and destructor; the scratch experiment declares non-inline copy/other methods to test call codegen, without changing that header. Its emitted constructor symbol differs from retail and has not been automatically aliased.

| Function | Result |
| --- | --- |
| `fn_80082434` | OK 113/113 |
| `fn_800825F8` | OK 115/115 |
| `fn_800827C4` | OK 122/122 |
| `fn_800829AC` | FAIL 59/65 first@05ac reloc=('R_PPC_REL24', '__ct__Q25x_std6stringFRCQ25x_std6string')/('R_PPC_REL24', '__Q25x_std6stringRCQ25x_std6string') |
| `fn_80082AB0` | FAIL size 284/296 |
| `fn_80082BD8` | FAIL 56/58 first@07c8 reloc=None/None |
| `fn_80082CC0` | FAIL 81/88 first@0944 reloc=None/None |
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

Full current source plus both disassemblies for the five misses: [attempt 4 diffs](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt4-diffs.md). [GCSE dumps for fn_800829AC and fn_80082AB0](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt4-gcse.md) preserve the full function-pass output.

The candidate uses the direct `bool` expression variant for `loaded`; the `IsLoaded()` helper variant remains untested. It uses the requested inverted InRange guard and parser macro. `fn_80082CC0` uses a scoped real `x_std::string` with automatic destruction. Its generated symbols and control flow still require verification. Candidate source and renamed object remain in `analysis-notes/work/scene-effects-swoosh-textgroup/`. There were no production changes or promotions.
