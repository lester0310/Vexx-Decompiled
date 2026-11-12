// NONMATCHING: 112/116 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ## fn_801b42ac (0x801B42AC, 29 insns / 116 bytes)

extern "C" {
extern const float lbl_80281EE0;

float x_frand__Fff(float min, float max);
float *max__H1Zf_5x_stdRCX01T1_RCX01(const float *a, const float *b);

void fn_801B42AC(void *self) {
    char *p = (char *)self;
    float *field = (float *)(p + 1556);
    float value = field[0] + x_frand__Fff(-field[1], field[1]);
    const float zero = lbl_80281EE0;

    field[2] = value;
    field[2] = *max__H1Zf_5x_stdRCX01T1_RCX01(&zero, &field[2]);
    *(float *)(p + 1568) = zero;
}
}
