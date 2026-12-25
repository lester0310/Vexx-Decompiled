namespace x_std { template <class T> const T& max(const T& a, const T& b); }

struct VEntry { short delta; short pad; void* fn; };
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
float ComputeAngleBetween__13CAngleBetweenCFv(void* sub);
void DoBellyBounce__Q26Bosses5CSumoFv(void* self);
void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(void* self, void* arg1, int arg2, void* arg3);

static inline void ResetTimer(Timer16* t, float& tmp) {
    float j = t->jitter;
    float delta = x_frand__Fff(-j, j);
    t->duration = t->base + delta;
    const float* pk = &lbl_802819CC;
    float zero = *pk;
    tmp = zero;
    t->duration = x_std::max(t->duration, tmp);
    t->elapsed = zero;
}

static inline int AngleInRange(char* self, float zero) {
    char* sub = self + 0x5E4;
    float ang = *(float*)(sub + 0x0C);
    if (ang < zero)
        ang = ComputeAngleBetween__13CAngleBetweenCFv(sub);
    int ok = 0;
    if (ang > lbl_802819D0 && ang < lbl_802819D4)
        ok = 1;
    return ok;
}

void HandleAttackFromPlayer__Q26Bosses5CSumoFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(char* self, void* arg1, int arg2, void* arg3) {
    struct {
        float t0;
        float t1;
        float pad;
    } loc;

    Timer16* t0 = (Timer16*)(self + 0x614);
    float j0 = t0->jitter;
    float d0 = x_frand__Fff(-j0, j0);
    const float* pk = &lbl_802819CC;
    t0->duration = t0->base + d0;
    float zero = *pk;
    loc.t0 = zero;
    t0->duration = x_std::max(t0->duration, loc.t0);
    t0->elapsed = zero;

    int* mode = *(int**)(self + 0x144);
    int isNull = (mode == 0);
    int curState = 0;
    if (!isNull)
        curState = *mode;

    if (curState == 8) {
        if (AngleInRange(self, zero) != 0) {
            typedef int (*VFnI)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((VFnI)*(void**)(vt + 0x6CC))(self + *(short*)(vt + 0x6C8), *(int*)(self + 0x5D4));
        }
    } else {
        typedef int (*VFnCheck)(void*, int);
        VEntry* e = (VEntry*)(*(char**)(self + 0x260) + 0x6B0);
        void* obj = self + e->delta;
        int stArg = 0;
        if (!isNull)
            stArg = *mode;
        if (((VFnCheck)e->fn)(obj, stArg) == 0 && arg2 != 8) {
            if (AngleInRange(self, zero) != 0) {
                if (*(int*)(self + 0x628) != 0) {
                    if (curState == 22)
                        ResetTimer((Timer16*)(self + 0x604), loc.t1);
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
                DoBellyBounce__Q26Bosses5CSumoFv(self);
            }
        }
    }

    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, arg1, arg2, arg3);
}
}
