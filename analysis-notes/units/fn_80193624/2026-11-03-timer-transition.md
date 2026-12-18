# `fn_80193624` timer transition

Retail listing: `build/GJXP51/asm/game/fn_80193624.s` (`0x80193624`–`0x801936B4`, `0x90` bytes).

The routine leaves the object unchanged when the timer at `self + 0xB00` equals `lbl_8027CCA8` (`-1`). Otherwise, positive timer values are reduced by the float argument and clamped to `lbl_8027CCAC` (`0`). Once the stored timer is positive, it advances the scalar at `self + 0xAFC` by one `fn_80117414` step toward `lbl_8027CCB0` (`1`), using `lbl_8027CCB4` (`0.1`) as the interpolation fraction.

The source also preserves the PPC unordered-float behavior seen in the listing: unordered comparisons do not take the initial `ble`, and the subsequent unordered comparison takes the clamp path. The unit remains `NonMatching`; no compiler comparison was run.
