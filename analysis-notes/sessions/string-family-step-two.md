# Step two: string-region function index

This is an address-region inventory, not proof that all unnamed routines belong to x_std::string. Names are inherited from the existing map. Calls are static sites, including indirect calls where visible.

| Start | End exclusive | Bytes | Symbol | Calls | Incoming sites |
| --- | --- | ---: | --- | --- | ---: |
| 0x80014CB0 | 0x80014D84 | 212 | __as__Q25x_std6stringFRCQ25x_std6string | Delete__Q25x_std6stringFv, INDIRECT, __nwa__FUiPCci, clear__Q25x_std6stringFv, x_memcpy_pointer | 135 |
| 0x80014D84 | 0x80014EA8 | 292 | __as__Q25x_std6stringFPCc | Delete__Q25x_std6stringFv, INDIRECT, __builtin_vec_delete, __nwa__FUiPCci, clear__Q25x_std6stringFv, x_memcpy_pointer, x_strlen__FPCc | 87 |
| 0x80014EA8 | 0x80015058 | 432 | reserve__Q25x_std6stringFUi | Delete__Q25x_std6stringFv, INDIRECT, __builtin_vec_delete, __nwa__FUiPCci, x_memcpy_pointer | 37 |
| 0x80015058 | 0x80015294 | 572 | fn_80015058 | INDIRECT, __nwa__FUiPCci, x_memcpy_pointer, x_strlen__FPCc | 6 |
| 0x80015294 | 0x80015358 | 196 | fn_80015294 | none | 4 |
| 0x80015358 | 0x8001542C | 212 | fn_80015358 | fn_802214BC, x_memcpy__FPvPCvi | 2 |
| 0x8001542C | 0x80015648 | 540 | fn_8001542C | INDIRECT, __nwa__FUiPCci, fn_80221504, x_memcpy_pointer, x_strlen__FPCc | 1 |
| 0x80015648 | 0x80015884 | 572 | fn_80015648 | INDIRECT, __nwa__FUiPCci, fn_80221504, x_memcpy_pointer, x_strlen__FPCc | 1 |
| 0x80015884 | 0x80015938 | 180 | fn_80015884 | __as__Q25x_std6stringFPCc, fn_8003C0AC | 11 |
| 0x80015938 | 0x80015A88 | 336 | fn_80015938 | Delete__Q25x_std6stringFv, INDIRECT, __as__Q25x_std6stringFRCQ25x_std6string, __nwa__FUiPCci, reserve__Q25x_std6stringFUi, x_memcpy_pointer, x_strlen__FPCc | 2 |
| 0x80015A88 | 0x80015C1C | 404 | fn_80015A88 | Delete__Q25x_std6stringFv, INDIRECT, __nwa__FUiPCci, reserve__Q25x_std6stringFUi, x_memcpy_pointer, x_strlen__FPCc | 1 |
| 0x80015C1C | 0x80015C30 | 20 | set_string_allocator__FPFUi_PvPFPv_v | none | 2 |
| 0x80015C30 | 0x80015CA4 | 116 | Delete__Q25x_std6stringFv | INDIRECT, __builtin_vec_delete | 547 |
| 0x80015CA4 | 0x80015D4C | 168 | __ct__Q25x_std6stringFRCQ25x_std6string | INDIRECT, __nwa__FUiPCci, x_memcpy_pointer | 115 |
| 0x80015D4C | 0x80015E00 | 180 | __ct__Q25x_std6stringFPCc | INDIRECT, __nwa__FUiPCci, x_memcpy_pointer, x_strlen__FPCc | 79 |
| 0x80015E00 | 0x80015ED8 | 216 | fn_80015E00 | Delete__Q25x_std6stringFv, INDIRECT, __nwa__FUiPCci, resize__Q25x_std6stringFUic, x_memcpy_pointer | 1 |
| 0x80015ED8 | 0x80015FAC | 212 | assign__Q25x_std6stringFUic | Delete__Q25x_std6stringFv, INDIRECT, __nwa__FUiPCci, resize__Q25x_std6stringFUic, x_memset__FPvii | 1 |
| 0x80015FAC | 0x80015FB4 | 8 | x_data__Q25x_std6stringFv | none | 7 |
| 0x80015FB4 | 0x80016020 | 108 | x_resize__Q25x_std6stringFUi | maximum_unsigned__FRCUiRCUi, reserve__Q25x_std6stringFUi | 5 |
| 0x80016020 | 0x8001609C | 124 | resize__Q25x_std6stringFUic | reserve__Q25x_std6stringFUi, x_memset__FPvii | 4 |
| 0x8001609C | 0x800160B8 | 28 | clear__Q25x_std6stringFv | none | 25 |
| 0x800160B8 | 0x80016130 | 120 | fn_800160B8 | reserve__Q25x_std6stringFUi, x_memcpy_pointer | 2 |
| 0x80016130 | 0x800161C0 | 144 | __apl__Q25x_std6stringFPCc | reserve__Q25x_std6stringFUi, x_memcpy_pointer, x_strlen__FPCc | 24 |
| 0x800161C0 | 0x80016230 | 112 | fn_800161C0 | reserve__Q25x_std6stringFUi, x_memcpy_pointer | 3 |
| 0x80016230 | 0x800162C8 | 152 | fn_80016230 | reserve__Q25x_std6stringFUi, x_memcpy_pointer | 6 |
| 0x800162C8 | 0x8001633C | 116 | append__Q25x_std6stringFPCcUi | reserve__Q25x_std6stringFUi, x_memcpy_pointer | 6 |
| 0x8001633C | 0x800163B0 | 116 | append__Q25x_std6stringFUic | reserve__Q25x_std6stringFUi, x_memset__FPvii | 6 |
| 0x800163B0 | 0x80016474 | 196 | fn_800163B0 | reserve__Q25x_std6stringFUi, x_memcpy__FPvPCvi, x_memcpy_pointer | 1 |
| 0x80016474 | 0x80016524 | 176 | fn_80016474 | reserve__Q25x_std6stringFUi, x_memcpy__FPvPCvi, x_memcpy_pointer, x_strlen__FPCc | 2 |
| 0x80016524 | 0x800165BC | 152 | fn_80016524 | reserve__Q25x_std6stringFUi, x_memcpy__FPvPCvi, x_memset__FPvii | 4 |
| 0x800165BC | 0x80016668 | 172 | fn_800165BC | fn_802214BC, x_memcpy__FPvPCvi | 5 |
| 0x80016668 | 0x800166BC | 84 | fn_80016668 | fn_80014AE8, x_memset__FPvii | 5 |
| 0x800166BC | 0x800166D0 | 20 | swap__Q25x_std6stringFRQ25x_std6string | none | 1 |
| 0x800166D0 | 0x80016764 | 148 | fn_800166D0 | x_memcmp__FPCvT0i | 1 |
| 0x80016764 | 0x800167C4 | 96 | fn_80016764 | x_strcmp__FPCcT0 | 8 |
| 0x800167C4 | 0x80016868 | 164 | find__Q25x_std6stringCFPCcUi | none | 18 |
| 0x80016868 | 0x800168C8 | 96 | rfind__Q25x_std6stringCFcUi | none | 3 |
| 0x800168C8 | 0x80016974 | 172 | rfind__Q25x_std6stringCFPCcUi | none | 6 |
| 0x80016974 | 0x80016A0C | 152 | fn_80016974 | none | 4 |
| 0x80016A0C | 0x80016A48 | 60 | fn_80016A0C | none | 2 |
| 0x80016A48 | 0x80016A84 | 60 | x_to_lower__Q25x_std6stringFv | none | 7 |
| 0x80016A84 | 0x80016A88 | 4 | fn_80016A84 | none | 0 |
| 0x80016A88 | 0x80016A8C | 4 | fn_80016A88 | none | 0 |
| 0x80016A8C | 0x80016CEC | 608 | fn_80016A8C | fn_80017008, fn_8001726C, fn_80032A14, fn_80032A3C | 0 |

