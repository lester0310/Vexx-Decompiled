# Collision face loader: RTL stack and register lifetimes

Target: `fn_8011E4E4`, 500 bytes at `0x8011E4E4..0x8011E6D8`.
Retained candidate: 98.08% fuzzy match, `NonMatching`.

An isolated ProDG GCC 2.95 `-O2 -G0 -x c++ -da -S` compile of the current source produced RTL dumps in `/tmp/face-rtl`. No project source or build flags were changed for this diagnostic.

## Stack assignment happens before register allocation

The initial RTL expresses each local initializer through a distinct `addressof` pseudo. In the `addressof` dump, those addresses have already become stack pointer offsets `+0x28`, `+0x2C`, and `+0x30`. They remain there through `flow`, `greg`, and final assembly. The target initializes `+0x08`, `+0x0C`, and `+0x18`. This is a local-object layout difference, not a late scheduling difference.

| Local role | Candidate offset | Target offset |
| --- | ---: | ---: |
| Three zero stores | `0x28, 0x2C, 0x30` | `0x08, 0x0C, 0x18` |
| Packed face buffer | `0x08` | `0x28` |
| Inner scratch buffer | `0x18` | `0x38` |
| Face count | `0x34` | `0x48` |
| Null pointer for fill | `0x38` | `0x4C` |
| Remaining count | `0x3C` | `0x50` |
| Block limit | `0x40` | `0x54` |
| Stack frame | `0x68` | `0x78` |

The target likely has a larger aggregate or nested local objects occupying the first `0x20` bytes of local storage. That is a source-structure hypothesis, not a recovered class identity. Earlier flat arrays, two independent objects, explicit padding, and aggregate padding variants all scored below the retained candidate; repeating those forms is unlikely to help.

## Global register allocation

The `lreg` dump records pseudo-register use and call crossings. The `greg` disposition gives the final hard register:

| Pseudo | Role from RTL and source | Uses / call crossings | Candidate register | Target role register |
| ---: | --- | ---: | --- | --- |
| 82 | `self` | 15 / 13 | `r28` | `r28` |
| 83 | `iff` | 6 / 13 | `r26` | `r26` |
| 127 | block index, initially zero | 9 / 6 | `r31` | `r29` |
| 134 | faces in current block | 25 / 8 | `r30` | `r30` |
| 138 | block limit | 3 / 9 | `r25` | `r25` |
| 141 | packed input pointer | 21 / 7 | `r31` | `r29` |
| 153 | allocated face/output pointer | 13 / 5 | `r29` | `r31` |
| 188 | next block index | 4 / 9 | `r27` | `r27` |

The stable parameter and loop-count assignments already match. The main register difference follows the block-index/input live range taking `r31` before the face pointer. Additional empty-assembly uses of `faces` and `block` immediately after allocation, construction, reading, decoding, storing, and incrementing scored no better than 95.728%. Register pinning also scored worse. The `greg` conflict and disposition lists should guide the next structural change rather than more register hints.

## Nested local-object probe

An isolated `InitBlock` with `Init1` members at offsets `0`, `4`, and `0x10` puts the three zero stores at stack `+0x08`, `+0x0C`, and `+0x18` in `addressof`. A 0x20-byte block (the `nested32` probe) also moves every other tracked local to the target offset: packed buffer `+0x28`, scratch `+0x38`, count `+0x48`, null pointer `+0x4C`, remaining `+0x50`, and limit `+0x54`. The shorter `nested20` block places packed at `+0x20` and count at `+0x40`.

The `nested32` object is exactly 500 bytes, but its fuzzy match is 92.08%, below the retained 95.728%. It saves `r23..r31` with a `0x80` frame; the target saves `r25..r31` with a `0x78` frame. It keeps packed buffer and scratch addresses in callee-saved registers, shifting `self` and `iff` to `r27` and `r24` instead of target `r28` and `r26`. Its three stores also share one zero register, whereas the target initializes three registers. Explicit block constructors, member order, embedding packed storage, and removing each existing empty-register hint did not remove the extra saved registers. The isolated objects and dumps are under `/tmp/face-nested`; no nested variant was adopted.

The disassembly identifies the live addresses more precisely: `r26` holds the packed buffer address from before the inner loop, and `r28` copies it for the `memcpy` and face-loader calls. The scratch address is recomputed as `r1+0x38` for each helper call; it is not itself long-lived. Isolated probes removing the existing register hints, making packed storage volatile, embedding it in the aggregate, and adding an empty assembly use of its address all retained the `0x80` frame and `r23..r31` save. An empty assembly use of the scratch address made register pressure worse (`r22..r31`).

## Retained 98.08% candidate

The packed buffer is now a local class, and empty `m` operands at its two inner-loop uses keep its address from occupying an extra saved register. An empty input for `block` immediately before the face-block store makes its live range overlap the allocated face pointer, assigning it target `r29`. Three initializer subtypes preserve the separate zero values. An extra empty `+r` use of `faces` immediately after allocation corrects the allocation setup order. The project build produces 125 instructions (target: 125), stack frame `0x78`, and save range `r25..r31`; `objdiff-cli` reports 98.08%. `asmcheck.py` confirms zero hand-written instructions. The opening zero initialization remains differently scheduled, so this unit stays `NonMatching`.
