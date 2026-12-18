# Player mode checks and cliff orientation, 2026-12-16

Both units passed verify_unit --all, asmcheck with zero assembly instructions and the linked GJXP51 DOL SHA-1 check.

- `player_health_heal` (0e4849d, 91/91) calls the cliff orientation routine. It owns the zero literal at 0x8027C288 and uses the same symbol fixup as fn_80189190. Reusing the temporary from the mode read for the threshold preserved the fallback branch. The compiler merged two loads from offset 2548 when a single store followed all branches. Writing the result in each arm allowed it to merge the stores while keeping both loads.
- `player_swim_paddle` (2ccd60c, 116/116) checks modes 63 and 64 like player_portal_check. Keeping a second pointer and reassigning it inside the short-circuit expression gave the required subfic, adde, mr sequence and r6 scratch register. The integer mask before the zero test preserved andi. and mfcr.
