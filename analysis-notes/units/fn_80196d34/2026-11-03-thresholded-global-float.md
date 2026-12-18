# `fn_80196D34` thresholded global float

Retail range: `0x80196D34`–`0x80196D60` (`0x2C` bytes).

The listing in `build/GJXP51/asm/auto_01_80196D00_text.s` shows the function loading `lbl_8031E3AC` and `lbl_8027CE9C`, comparing them with `fcmpu`, and negating the first value when the compare does not satisfy `bge`. It then adds `lbl_802A7A20` and returns the result in `f1`.

Recovered C++ in `src/game/fn_80196d34.cpp` models the same operation. The negation condition is written as `!(value >= threshold)` so an unordered comparison (including a NaN input) follows the retail branch to `fneg`. The two referenced constants are identified in `config/GJXP51/symbols.txt` as 4-byte float objects; the input global is an 8-byte BSS object whose first word is loaded as a float.

The unit remains `NonMatching`; no byte match was attempted in this change. `git diff --check` passed. No full build was run.
