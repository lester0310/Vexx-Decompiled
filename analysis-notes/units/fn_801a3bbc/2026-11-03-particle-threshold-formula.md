# `fn_801A3BBC` particle threshold formula

Retail listing: `build/GJXP51/asm/game/fn_801a3bbc.s` (`0x801A3BBC`–`0x801A3CB8`, `0xFC` bytes). The constants are `lbl_8027F998 = 0`, `lbl_8027F99C = 1`, and `lbl_8027F9A0 = 1.6`.

The routine checks and, when needed, updates effective time for the first current particle, saves that particle's time, then reloads the global current-particle pointer and checks/updates that particle separately. If the second particle's effective time is less than or equal to one or unordered, the intermediate result is `firstTime * 1.6`; if it is greater than one, the routine preserves the retail `firstTime * 0 * 1.6` operation. It reloads the global current particle a third time, updates it if below zero or unordered, then adds `1.6` when its effective time is greater than one or unordered, and adds zero otherwise.

The source keeps the three pointer reads and the comparison differences visible: the first threshold branch treats unordered as the non-greater branch (and produces the scaled first time), while the final branch treats unordered as greater. The unit remains `NonMatching`; no compiler comparison was run.
