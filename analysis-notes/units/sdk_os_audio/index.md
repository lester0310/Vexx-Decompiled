---
unit: game/sdk_os_audio
symbol: fn_8003153C
status: matched
score: 2/2
updated: 2026-12-22
levers: [fixed-address registers]
---

# sdk_os_audio

CodeWarrior GC/1.2.5n unit. Background: [the SDK note](../../sessions/2026-12-21-codewarrior-sdk-code.md).

## Attempts

- 2026-12-21: `fn_800316F8` exact. `fn_8003153C` is 110/111: retail keeps a dead `clrlwi r5,r0,16` in the last mail poll. About 700 variable type and loop variants tried, best 97.7% similarity.
- 2026-12-22: about 320 more variants (assignment in the loop condition, inline mail readers, `& 0xFFFF` reads, `u32` mail). No change: still 110/111, only the dead `clrlwi r5,r0,16`.
- 2026-12-22 (assembly exception): 1/2. `fn_8003153C` is still one instruction short: retail keeps a dead `clrlwi r5,r0,16` in the last mail loop. 42 forms of the loop and of the mail expression (types, inline readers, assignment in the condition, casts, order) did not give it.
- 2026-12-22 (assembly exception): 1/2. `fn_8003153C` is still open. About 3,900 generated forms were tried. With a 64-bit `mail` the missing `clrlwi r5,r0,16` appears (111/111 instructions, 4 differ), but retail also loads the constant 0x8AC later and keeps DSP_CONTROL in r0, not r3. That suggests that `mail` was in use until after scheduling. Empty checks, inline helpers and blocks did not reproduce it.
- 2026-12-22: `fn_8003153C` narrowed to one register, still 1/2. The missing instruction and the schedule come from a 64-bit OR of the two mail halves. `mail = (long long)(high << 16) | DSP_MAIL_FROM_LOW;` has the right length, 2 instructions differ. With the low half read into a local first and `(void)mail;` after it, 1 differs: `high` is in r3, retail has r5. Retail needs one more value alive next to `high` before the OR. Exact forms exist, for example `(long long)(high << 16 | high) | DSP_MAIL_FROM_LOW`, but they put the high half in twice, so they compute a wrong mail and hide the meaning. That is a fakematch by `docs/matching-method.md` and was not used. About 18,000 forms compared; the open question is which real expression uses `high` once more.
- 2026-12-22: **2/2.** The dead `clrlwi r5,r0,16` is what is left of a check of the DSP's reply whose result is not used: `(mail | DSP_MAIL_FROM_LOW) != DSP_READY;`. The code does not fix the constant: 0, 5 and 0x80000000 do not match, but 0x12345678 does. 0x80544348 comes from the boot program in this file, which sends 0x0054 (the hardware sets the top bit) and 0x4348. That it was a debug assertion is an inference. `lbl_802A26F0` now comes from source (`.data` 0x802A26F0-0x802A2770).
