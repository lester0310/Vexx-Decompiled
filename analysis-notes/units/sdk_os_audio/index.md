---
unit: game/sdk_os_audio
symbol: fn_8003153C
status: open
score: 1/2
updated: 2026-12-22
levers: [fixed-address registers]
---

# sdk_os_audio

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: `fn_800316F8` exact. `fn_8003153C` is 110/111: retail keeps a dead `clrlwi r5,r0,16` in the last mail poll. About 700 variable type and loop variants tried, best 97.7% similarity.
- 2026-12-22: about 320 more variants (assignment in the loop condition, inline mail readers, `& 0xFFFF` reads, `u32` mail). No change: still 110/111, only the dead `clrlwi r5,r0,16`.
- 2026-12-22 (assembly exception): 1/2. `fn_8003153C` is still one instruction short: retail keeps a dead `clrlwi r5,r0,16` in the last mail loop. 42 forms of the loop and of the mail expression (types, inline readers, assignment in the condition, casts, order) did not give it.
