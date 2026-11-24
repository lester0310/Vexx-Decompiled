extern "C" {
extern const float lbl_8028256C;

void Update__Q26Bosses15CBaseNormalYabuFf(char* self, float dt);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void fn_801B7E9C(char* self, float dt) {
    volatile char pad[8];
    Update__Q26Bosses15CBaseNormalYabuFf(self, dt);

    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);

    if (ReadMode(pMode, isNull) != 23 && ReadMode(pMode, isNull) != 13)
        return;

    if (*(int*)(self + 0x64C) == 0)
        return;

    char* timer = self + 0x650;
    float elapsed = *(float*)(timer + 12) + dt;
    *(float*)(timer + 12) = elapsed;

    int expired = (elapsed > *(float*)(timer + 8));
    if (expired) {
        int m = 0;
        if (pMode != 0)
            m = *pMode;
        if (m == 23) {
            float jitter = *(float*)(timer + 4);
            float randVal = x_frand__Fff(-jitter, jitter);
            float dur = *(float*)(self + 0x650) + randVal;
            *(float*)(timer + 8) = dur;

            float zero = lbl_8028256C;
            float tmp = zero;
            const float& mval = max__H1Zf_5x_stdRCX01T1_RCX01(*(float*)(timer + 8), tmp);
            *(float*)(timer + 12) = zero;
            *(int*)(self + 0x644) = 1;
            *(float*)(timer + 8) = mval;

            typedef void (*VFn)(void*, int);
            char* vtbl = *(char**)(self + 0x260);
            short offset = *(short*)(vtbl + 0x260);
            VFn fn = *(VFn*)(vtbl + 0x264);
            fn(self + offset, 28);
        }
    }
}
}
