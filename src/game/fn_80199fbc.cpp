// NONMATCHING: 136/140 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: Units: fn_80199fbc, fn_801a4058, fn_801a49bc, fn_801a4a48, fn_801a64a4, fn_801a6530.

extern "C" {
extern const float lbl_8027D2C4;
extern const float lbl_8027D2C8;
extern const float lbl_8027D2CC;
extern const float lbl_8027D2D0;
extern const float lbl_8027D2D4;
extern const float lbl_8027D2D8;
extern const float lbl_8027D2DC;
extern const float lbl_8027D2E0;
extern const float lbl_8027D2E4;

void fn_80199FBC(void* obj) {
    float h = lbl_8027D2CC;
    float i = lbl_8027D2D8;

    float* p = (float*)obj;

    float a = lbl_8027D2C4;
    float b = lbl_8027D2C8;
    float c = lbl_8027D2D0;
    float d = lbl_8027D2D4;
    float e = lbl_8027D2DC;
    float f = lbl_8027D2E0;
    float g = lbl_8027D2E4;

    p[0] = a;
    p[1] = b;
    p[3] = h;
    p[4] = c;
    p[5] = d;
    p[7] = i;
    p[8] = e;
    p[9] = f;
    p[10] = g;
    p[2] = h;
    p[6] = i;
}
}
