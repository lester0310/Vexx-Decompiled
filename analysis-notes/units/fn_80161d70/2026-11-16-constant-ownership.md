# `fn_80161d70` constant ownership investigation — 2026-11-16

## Result

The two constant values are byte-identical, but the unit remains NonMatching
at **57/70**. The relocation issue and the stack-frame mismatch must both be
resolved before promotion. No split, source, or matching status was changed.

- Retail object relocations at text offsets `0xd2` and `0xe2` target
  `lbl_80276530` (`R_PPC_ADDR16_HA` and `R_PPC_ADDR16_LO`). Its address is
  `0x80276530`, size 8, alignment 8 in `config/GJXP51/symbols.txt`.
- The compiled object's corresponding relocations target local `.rodata`.
  `powerpc-eabi-objdump -s -j .rodata` reports `4330000080000000`.
- Independently mapping virtual addresses through the section table of the
  SHA-verified `build/GJXP51/main.dol` shows the same eight bytes at
  `0x80276530`. The next named symbol begins at `0x80276538`.
- `python3 tools/verify_unit.py game/fn_80161d70 --all` and the same command
  with `--allow-section-symbols` both return `FAIL fn_80161D70 57/70
  first@0000`. The flag does not remove the frame mismatch.
- Retail uses a 0x38-byte stack frame and compiled code a 0x30-byte frame,
  with different stack offsets. A prior sweep's unused arrays of 2, 4, 6, and
  8 floats each left the result at 57/70; those tested declarations were
  optimized away.

## Ownership lead and verification caveat

The current split for `game/fn_80161d70.cpp` has `.text` only. A previously
successful ownership technique moved a matching 8-byte bias constant into the
function's `.rodata` split. For this unit, the candidate range would be
`0x80276530`–`0x80276538`, but it has **not been tested** here. Before moving
it, establish that the splitter's auto-generated owner shrinks correctly,
inspect all references and alignment, rebuild the linked DOL, and verify the
SHA-1. The move alone cannot repair the 0x38/0x30 stack mismatch.

The older `compiler-blockers-2026-11-11.md` says `--allow-section-symbols`
checks matching section bytes. The current `tools/verify_unit.py` implementation
of `symbol_matches` accepts a section symbol paired with any other symbol when
that flag is enabled; it does not itself compare the sections' bytes or prove
address ownership. Do not rely on that flag alone to establish equivalence.
The byte and address checks above are independent evidence for this constant;
linker placement and the DOL SHA must still be verified after any split change.

## Next experiments

1. Inspect the exact stack locals and prologue/epilogue in the compiler output;
   find a semantically necessary C++ temporary whose lifetime or layout explains
   the retail frame, without changing the function's behavior.
2. In an isolated or carefully reversible experiment, assign the candidate
   rodata range to the unit, rebuild, and check section contents, relocation
   targets, all references, linked placement, and SHA. Only keep it if those
   checks and the remaining instruction comparisons pass.

## Follow-up experiments — 2026-11-16

A separate checkout at `/tmp/rea-ownership-lab` was used for the split test;
production configuration and source were not changed. The experimental split
assigned `.rodata 0x80276530–0x80276538` to the unit. The regenerated retail
split object contained `4330000080000000`, and the linked DOL with the unit
still NonMatching passed SHA-1. The section-symbol verifier returned **59/70**
(the two relocation words now accepted), with first mismatch at `0x0000`.

For a second isolated build the unit was temporarily configured Matching to
link the compiled object. Its linked instructions at `0x80161e40` and
`0x80161e50` resolve the local `.rodata` load to `0x80276530`, and the linked
DOL has `4330000080000000` at that address. The DOL SHA-1 **failed**, as
expected for the remaining 11 instruction mismatches. This confirms placement
for this build, not overall matching or that all references have been audited.
No experimental split was adopted in production.

Six source-only stack experiments were compiled with stock ProDG, then compared
against the original retail object. All retained `stwu r1,-0x30`:

| Variant | Result |
| --- | --- |
| Read `delay` through an inline pointer helper | 57/70 |
| Read `delay` through an inline const-reference helper | 57/70 |
| Local reference to `delay` | 292/280 bytes |
| Local struct holding `delay`, accessed by reference | 288/280 bytes |
| Scope the widget/type-check calculations | 57/70 |
| Name the string-length result before conversion | 57/70 |

The baseline frame contains the compiler's conversion scratch at `r1+0x10`
(high word) and `r1+0x14` (low word), saved GPRs starting at `r1+0x1c`, and
saved `f31` at `r1+0x28`; retail's corresponding offsets are `+0x18`, `+0x1c`,
`+0x24`, and `+0x30`, respectively. Same saved-register set and exact 8-byte
shift suggest additional stack area, but do not identify its source or prove
that an actual source local existed. The six variants did not uncover one.

