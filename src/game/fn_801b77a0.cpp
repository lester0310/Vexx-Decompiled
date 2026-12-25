// Vexx (GJXP51) - Span Area 1: fn_801b77a0
// Address: 0x801B77A0 - 0x801B7874 (size 0xD4)
// Symbol: EnterTauntMode__Q26Bosses15CBaseNormalYabuFv (EnterTauntMode__Q26Bosses15CBaseNormalYabuFv)

extern "C" {
extern const float lbl_80282380;
extern const float lbl_80282384;

float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void* Player__6CLevelCFi(void* level, int index);
void fn_801D3518(void* behavior, void* player);
}

extern "C" void EnterTauntMode__Q26Bosses15CBaseNormalYabuFv(char* self) {
    float* p = (float*)(self + 0x2F0);
    float v = p[0];
    if (v > lbl_80282380 && p[1] > lbl_80282380) {
        float hi = p[1];
        v += x_frand__Fff(-hi, hi);
        float lim = lbl_80282384;
        v = max__H1Zf_5x_stdRCX01T1_RCX01(v, lim);
    }

    float r = v;
    float lim2 = lbl_80282380;
    *(float*)(self + 0x514) = max__H1Zf_5x_stdRCX01T1_RCX01(r, lim2);
    *(int*)(self + 0x518) = 0;

    void* level = *(void**)(self + 0x58);
    fn_801D3518(self + 0x558, Player__6CLevelCFi(level, 0));
}
