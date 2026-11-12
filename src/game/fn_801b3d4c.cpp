// NONMATCHING: 132/136 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_801b3d4c | FAIL size 132/136 bytes (33/34 insns) | class 4 / 3 — `f13` vs callee-saved `f31`, frame 32 vs 4

extern "C" {
extern float lbl_80281EC4;
extern float lbl_80281EC8;
void fn_800C2D8C(void*, int);
float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

void fn_801B3D4C(char* self) {
    float* p = (float*)(self + 0x5F4);
    fn_800C2D8C(self, 1);
    *(float*)(self + 0x388) = lbl_80281EC4;

    float f = p[1];
    float r = x_frand__Fff(-f, f);
    p[2] = p[0] + r;
    float c = lbl_80281EC8;
    p[2] = max__H1Zf_5x_stdRCX01T1_RCX01(p[2], c);
    p[3] = c;
}
}
