// Vexx (GJXP51) - Span Area 1: fn_80193748
// Address: 0x80193748 - 0x801937D8 (size 0x90)
// Symbol: fn_80193748 (fn_80193748)



extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CCEC;
extern const float lbl_8027CCF0;
void fn_80196F8C(void *self, int enabled, float first, float second);
void fn_800D5944(void *self);
void fn_801981A4(void *self);
void fn_80197A34(void *self);

void fn_80193748(void *self) {
    fn_80196F8C(self, 1, lbl_802A7A3C, lbl_802A7A3C);
    *(float *)((char *)self + 0xAF8) = lbl_8027CCEC;
    register void *resource asm("r4") = *(void **)((char *)self + 0xA38);
    if (resource != 0) {
        fn_800D5944(self);
        *(void **)((char *)self + 0xA3C) = *(void **)((char *)self + 0xA38);
        *(void **)((char *)self + 0xA38) = 0;
    }

    fn_801981A4(self);
    *(unsigned int *)((char *)self + 0xA40) = 0;
    *(float *)((char *)self + 0xA44) = lbl_8027CCF0;
    fn_80197A34(self);
}
}
