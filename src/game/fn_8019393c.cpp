// Vexx (GJXP51) - Span Area 1: fn_8019393c
// Address: 0x8019393C - 0x801939A0 (size 0x64)
// Symbol: fn_8019393C (fn_8019393C)

extern "C" {
extern const float lbl_802A7A3C;

void fn_80196F8C(void *self, int enabled, float first, float second);
void fn_8016A638(void *self);
void fn_8016A2E8(void *self, int enabled, const void *vector);

void fn_8019393C(void *self) {
    float value = lbl_802A7A3C;

    fn_80196F8C(self, 1, value, value);
    *(unsigned int *)((char *)self + 0xF54) = 0;
    fn_8016A638(self);
    *(unsigned int *)((char *)self + 0xA48) = 1;
    fn_8016A2E8(self, 1, (char *)self + 0x940);
}
}
