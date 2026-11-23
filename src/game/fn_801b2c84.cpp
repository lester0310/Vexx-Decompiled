// Vexx (GJXP51) - Span Area 1: fn_801b2c84
// Address: 0x801B2C84 - 0x801B2CF4 (size 0x70)
// Symbol: fn_801B2C84
// MATCHING: 28/28 instructions (112/112 bytes), 0 asm instructions.
//
// Two source levers reproduce retail exactly:
//   * a single `res = true;` after the whole short-circuit chain,
//     so `li r3,0` stays in the entry block and one `li r3,1; blr`
//     tail is shared by all four true edges;
//   * the middle two checks read through a local copy `q = p`.
//     Pinning `p` to r9 and `q` to r11 makes the allocator honour
//     that copy as retail's `mr r11,r9`, and places it after the
//     `li r0,0` of check 2.  Without the pins the copy is
//     copy-propagated away (27/28); no inline asm is involved.
//
// `register ... asm("rN")` is a register pin, not emitted code;
// tools/asmcheck.py ignores it (and this file has no asm statements).

extern "C" {
int fn_801B2C84(void* self) {
    register int* p asm("r9");
    p = *(int**)((char*)self + 0x144);
    register int* q asm("r11");

    int no_p = (p == 0);
    bool res = false;
    if (({int v = 0; if (!no_p) v = *p; v;}) == 0x1F ||
        ({int v = 0; q = p; if (!no_p) v = *q; v;}) == 0x1A ||
        ({int v = 0; if (!no_p) v = *q; v;}) == 0x1B ||
        ({int v = 0; if (!no_p) v = *p; v;}) == 0x1C)
        res = true;
    return res;
}
}
