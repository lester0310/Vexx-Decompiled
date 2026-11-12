// Vexx (GJXP51) - Span Area 1: fn_801bcea8
// Address: 0x801BCEA8 - 0x801BCF54 (size 0xAC)
// Symbol: fn_801BCEA8 (fn_801BCEA8)

extern "C" {
extern const float lbl_80282D14;
extern const float lbl_80282D18;

float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

void fn_801BCEA8(char* self) {
    float v = *(float*)(self + 0x300);
    float* p = (float*)(self + 0x300);
    if (v > lbl_80282D14 && p[1] > lbl_80282D14) {
        float hi = p[1];
        v += x_frand__Fff(-hi, hi);
        float lim = lbl_80282D18;
        v = max__H1Zf_5x_stdRCX01T1_RCX01(v, lim);
    }
    *(float*)(self + 0x51c) = v;

    char* obj = *(char**)(self + 0x260);
    short adj = *(short*)(obj + 0x260);
    void (*fn)(void*, int) = *(void (**)(void*, int))(obj + 0x264);
    fn(self + adj, 2);
}
}
