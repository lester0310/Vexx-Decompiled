# `platform_gc_dvd_subsystem_suite` — dedicated scoping — 2026-11-11

Unit: 3,636 B, 20 functions, currently `NonMatching`.

## Headline: the 85.3% figure is not real completion

`verify_unit --all` sums size-mismatched functions at their full size. Four
functions never reach the instruction comparison:

| Function | Retail | Real byte-equal |
| --- | ---: | ---: |
| `ReadProxy` | 136 insns | **0** |
| `ProcessFilename` | 62 | 4 |
| `GAMECUBE_Synchronize` | 118 | 78 |
| `GAMECUBE_Read` | 36 | 5 |

Counting only compared instructions, the unit is **426 / 909 (46.9%)**, not
775/909.

## Function map (byte-equal, harsh metric that includes regalloc)

| Function | Insns | Equal | State |
| --- | ---: | ---: | --- |
| `ReadProxy` | 136 | 0 | completely different body; full rewrite |
| `ProcessFilename` | 62 | 4 | one extra `mr` in prologue (+4 B); regalloc tie |
| `GAMECUBE_Open` | 123 | 106 | 17 insns |
| `GAMECUBE_Synchronize` | 118 | 78 | tail structure differs; 2 insns short |
| `DVD_InitModule` | 91 | 84 | 7 |
| `GAMECUBE_AsyncLoad` | 69 | 63 | 6 |
| `InitAsyncLoad` | 68 | 63 | 5 |
| `GC_CheckDriveStatus` | 66 | 44 | 22 |
| `GAMECUBE_Close` | 43 | 30 | 13 |
| `GAMECUBE_Read` | 36 | 5 | missing redundant `mr` (closed class) |
| `DVD_KillModule` | 31 | 26 | 5 |
| `GAMECUBE_Seek` | 19 | 14 | 5 |
| `GCDVD_AsyncCallback` | 15 | 15 | exact |
| `GCDVD_KillModule1/0` | 11 | 10 | 1 each |
| `Write`/`Flush`/`Tell`/`EOF`/`FileLength` | 2 | 2 | exact |

`ReadProxy` alone is 136 instructions and 544 B of the 3,636 B unit. Its
retail body has three paths (aligned, ≤64 KB bounce, chunked stream) and uses
an indirect callback through a loaded global. The current source has the same
three-path intent but a different instruction sequence; it needs a full
rewrite against the retail disassembly, not a patch.

## Symbol fixups added

`tools/sym_fixups.json` → `platform_gc_dvd_subsystem_suite.o`:

- `fn_8000B318` → `ReadProxy`
- `GC_CheckForReset` → `fn_8000511C`
- `DVDGetDriveStatus` → `fn_80023B28`
- `x_printf` → `x_printf__FPCce`

With these the object defines `ReadProxy` at offset 0 and the link symbols are
correct; DOL SHA-1 stays green.

## Recommendation

Promotion requires all 20 functions. `ReadProxy` is the gating item and is a
multi-hour reconstruction on its own. `GAMECUBE_Read` also needs a redundant
`mr` the compiler will not emit, which is a known closed class — that alone
may make full promotion impossible with v1.76.

Suggested split:

1. **ReadProxy rewrite** (dedicated): 544 B, biggest single win, and it moves
   the unit from 46.9% toward ~62% on its own.
2. Then re-triage the remaining 15 functions; several are within a few
   instructions and may be ordinary source fixes.
3. If `GAMECUBE_Read`'s `mr` proves structural, accept the unit as
   `NonMatching` and bank the improvements rather than chase promotion.

## ReadProxy attempt — result

Two source variants were built against the current body:

1. local `register` pointer to `s_SyncReadCallback`;
2. direct load of the global (`s_SyncReadCallback`) per call.

Both produced **identical** output. The body is not source-addressable with
v1.76:

- retail frame `-64`, saved set `r22..r31`; compiled frame `-72`, `r20..r31`;
- retail materialises the callback global as `lis r31 @ha` + `lwz r9,@l(r31)`;
  compiled emits `lis r9` + `addi r31,r9` + `lwz r9,0(r31)`;
- only 56/136 instruction *opcodes* agree, 18/136 words equal.

The two extra live registers (r20/r21) are what force the larger frame, and
reducing them requires changing the lifetimes of the path-local temporaries
(`lead`, `bounce`, `readLength`, `readOffset`). That is the frame-size +
register-matrix class, which is stop-on-sight.

ReadProxy is therefore left unchanged; the unit stays `NonMatching`.
