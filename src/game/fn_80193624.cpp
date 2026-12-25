extern "C" {
extern const float lbl_8027CCA8;
extern const float lbl_8027CCAC;
extern const float lbl_8027CCB0;
extern const float lbl_8027CCB4;
// The ABI passes current in f1 and the output pointer in r3.
void FloatBlend__FffRffi(float current, float* result, int steps, float target, float fraction);

void UpdateAirControlLockout__13CPlayerObjectFf(void *self, float elapsed) {
    char *p = (char *)self;
    const float* sentinel = &lbl_8027CCA8;
    float value = *(float *)(p + 0xB00);

    // Keep the sentinel test separate for ProDG register allocation.
    do {
        if (value == *sentinel)
            return;
    } while (0);

    if (value > lbl_8027CCAC) {
        float next = value - elapsed;
        *(float *)(p + 0xB00) = next;
        if (next < lbl_8027CCAC) {
            next = lbl_8027CCAC;
            *(float *)(p + 0xB00) = next;
        }
    }

    if (*(volatile float *)(p + 0xB00) <= lbl_8027CCAC)
        FloatBlend__FffRffi(*(float *)(p + 0xAFC), (float *)(p + 0xAFC), 1, lbl_8027CCB0, lbl_8027CCB4);
}
}
