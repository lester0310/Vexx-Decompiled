# CTextGroup Attempt 10

Neon, `real-new-u8` and `real-new-char` match both fn_80082AB0 74/74 and fn_80082CC0 88/88; placement-new-u8 remains 86/88. Scratch `__builtin_new` → `__nw__FUi` mapping follows the existing `fn_8019ec60.o` fixup convention. CTextGroup was reordered to retail function order, split as `game/text_group.cpp` at `.text 0x80082434..0x80083C48`, and built for verification using stock flags. It is currently configured NonMatching until the report gate passes. The remaining suite begins at 0x80083C48. Its seven per-object symbol mappings are in `tools/sym_fixups.json`.

The split source and remaining suite compiled. Strict production `verify_unit.py game/text_group --all` returned **30/30 OK**, asmcheck reported **0 asm instructions**, and the full linked `main.dol` SHA-1 passed. The compiled candidate has only `.text`, `.rela.text`, and ELF metadata sections; no `.rodata`, `.data`, or `.bss`.

**The requested progress-report gate is incomplete:** `ninja build/GJXP51/report.json` rebuilds `all_source` and failed compiling the unrelated already-modified `src/game/spawnshadowwraiths_q26bosses15cbasenormalyabufrc7vector3.cpp` at lines 23/97 due to a raw template-like symbol `Add__25CActorInfoList<6CActor,f>FP6CActor` that ProDG cannot parse as an identifier. The source was left untouched. The dashboard was not regenerated, so its displayed count is stale and should not be used to claim completion. Changes remain uncommitted for review. The CTextGroup code and retail DOL link gates did pass; the report gate did not, so the configuration was returned to NonMatching.

## Scratch variants

```text
real-new-u8 OK fn_80082AB0 74/74
real-new-u8 OK fn_80082CC0 88/88
real-new-char OK fn_80082AB0 74/74
real-new-char OK fn_80082CC0 88/88
placement-new-u8 OK fn_80082AB0 74/74
placement-new-u8 FAIL fn_80082CC0 86/88 first@0944 reloc=None/None
ctor-arg OK fn_80082AB0 74/74
ctor-arg OK fn_80082CC0 88/88
```

## Production unit verification

```text
OK fn_80082434 113/113
OK fn_800825F8 115/115
OK fn_800827C4 122/122
OK fn_800829AC 65/65
OK fn_80082AB0 74/74
OK fn_80082BD8 58/58
OK fn_80082CC0 88/88
OK fn_80082E20 7/7
OK fn_80082E3C 5/5
OK fn_80082E50 6/6
OK fn_80082E68 6/6
OK fn_80082E80 46/46
OK CTextGroup::Unload 16/16
OK fn_80082F78 15/15
OK fn_80082FB4 6/6
OK fn_80082FCC 21/21
OK fn_80083020 44/44
OK fn_800830D0 30/30
OK fn_80083148 13/13
OK fn_8008317C 23/23
OK fn_800831D8 28/28
OK fn_80083248 115/115
OK fn_80083414 132/132
OK fn_80083624 149/149
OK fn_80083878 113/113
OK fn_80083A3C 9/9
OK fn_80083A60 20/20
OK fn_80083AB0 34/34
OK fn_80083B38 14/14
OK fn_80083B70 54/54
```

[Real-new scheduler trace](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt10-real-new-sched2.md). The compiler displays scheduling priorities/dependencies, but the claimed allocation scheduling cause remains an interpretation, not separately proven by a controlled byte-only change; see the unsigned-byte/placement variant results above.
