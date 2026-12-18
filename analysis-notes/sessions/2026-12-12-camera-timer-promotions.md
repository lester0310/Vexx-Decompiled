# Camera and timer promotions, 2026-12-12

Both units passed the stock ProDG relocation check, asmcheck and the linked retail DOL SHA-1 check.

- `fn_8015EFA4` (0a9c04f, 70/70). Use the game pointer directly at offset 0x160. Take a pointer to the position after WorldDirection and use it for Y, Z and SetPosition. For the color, write signed bytes in alpha, red, green, blue order. Address red through the frame and the rest through the color pointer. This produces retail's alpha, red, blue, green store order.
- `fn_80193624` (7e57c67, 36/36). Load through the initialized self pointer. Passing the current float first in the local helper declaration leaves the pointer in r3, steps in r4 and the three floats in f1–f3. This preserves the self copy in r10. Take the sentinel address before loading the timer and enclose just the equality check in a single-pass loop to get f13 for the timer and f12 for the clamp.
