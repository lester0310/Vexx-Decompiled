// Vexx (GJXP51) - Span Area 1: fn_80193624
// Address: 0x80193624 - 0x801936B4 (size 0x90)
// Symbol: fn_80193624 (fn_80193624)



extern "C" {
extern const float lbl_8027CCA8;
extern const float lbl_8027CCAC;
extern const float lbl_8027CCB0;
extern const float lbl_8027CCB4;
void fn_80117414(float *result, int steps, float current, float target,
                 float fraction);

void fn_80193624(void *self, float elapsed) {
    float *timer = (float *)((char *)self + 0xB00);
    float value = *timer;

    if (value == lbl_8027CCA8)
        return;

    if (!(value <= lbl_8027CCAC)) {
        value -= elapsed;
        *timer = value;
        if (!(value >= lbl_8027CCAC)) {
            value = lbl_8027CCAC;
            *timer = value;
        }
    }

    if (*timer > lbl_8027CCAC) {
        float *blend = (float *)((char *)self + 0xAFC);
        fn_80117414(blend, 1, *blend, lbl_8027CCB0, lbl_8027CCB4);
    }
}
}
