# CTextGroup Batch 1: first scratch build

Neon, the 19 supplied definitions compiled under stock `-O2 -G0` and **10/19** passed relocation-aware comparison. The CSounds/partial-link work was committed and pushed as `4500feb`. Other tracked decomp files are already modified or deleted in the working tree; they were preserved, so the overall tracked working tree is not clean.

The retail split object exports raw `CTextGroup::Unload` (text offset `0xB04` relative to the suite). A scratch-only `objcopy --redefine-sym CTextGroup_Unload=CTextGroup::Unload` was applied to a separate object before verification. The other names in the supplied candidate were verified against their exact retail symbols.

Searches found uses of `m_EmptyData__Q25x_std6string` throughout `src/game` and an existing `x_std::string` declaration in `src/game/GC_DVD.hpp`; no matching shared CPlainTextFileParser or CIndexedStringGroup header appeared in the targeted search. There is no top-level `include/` directory in this checkout. A disassembly scan of the 0x1814-byte block found no floating-point instructions (this does not prove all data references or original flags).

Compilation used `ngccc.exe` through wibo, with `-O2 -G0 -x c++ -I src -DTARGET_GC -DNDEBUG=1 -DBUILD_VERSION=0 -DVERSION_GJXP51`. Source, raw object, renamed object and results are preserved in `analysis-notes/work/scene-effects-swoosh-textgroup/`. No production source, split or promotion was changed.

## All 19 verification results

| Function | Result |
| --- | --- |
| `fn_80082E20` | FAIL 4/7 first@09f8 reloc=None/None |
| `fn_80082E3C` | FAIL 3/5 first@0a0c reloc=None/None |
| `fn_80082E50` | OK 6/6 |
| `fn_80082E68` | OK 6/6 |
| `fn_80082E80` | FAIL 44/46 first@0ab4 reloc=None/None |
| `CTextGroup::Unload` | OK 16/16 |
| `fn_80082F78` | OK 15/15 |
| `fn_80082FB4` | OK 6/6 |
| `fn_80082FCC` | OK 21/21 |
| `fn_80083020` | FAIL size 172/176 |
| `fn_800830D0` | FAIL size 116/120 |
| `fn_80083148` | FAIL 12/13 first@0d38 reloc=None/None |
| `fn_8008317C` | OK 23/23 |
| `fn_800831D8` | OK 28/28 |
| `fn_80083A3C` | OK 9/9 |
| `fn_80083A60` | FAIL 18/20 first@1640 reloc=None/None |
| `fn_80083AB0` | OK 34/34 |
| `fn_80083B38` | FAIL 12/14 first@1710 reloc=None/None |
| `fn_80083B70` | FAIL 22/54 first@175c reloc=None/('R_PPC_REL14', '.text+0x000005b0') |

The complete retail and candidate disassemblies for all nine failing functions are in [batch1-diffs.md](../runs/sessions-work/scene-effects-swoosh-textgroup/batch1-diffs.md). Relocation-aware word scores are reported only for equal-size functions; size mismatches are not assigned a misleading word score.
