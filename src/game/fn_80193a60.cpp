// Vexx (GJXP51) - Span Area 1: fn_80193a60
// Address: 0x80193A60 - 0x80193AA4 (size 0x44)
// Symbol: fn_80193A60 (fn_80193A60)



extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void fn_80193A60(void *self) {
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
    *(unsigned int *)((char *)self + 0xAC0) = 0;
}
}
