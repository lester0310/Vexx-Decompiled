// Vexx (GJXP51) - Span Area 1: fn_801b6234
// Address: 0x801B6234 - 0x801B630C (size 0xD8)
// Symbol: EnterPatrolMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv (EnterPatrolMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv)

extern "C" {
extern const float lbl_802820F0;
extern const float lbl_802820F4;

float x_frand__Fff(float, float);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void ResetTargets__10CGeneralAiFv(void*);

void EnterPatrolMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv(char* self) {
    float v = *(float*)(self + 0x300);
    float* p = (float*)(self + 0x300);
    if (v > lbl_802820F0 && p[1] > lbl_802820F0) {
        float hi = p[1];
        v += x_frand__Fff(-hi, hi);
        float lim = lbl_802820F4;
        v = max__H1Zf_5x_stdRCX01T1_RCX01(v, lim);
    }
    *(float*)(self + 0x51c) = v;

    ResetTargets__10CGeneralAiFv(self);

    char* obj = *(char**)(self + 0x260);
    short adj = *(short*)(obj + 0x498);
    void (*fn)(void*, int) = *(void (**)(void*, int))(obj + 0x49c);
    fn(self + adj, 0);

    char* other = *(char**)(self + 0x144);
    bool flag = other != 0;
    if (flag)
        *(int*)(other + 0x24) = 1;
}
}
