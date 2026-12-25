struct Vec3 {
    float x, y, z;
};

struct Timer {
    float base;
    float jitter;
    float duration;
    float elapsed;
};

extern "C" {
extern const float lbl_80282A00; // 2.5f
extern float lbl_80282A04;       // 0.0f
extern const float lbl_80282A08; // -1.0f
extern const float lbl_80282A0C; // 3.5f
extern const float lbl_80282A10; // 10.0f
extern const float lbl_80282A14; // 1e-25f

float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void* Player__6CLevelCFi(void* level, int index);
void fn_801D3518(void* sub, void* player);
float x_1oversqrt__Ff(float x);
int CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(void* self, const Vec3* dir, float a, float b, float c, float d);
int AttemptAttack__Q26Bosses12CMonsterYabuFv(void* self);
void FlankTarget__9CCreatureFv(void* self);

void AdvanceFlankMode__Q26Bosses12CMonsterYabuFf(char* self, float dt) {
    Vec3 dir;
    float t = *(float*)(self + 0x698) + dt;
    *(float*)(self + 0x698) = t;

    typedef void (*VFn)(void*, int);
    if (t > lbl_80282A00) {
        Timer* timer = (Timer*)(self + 0x640);
        char* sub = self + 0x53C;
        float r = x_frand__Fff(-timer->jitter, timer->jitter);
        timer->duration = timer->base + r;

        float zero = *(volatile float*)&lbl_80282A04;
        struct { float tmp, pad[2]; } local;
        local.tmp = zero;
        float m = max__H1Zf_5x_stdRCX01T1_RCX01(timer->duration, local.tmp);
        timer->elapsed = zero;
        timer->duration = m;

        *(int*)(self + 0x694) = -1;
        *(float*)(self + 0x698) = lbl_80282A08;
        fn_801D3518(sub, Player__6CLevelCFi(*(void**)(self + 0x58), 0));

        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 4);
    } else {
        const float* pZero = &lbl_80282A04;
        const float* pa = &lbl_80282A0C;
        const float* pc = &lbl_80282A10;
        Vec3* d = &dir;
        const float* epsilon = &lbl_80282A14;
        dir = *(const Vec3*)(self + 0x48);
        const Vec3* ref = (const Vec3*)(self + 0xC4);
        dir.x -= ref->x;
        float dy = d->y - ref->y;
        float dz = d->z - ref->z;
        d->y = dy;
        d->z = dz;

        float sq = dir.x * dir.x + d->y * d->y + d->z * d->z;
        bool ok = (sq >= *epsilon);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            dir.x *= inv;
            float y = d->y * inv;
            float z = d->z * inv;
            d->y = y;
            d->z = z;
        }

        if (CliffCheckSphereCast__9CCreatureCFRC7vector3ffff(self, &dir, *pa, *pZero, *pc, *pZero) == 0) {
            if (AttemptAttack__Q26Bosses12CMonsterYabuFv(self) == 0) {
                FlankTarget__9CCreatureFv(self);
            }
        } else {
            *(float*)(self + 0x698) = lbl_80282A08;
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 34);
        }
    }
}
}
