# fn_801b0d64 near match: 80/94 (2026-12-12)

Commits: 8611559 (59/94), 4828422 (65/94), 1011 const mix (70/94), ascending
flags (80/94). Started at 44/94.

## Levers that moved it

1. **Inline `Timer::Reset(float zero)` with a local copy for `x_std::max`.**
   `float z = zero; duration = max(duration, z); elapsed = zero;`. The copy
   goes to the stack for `max`'s `const float&`. `elapsed` is stored from the
   caller's f31, as in retail. Passing the inline parameter itself makes
   `elapsed` reload from the stack after the call.
2. **The `const` on literal-pool externs decides load placement.** An
   `extern const float` load is unchanging memory, so sched1 hoists it above
   any earlier float store. Retail keeps the 0.0 load (`lbl_8028199C`) after
   the -1.0 store but hoists the -1.0/7.0/2.0 loads. Only `lbl_8028199C` is
   declared non-const.
3. **sched1 issues a register-killing store first.** Several stores sharing
   one `li r0,0` (or `li r11,1`): the store that is the last use of the
   register (REG_DEAD) jumps ahead of the others. To reproduce retail's
   store order, order the source so that the store retail emits *first* is
   the *last* one written: flags in ascending order ending at `0x63C`, then
   `0x628 = 1`, `0x640 = 1`. The vector `Zero` writes `z, y, x` for retail's
   `y, z, x`.

## Open: stack offsets of the three max temporaries

Retail: temps at r1+8/12/16 in a 64-byte frame (raw locals 17-24 bytes).
Ours: `volatile char pad[8]` is needed for the 64-byte frame, but it is
allocated first, so the temps land at 16/20/24. Without it the frame is 56
and the temps are at 8/12/16 (76/94).

The temps are ADDRESSOF pseudos placed on the stack by `purge_addressof`,
after every declared local. That covers block-scope locals and locals of
inline functions expanded later. `float(zero)` rvalue temporaries behave the
same way. Retail's extra 8 bytes are therefore allocated after the temps,
so they must come from purge_addressof or reload. Ruled out (no slot, or the
slot lands first):
- dead address-taken locals (deleted before purge)
- empty-constructor temporaries
- a volatile array inside a late inline
- float-typed zero fields (changes code)
