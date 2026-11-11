// Vexx (GJXP51) - Span Area 1: fn_80163ed4
// Address: 0x80163ED4 - 0x80163EFC (size 0x28)
// Symbol: fn_80163ED4 (fn_80163ED4)



extern "C" {
extern unsigned int lbl_8031D0C0;

void fn_80163ED4(int enabled, int value) {
    if (value != 0xFFFF || enabled == 0)
        return;

    lbl_8031D0C0 = 0;
}
}
