// Vexx (GJXP51) - Span Area 1: fn_801937d8
// Address: 0x801937D8 - 0x8019381C (size 0x44)
// Symbol: fn_801937D8 (fn_801937D8)



extern "C" {
extern const float lbl_802A7A3C;
void fn_80196F8C(void *self, int enabled, float first, float second);

void fn_801937D8(void *self) {
    float value = lbl_802A7A3C;
    fn_80196F8C(self, 0, value, value);
    *(unsigned int *)((char *)self + 0xF54) = 1;
}
}
