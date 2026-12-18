# Pilot result — `fn_8019c2ac` — 2026-11-11

**MATCHED: 71/71 instructions, 284 B.** All three gates green:
`verify_unit --all` OK, `asmcheck` 0, link + DOL SHA-1 OK.

Model: `deepseek/deepseek-v4-pro` (the requested `opencode/claude-opus-5-5`
could not run: the opencode org balance is empty).

## What the retail shape actually was

The unit had been classified as a closed register/scheduling tie. It was pure
source shape. Final source:

- `container+4` base with `range[2] - range[1]` inline, no `begin`/`end`
  locals: reproduces `addi r9,r9,4; lwz r11,4(r9); lwz r0,8(r9)` and the
  `mullw 0xAAAAAAAB / srawi 3` divide-by-24 idiom.
- `self+0x384` and `container+8` are re-read inside the loop; retail does not
  hoist the container base.
- `entry = (CarryEntry*)(base + i*sizeof(CarryEntry))` is a **named local** and
  `entry->actor` is re-dereferenced. That keeps `actor` reloaded through
  `lwzx r9,r31,r29`, while `entry` (`r28`) and `base` (`r31`) stay callee-saved
  across both calls. The named local is what gives `lwzx r9,r31,r29` /
  `add r28,r31,r29` the retail base-first operand order.
- `slots = (float*)(p + 0x370)` declared inside the loop so ProDG hoists
  `addi r6,r3,0x370` into the preheader after the constant loads and emits
  `stfsx f12,r6,r0` rather than an inline `self+slot*4`.

Iteration trail: 0/71 → 51/71 → 62/71 → 67/71 → 71/71.

## Optimization-flag sanity check

| Unit | -O1 | -O2 | -O3 | -Os |
| --- | --- | --- | --- | --- |
| `fn_8019c2ac` | 0/71 (280/284) | **71/71** | **71/71** | 36/71 |
| `fn_8016f20c` | 324/308 | 312/308 | 312/308 | 312/308 |
| `fn_8015d128` | 11/79 | 77/79 | 77/79 | 64/79 |

Retail matches `-O2` (and `-O3`, identical here). `-O1`/`-Os` are worse on
every unit. Production `cflags` are correct; no change.

## Consequence for the method

This unit was in the blocked registry with a "register matrix / loop hoisting"
notes line. A stronger model with a real budget (30 shell calls, incremental
build/score loop) solved it in five iterations without touching compiler flags
or inventing asm. The closed-class label was wrong for this unit.

`fn_8016f20c` (frame) and `fn_8015d128` (constant pool) remain unmoved at every
optimization level, which confirms those two classes are genuine.
