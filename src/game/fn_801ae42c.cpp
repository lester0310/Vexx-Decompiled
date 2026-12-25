// MATCHING: 61/61 instructions (244/244 bytes).
// Store source order 2, 1, 0 preserves retail scheduling.
struct Vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8028133C; // 0.0f
extern const float lbl_80281340; // 0.01f

float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void ResetTargets__10CGeneralAiFv(void*);

void EnterRecoverMode__Q26Bosses6CMummyFv(char* self) {
    float zero = lbl_8028133C;
    float* p490 = (float*)(self + 0x490);
    float* p = (float*)(self + 0x2E8);
    p490[2] = zero;
    p490[1] = zero;
    p490[0] = zero;

    float v = p[0];
    if (v > zero && p[1] > zero) {
        float hi = p[1];
        v += x_frand__Fff(-hi, hi);
        float lim = lbl_80281340;
        v = max__H1Zf_5x_stdRCX01T1_RCX01(v, lim);
    }

    float r = v;
    float lim2 = lbl_8028133C;
    float maxv = max__H1Zf_5x_stdRCX01T1_RCX01(r, lim2);
    *(int*)(self + 0x518) = 0;
    *(float*)(self + 0x514) = maxv;

    ResetTargets__10CGeneralAiFv(self);

    char* other = *(char**)(self + 0x144);
    bool flag = other != 0;
    if (flag)
        *(int*)(other + 0x24) = 1;
}
}
