---
unit: game/morph_targets
symbol: fn_800FBF80
status: matched
score: 2/2
updated: 2026-12-23
levers: [-mps-float, pointer-set-in-an-earlier-block]
---

# Morph target data and blending

Target indices are unsigned shorts. Each range consists of a signed count and start. The retail blend loop assumes a valid target and keeps up to four weights per entry.

## Attempts

- 2026-12-22: With the paired-single frame setting used by morph_evaluate, fn_800FBF80 matches 125/134. An unsigned final slot prevented sharing of scaled offsets across the branch. Still differs in a slot load and f0/f13 in the clamp. fn_800FBDA0 emits 484/480 bytes. The material manager check needs a symbol mapping from CPrecisePathFollower__IsEmpty to CPrecisePathFollower::IsEmpty before promotion. Neither function linked into the DOL.
- 2026-12-22: Added the IsEmpty symbol mapping. Literal constant probe reached 131/134 before relocation checks. Search loop load order remains unresolved. Unit remains 0/2.
- 2026-12-22: fn_800FBDA0 (Morph::CMorphTargetsBase::Load) 120/120. `readS32__3IffFPii` must return int: a void call leaves the r3 argument with an extra scheduler dependence and changes the order before the call. The fill loop must index the array (`offsets[i] = -1`), which adds one early copy and swaps r27/r28.
- 2026-12-22: fn_800FBF80 (Morph::CMorphTable::Add) 131/134 with literal constants, which fixed the f0/f13 clamp. Added .rodata 0x8026AE34-0x8026AE44. Left: in the search for a free slot retail loads `lwz r0,0(r7)` before `li r10,0`; ours is `li r10,0; lwzx r0,r7,r10`. About 300 loop, pointer and helper forms did not change it (best 131/134).
- 2026-12-23: Measured again: fn_800FBF80 has 134/134 instructions and 2 different, the same place as before. No new source form was tried. The PS2 code (`Add__Q25Morph11CMorphTable`) has a plain `for (slot = 0; slot < 4; ++slot)` that stops at `ids[slot] == -1` and keeps the smallest weight, so it does not explain the early `lwz r0,0(r7)`.
- 2026-12-23: fn_800FBF80 134/134, unit promoted to `Matching` (`verify_unit.py` 2/2, `asmcheck.py` 0, DOL SHA-1 OK). `int* ids = entry.ids;` is set between the first two loops, and the search for a
  free slot reads `ids[slot]`. The other loops must use `entry.ids`. Found with the dumps of `cse` and `gcse`, not by trying forms:
  - `entry.ids[slot]` puts the sum inside the load, and cse does not simplify it when `slot` is 0: `li r10,0; lwzx`. A pointer index computes the address first, which gives `lwz` before `li`.
  - With the pointer set in the block of the last loop, cse knows that it is `entry + 4` and writes `lwz r0,4(r11)` (126/134). Set before the first loop it needs a second register (96/134).