## Instruction-by-instruction frame audit — 2026-11-16

Using the isolated split and `--allow-section-symbols`, all 11 remaining
instruction-word differences are frame allocation, restoration, or stack
displacements (retail / compiled):

| Offset | Retail | Compiled | Role |
| --- | --- | --- | --- |
| 0x00 | `stwu r1,-0x38(r1)` | `stwu r1,-0x30(r1)` | allocate frame |
| 0x08 | `stfd f31,0x30(r1)` | `stfd f31,0x28(r1)` | save f31 |
| 0x0c | `stmw r29,0x24(r1)` | `stmw r29,0x1c(r1)` | save r29–r31 |
| 0x10 | `stw r0,0x3c(r1)` | `stw r0,0x34(r1)` | save link register |
| 0xc8 | `stw r3,0x1c(r1)` | `stw r3,0x14(r1)` | integer conversion low word |
| 0xd8 | `stw r0,0x18(r1)` | `stw r0,0x10(r1)` | conversion high word |
| 0xe4 | `lfd f1,0x18(r1)` | `lfd f1,0x10(r1)` | load conversion double |
| 0x100 | `lwz r0,0x3c(r1)` | `lwz r0,0x34(r1)` | restore link register |
| 0x108 | `lmw r29,0x24(r1)` | `lmw r29,0x1c(r1)` | restore r29–r31 |
| 0x10c | `lfd f31,0x30(r1)` | `lfd f31,0x28(r1)` | restore f31 |
| 0x110 | `addi r1,r1,0x38` | `addi r1,r1,0x30` | release frame |

Observed calls use registers: the indirect type-info call and hierarchy call
return values in r3; the variadic `LogWarning` call sets r3/r4 and clears CR1
before calling; `fn_800F07F0` returns a pointer consumed in r3 by `x_strlen`,
whose integer result is converted using the described double scratch. The final
call uses the owner in r3 and the computed floating-point argument in f1. The
function's documented interface returns void. No instruction in this function
passes an address inside its frame as a hidden aggregate-return buffer or
accesses a visible cleanup-state local. These observations do not exclude
compiler-generated frame reservations or hidden activity inside callees.

There is a variadic call, but this assembly has only the two fixed arguments at
that site; no stack-passed argument or outgoing-argument store is visible. An
ABI or compiler reservation remains a hypothesis: the uniform difference alone
does not identify its cause. The LR save sits at an offset beyond the current
frame in both bodies, so the table's uniform shift should not be interpreted as
a contiguous newly allocated eight-byte local.

## Retail stack-use and varargs / 64-bit-local tests — 2026-11-16

Retail disassembly contains no **direct** loads or stores at `0x10(r1)` or
`0x14(r1)`. Its stack-relative accesses are the prologue/epilogue saves and
restores, and conversion scratch at `0x18`/`0x1c`, as listed above. This is
consistent with an unaccessed reservation, but does not prove what the space is
for: a callee could use caller-provided stack area, and indirect accesses or ABI
rules are not settled solely by scanning this function's instructions.

Nine temporary candidates were compiled with stock ProDG and compared to the
original retail split object. All retained the `stwu r1,-0x30` frame:

| Candidate | Verification result |
| --- | --- |
| Uninitialized unused `double` local | 57/70 |
| Initialized unused `double` local | 57/70 |
| Unused `long long` local | 57/70 |
| Unused `double` immediately before conversion | 57/70 |
| Block-scoped unused `double` | 57/70 |
| Inline wrapper around the existing variadic warning call | 57/70 |
| Variadic function-pointer call to the same warning | 57/70 |
| `format(printf,2,3)` prototype attribute | 57/70 |
| Fixed-argument warning prototype, diagnostic only | 276/280 bytes |

The fixed prototype is not a valid production replacement for the established
variadic declaration; it was tested only to observe call lowering. The other
variants did not alter the two relocation differences in the original retail
split, so their 57/70 scores are directly comparable to the original baseline.
Unused local declarations cannot demonstrate what would happen with an actually
materialized 8-byte object; introducing volatile accesses, extra calls, or
invented arguments merely to force allocation would change observable behavior
and is not a match. Temporary sources are under `/tmp/rea-stack-experiment`.
No candidate was adopted and the unit remains NonMatching.

## Callee prototype and outgoing-argument audit — 2026-11-16

The current unit declares all callees locally, not through authoritative class
headers. Searches of `src` headers found no declarations for `LogWarning`,
the type-info virtual function, hierarchy helper, or `fn_800F07F0`. Other source
units provide corroboration but are themselves reconstructed declarations, not
proof of original headers:

