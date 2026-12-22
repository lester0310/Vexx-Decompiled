---
unit: game/morph_targets
symbol: fn_800FBDA0
status: pending
score: 0/2
updated: 2026-12-22
levers: [-mps-float]
---

# Morph target data and blending

Target indices are unsigned shorts. Each range consists of a signed count and start. The retail blend loop assumes a valid target and keeps up to four weights per entry.

## Attempts

- 2026-12-22: With the paired-single frame setting used by morph_evaluate, fn_800FBF80 matches 125/134. An unsigned final slot prevented sharing of scaled offsets across the branch. Still differs in a slot load and f0/f13 in the clamp. fn_800FBDA0 emits 484/480 bytes. The material manager check needs a symbol mapping from CPrecisePathFollower__IsEmpty to CPrecisePathFollower::IsEmpty before promotion. Neither function linked into the DOL.
- 2026-12-22: Added the IsEmpty symbol mapping. Literal constant probe reached 131/134 before relocation checks. Search loop load order remains unresolved. Unit remains 0/2.
