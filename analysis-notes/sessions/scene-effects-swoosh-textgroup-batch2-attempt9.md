# CTextGroup Attempt 9

Neon, the verified scratch candidate passes **29/30**. The retail DOL string at `lbl_80262184` is `Loaded messages from text group: %s (%i messages)\n`. Passing the signed string count to `Print__7CDebugIFiPCce` makes `fn_80082AB0` match **74/74**, including the `srawi.` word. All 28 previous matches remain green.

`fn_80082CC0` remains 86/88: the two adjacent instructions at 0x944 and 0x948 are swapped. The real-`new` experiment also scored 86/88 but its first failure is the allocation symbol relocation `__builtin_new` vs `__nw__FUi`, so its score is not evidence that its other instructions are equivalent. Its scratch constructor uses an inline wrapper around `fn_800AD8E8` and a real `x_std::string`, and emits a real `__builtin_new` call; that allocation ABI mapping has not been audited for integration.

The correct GCC 2.95 spelling `-fsched-verbose-9` was accepted. In BB 6 the sched2 output records `Ready list (t = 8): 169 171 163`, then issues 163 on LSU and 171 on IU2; full [sched1](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt9-sched.md) and [sched2](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt9-sched2.md) traces are retained. They do not explicitly print the ready-list sort priority or register weight, so the exact tiebreak remains an inference.

Existing matching string implementations expose retail spellings via `extern "C"` wrappers, while `tools/symfix.py` supports audited per-object renames. This candidate uses six scratch objcopy renames for the member spellings and `CTextGroup::Unload`; they still require full-link verification before promotion.

| Function | Result |
| --- | --- |
| `fn_80082434` | OK 113/113 |
| `fn_800825F8` | OK 115/115 |
| `fn_800827C4` | OK 122/122 |
| `fn_800829AC` | OK 65/65 |
| `fn_80082AB0` | OK 74/74 |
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

## Object sections

```text
There are 6 section headers, starting at offset 0x3a98:

Section Headers:
  [Nr] Name              Type            Addr     Off    Size   ES Flg Lk Inf Al
  [ 0]                   NULL            00000000 000000 000000 00      0   0  0
  [ 1] .text             PROGBITS        00000000 000034 001814 00  AX  0   0  4
  [ 2] .rela.text        RELA            00000000 0025f4 00147c 0c   I  3   1  4
  [ 3] .symtab           SYMTAB          00000000 001848 0006d0 10      4   4  4
  [ 4] .strtab           STRTAB          00000000 001f18 0006dc 00      0   0  1
  [ 5] .shstrtab         STRTAB          00000000 003a70 000026 00      0   0  1
Key to Flags:
  W (write), A (alloc), X (execute), M (merge), S (strings), I (info),
  L (link order), O (extra OS processing required), G (group), T (TLS),
  C (compressed), x (unknown), o (OS specific), E (exclude),
  D (mbind), v (VLE), p (processor specific)

```

[Remaining disassemblies](../runs/sessions-work/scene-effects-swoosh-textgroup/batch2-attempt9-cc0-diffs.md). No production changes or promotion.
