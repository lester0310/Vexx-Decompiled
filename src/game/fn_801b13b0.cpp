struct Timer16 {
    float base;
    float jitter;
    float duration;
    float elapsed;
};

extern "C" {
extern const float lbl_802819CC; // 0.0f
extern const float lbl_802819D0; // 2.0944f
extern const float lbl_802819D4; // 4.18879f

float x_frand__Fff(float lo, float hi);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float* a, const float* b);
float fn_801D3288(void* sub);
void fn_801B18CC(void* self);
void fn_801CE574(void* self, void* arg1, int arg2, void* arg3);

static inline void ResetTimer(Timer16* t) {
    float j = t->jitter;
    float delta = x_frand__Fff(-j, j);
    t->duration = t->base + delta;
    float zero = lbl_802819CC;
    const float* m = max__H1Zf_5x_stdRCX01T1_RCX01(&t->duration, &zero);
    t->elapsed = zero;
    t->duration = *m;
}

static inline int AngleInRange(char* self, float zero) {
    char* sub = self + 0x5E4;
    float ang = *(float*)(sub + 0x0C);
    if (ang < zero)
        ang = fn_801D3288(sub);
    int ok = 0;
    if (ang > lbl_802819D0 && ang < lbl_802819D4)
        ok = 1;
    return ok;
}

void fn_801B13B0(char* self, void* arg1, int arg2, void* arg3) {
    volatile char pad[4];

    ResetTimer((Timer16*)(self + 0x614));

    int* mode = *(int**)(self + 0x144);
    int isNull = (mode == 0);
    int curState = 0;
    if (!isNull)
        curState = *mode;

    if (curState == 8) {
        if (AngleInRange(self, lbl_802819CC) != 0) {
            typedef void (*VFnI)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((VFnI)*(void**)(vt + 0x6CC))(self + *(short*)(vt + 0x6C8), *(int*)(self + 0x5D4));
        }
    } else {
        typedef int (*VFnCheck)(void*, int);
        char* vt = *(char**)(self + 0x260);
        int stArg = 0;
        if (!isNull)
            stArg = *mode;
        if (((VFnCheck)*(void**)(vt + 0x6B4))(self + *(short*)(vt + 0x6B0), stArg) == 0 && arg2 != 8) {
            if (AngleInRange(self, lbl_802819CC) != 0) {
                if (*(int*)(self + 0x628) != 0) {
                    if (curState == 22)
                        ResetTimer((Timer16*)(self + 0x604));
                    typedef int (*VFn0)(void*);
                    char* vt2 = *(char**)(self + 0x260);
                    if (((VFn0)*(void**)(vt2 + 0x6DC))(self + *(short*)(vt2 + 0x6D8)) == 0) {
                        *(float*)(self + 0x450) = *(float*)(self + 0x5C8);
                        *(int*)(self + 0x630) = 1;
                        char* m = *(char**)(self + 0x144);
                        bool hasM = (m != 0);
                        if (hasM)
                            *(int*)(m + 0x24) = 0;
                        typedef void (*VFnState)(void*, int);
                        char* vt3 = *(char**)(self + 0x260);
                        ((VFnState)*(void**)(vt3 + 0x264))(self + *(short*)(vt3 + 0x260), 19);
                    }
                } else {
                    char* m = *(char**)(self + 0x144);
                    bool hasM = (m != 0);
                    if (hasM)
                        *(int*)(m + 0x24) = 0;
                    typedef void (*VFnState)(void*, int);
                    char* vt3 = *(char**)(self + 0x260);
                    ((VFnState)*(void**)(vt3 + 0x264))(self + *(short*)(vt3 + 0x260), 8);
                }
            } else {
                fn_801B18CC(self);
            }
        }
    }

    fn_801CE574(self, arg1, arg2, arg3);
}
}