## First leaf candidates

- x_data: 0x80015FAC–0x80015FB4, 8 bytes. Loads object word +0 and returns it. No calls or globals. Pointer return type follows the mapped name and usage; instructions alone establish a word return.
- clear: 0x8001609C–0x800160B8, 28 bytes. Writes zero byte through object +0, reloads that pointer, then writes zero word at pointer -8. No allocation or calls. Requires writable storage and a prefix; full ownership remains step three.
- swap: 0x800166BC–0x800166D0, 20 bytes. Exchanges object word +0 between this and the argument. No calls, globals or allocation.
- x_to_lower: 0x80016A48–0x80016A84, 60 bytes. Null/empty check, unsigned byte scan, converts ASCII A–Z by adding 32. No calls and no quickLower table dependency.

## Boundaries and handoff

44 mapped entries total 8,252 bytes; the region spans 8,252 bytes from 0x80014CB0 to 0x80016CEC. It includes the already matched 20-byte allocator setter. Do not call all 44 entries string methods: unnamed routines require semantic confirmation. No new source split or Matching flag has been applied.

The four candidate sketches are saved in evidence/string-leaf-candidates.cpp.txt. They describe observed operations and are not compiled or validated matches. The reload in clear must be preserved until aliasing and storage rules are established.

Next: step three, buffer ownership and mutation semantics, using Astra at medium reasoning. Escalate conflicting cross-function layout evidence to Sol. Step four is the later Luna compile/objdiff loop.

## Reference-count correction from step five

Incoming-call totals in the original step-two JSON may include stale generated
assembly files from previous splits. For the lifecycle cluster, use
sessions/string-lifecycle-step-five.md and evidence/string-lifecycle-active-callgraph.json:
only currently active config.json units are scanned, and addresses are deduplicated.
