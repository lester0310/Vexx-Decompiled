// NONMATCHING: 140/144 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: `fn_80193624` | 36 | 140/144 bytes: target has one extra `mr r10,r3` (self kept in volatile reg) and a differe

extern "C" {
extern const float lbl_8027CCA8;
extern const float lbl_8027CCAC;
extern const float lbl_8027CCB0;
extern const float lbl_8027CCB4;
void fn_80117414(float *result, int steps, float current, float target,
                 float fraction);

void fn_80193624(void *self, float elapsed) {
    char *p = (char *)self;
    float value = *(float *)(p + 0xB00);

    if (value == lbl_8027CCA8)
        return;

    if (value > lbl_8027CCAC) {
        value -= elapsed;
        *(float *)(p + 0xB00) = value;
        if (value < lbl_8027CCAC) {
            value = lbl_8027CCAC;
            *(float *)(p + 0xB00) = value;
        }
    }

    if (*(volatile float *)(p + 0xB00) <= lbl_8027CCAC)
        fn_80117414((float *)(p + 0xAFC), 1, *(float *)(p + 0xAFC),
                    lbl_8027CCB0, lbl_8027CCB4);
}
}
