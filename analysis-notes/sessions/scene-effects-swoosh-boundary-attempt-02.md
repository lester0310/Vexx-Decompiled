# CSounds split boundary: relocation scan

Neon, scanned relocations in the retail suite object only, resolving names through config/GJXP51/symbols.txt. Proposed text offset boundary is 0x1e24 (0x80082434); proposed rodata range is [0x80261f24, 0x802620f8). The address filter includes some code references (such as fn_80231024), so those entries are not data. Unknown symbols, section/addend relocations, references from other objects, and address materialization without symbolic relocation are not covered, so this is not proof of exclusive ownership. The endpoint lbl_802620F8 is excluded by the half-open interval and is referenced from inside the candidate span.

## Inside text referencing addresses outside proposed range

```text
fn_80080610 _g_Game 0x802a4a18
fn_80080754 _g_Game 0x802a4a18
fn_80080BC0 _g_Game 0x802a4a18
fn_80080BC0 fn_80231024 0x80231024
fn_80080D24 fn_80230EA4 0x80230ea4
fn_80080D24 fn_802311F8 0x802311f8
fn_80080D74 fn_80231220 0x80231220
fn_80080E28 _g_Game 0x802a4a18
fn_80080EB4 _g_Game 0x802a4a18
fn_80080F98 _g_Game 0x802a4a18
fn_80081010 _g_Game 0x802a4a18
fn_8008131C _g_Game 0x802a4a18
fn_8008131C fn_80231024 0x80231024
fn_80081398 _g_Game 0x802a4a18
fn_80081440 _g_Game 0x802a4a18
fn_800814E8 _g_Game 0x802a4a18
fn_80081578 _g_Game 0x802a4a18
fn_80081608 _g_Game 0x802a4a18
fn_80081698 _g_Game 0x802a4a18
fn_80081728 _g_Game 0x802a4a18
fn_800817C0 _g_Game 0x802a4a18
fn_80081858 _g_Game 0x802a4a18
fn_800818F0 _g_Game 0x802a4a18
fn_80081A88 _g_Game 0x802a4a18
fn_80081B44 _g_Game 0x802a4a18
fn_80081D1C _g_Game 0x802a4a18
fn_80081DB0 _g_Game 0x802a4a18
fn_80081FEC _g_Game 0x802a4a18
fn_80082084 _g_Game 0x802a4a18
fn_80082190 _g_Game 0x802a4a18
fn_800822C8 _g_Game 0x802a4a18
fn_800822C8 fn_80231024 0x80231024
fn_800822C8 lbl_802620F8 0x802620f8
fn_80082360 _g_Game 0x802a4a18
```

## Outside text referencing proposed rodata range

```text

```