| Callee | Current declaration / evidence | Confidence and open questions |
| --- | --- | --- |
| `LogWarning__5CGameFPCce` | `void (void*, const char*, ...)`; same variadic declaration in `text_iterator_cause.cpp` and other callers. The symbol name encodes a CGame method, `const char*`, and ellipsis. | Variadic shape is supported by symbol and retail callee prologue; no authoritative original header located. |
| indirect type-info call | `void* (*)(void*)` called with adjusted `this`; result compared and dereferenced as a type-info pointer. | Assembly supports one register argument and pointer-like return; exact C++ type, qualifiers and original prototype remain unknown. |
| hierarchy helper | `int (const void*, void*)`; the mangled symbol encodes two pointers to const `dynamic_cast_info_type`. Other current source declarations differ in `const`. | Retail caller passes two pointer values in r3/r4 and compares r3 with zero. Exact return and const qualifiers remain unverified; no stack argument visible. |
| `fn_800F07F0` | `void* (void*)`; `astani_decode_char.cpp` declares `char* (void*)`. | Retail caller passes an object pointer and feeds r3 to `x_strlen`; pointer-like return is supported. Precise type/constness unknown. The suite file is a placeholder and is not an authoritative signature. |
| `x_strlen__FPCc` | `int (const char*)`; `src/game/x_string.hpp` independently declares `int x_strlen(const char*)`. | Return in r3 and signed conversion via `xoris 0x8000` corroborate signed integer treatment; exact original typedef not proven. |
| `fn_800D3F98` | `void (void*, float)` only in this unit; suite source is a placeholder. | Retail passes owner in r3 and float in f1; exact higher-level signature unknown. |

Retail call-site inspection found **no direct stores to `8(r1)` through
`24(r1)` that supply call arguments**. At 0xd8 the store at `24(r1)` is the
high word of the signed-integer-to-double conversion, and at 0xe4 that same
slot is read by `lfd`, not passed as a call argument. This does not prove the
absence of reserved outgoing space or indirect callee accesses.

Retail `LogWarning` at `0x80042a50` allocates its own 0x70-byte frame, then
spills r4–r10 and conditionally f1–f8 into that **callee frame**. That supports
variadic handling but does not demonstrate a required eight-byte caller-frame
reservation. Earlier inline-wrapper, function-pointer and format-attribute
experiments left the caller frame unchanged; the fixed-prototype diagnostic
removed an instruction and remained 0x30, so it is not a valid signature fix.
No evidence found here identifies the cause of the retail 0x38 frame. No
production source, prototype or status was changed.

## Packing, outgoing arguments and compiler-command audit — 2026-11-16

The requested diagnostic variants were compiled with the existing stock ProDG
command and compared against the original retail object; all experiments stayed
in `/tmp/rea-abi-experiment` and no production changes were made.

| Candidate | Result | Frame |
| --- | --- | --- |
| `#pragma pack(1)` | 57/70 | 0x30 |
| `#pragma pack(8)` | 57/70 | 0x30 |
| `#pragma options align=power` | 57/70 | 0x30 |
| `#pragma options align=mac68k` | 57/70 | 0x30 |
| `#pragma pack(push, 8)` / `pop` | 57/70; compiler warned both pragmas malformed | 0x30 |
| Add eight integer varargs to warning call | 316/280 bytes | 0x38 |
| Add one double vararg to warning call | 288/280 bytes | 0x30 |
| Add a separate ten-argument diagnostic call | 328/280 bytes | 0x38 |

The two large-argument diagnostics demonstrate that this compiler can increase
this caller's frame by eight bytes when outgoing arguments overflow registers.
Both generate additional argument setup and stores at `8(r1)` and `12(r1)`;
retail contains neither sequence. They change the call's argument list or add
an external call, so they are **not** valid matching implementations and do
not prove the retail frame was caused by outgoing arguments. A pragma accepted
without warnings is not evidence the compiler honored it; the tested unit has
no relevant packed aggregate, and none of these tests demonstrates a valid
packing lever.

`ninja -t commands` shows identical compile options for this unit and the
matching comparison units `fn_8015d128` and `fn_80197a34`: ProDG 3.9.3
`ngccc.exe`, `-O2`, `-G0`, `-x c++`, same includes and defines. This is a
comparison of actual commands, not proof of every compiler-internal pass.
No `-O4`, `-inline`, or `-ipa` was present, and alternate flags were not used
for matching experiments. ProDG is the SN toolchain used by this project;
CodeWarrior-specific pragma behavior should not be assumed to apply to it.

The tested declarations and source shapes do not exhaust all possible local or
ABI causes. The observed outgoing-argument effect provides a useful compiler
behavior to investigate, not a production fix or evidence that retail passed
additional arguments.
