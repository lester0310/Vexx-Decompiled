namespace Bosses {
    struct CBaseNormalYabu {
        void Update(float dt);
    };
}

extern "C" {
extern float lbl_8028256C;

float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void Update__Q26Bosses12CNormalYabu1Ff(char* self, float dt) {
    struct {
        float tmp;
        float pad[2];
    } loc;

    ((Bosses::CBaseNormalYabu*)self)->Update(dt);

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
        int* pMode2 = *(int**)(self + 0x144);
        int m = pMode2 ? *pMode2 : 0;
        if (m == 23) {
            float jitter = *(float*)(timer + 4);
            float randVal = x_frand__Fff(-jitter, jitter);
            float dur = *(float*)(self + 0x650) + randVal;
            *(float*)(timer + 8) = dur;

            float zero = lbl_8028256C;
            loc.tmp = zero;
            float mval = max__H1Zf_5x_stdRCX01T1_RCX01(*(float*)(timer + 8), loc.tmp);
            *(float*)(timer + 12) = zero;
            *(float*)(timer + 8) = mval;
            *(int*)(self + 0x644) = 1;

            typedef void (*VFn)(void*, int);
            char* vtbl = *(char**)(self + 0x260);
            ((VFn)*(void**)(vtbl + 0x264))(self + *(short*)(vtbl + 0x260), 28);
        }
    }
}
}