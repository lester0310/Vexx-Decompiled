// NONMATCHING: 77/83 instructions (+24 bytes)
// BLOCKER: register-matrix
// NOTES: stmw r27 vs r29, frame 64 vs 56, out[5] scheduled early

// Vexx (GJXP51) - Span Area 1: fn_80166104
// Address: 0x80166104 - 0x80166250 (size 0x14C)
// Symbol: fn_80166104 (fn_80166104)

extern "C" {
extern const float lbl_80276FC4;
extern const float lbl_80276FC8;

float* fn_0x8022DBB4(float*, const float*);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);

void fn_80166104(char* list, float* out) {
    out[0] = lbl_80276FC4;
    out[1] = lbl_80276FC4;
    out[2] = lbl_80276FC4;
    out[3] = lbl_80276FC8;
    out[4] = lbl_80276FC8;
    out[5] = lbl_80276FC8;

    char* node = *(char**)(list + 4);
    while (node != *(char**)(list + 8)) {
        char* sphere = *(char**)(node + 4);
        float radius = *(float*)(sphere + 4);

        float lo[3];
        float hi[3];
        lo[0] = *(float*)(node + 0x18) - radius;
        lo[1] = *(float*)(node + 0x1C) - radius;
        lo[2] = *(float*)(node + 0x20) - radius;
        hi[0] = *(float*)(node + 0x18) + radius;
        hi[1] = *(float*)(node + 0x1C) + radius;
        hi[2] = *(float*)(node + 0x20) + radius;

        out[0] = *fn_0x8022DBB4(&out[0], &lo[0]);
        out[1] = *fn_0x8022DBB4(&out[1], &lo[1]);
        out[2] = *fn_0x8022DBB4(&out[2], &lo[2]);
        out[3] = *max__H1Zf_5x_stdRCX01T1_RCX01(&out[3], &hi[0]);
        out[4] = *max__H1Zf_5x_stdRCX01T1_RCX01(&out[4], &hi[1]);
        out[5] = *max__H1Zf_5x_stdRCX01T1_RCX01(&out[5], &hi[2]);

        node += 0x28;
    }
}
}
