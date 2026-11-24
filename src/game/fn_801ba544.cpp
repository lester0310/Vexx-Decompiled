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
int fn_801CD650(void* self, const Vec3* dir, float a, float b, float c, float d);
int fn_801B9E0C(void* self);
void fn_801C43E4(void* self);

void fn_801BA544(char* self, float dt) {
    float t = *(float*)(self + 0x698) + dt;
    *(float*)(self + 0x698) = t;

    typedef void (*VFn)(void*, int);
    if (t > lbl_80282A00) {
        Timer* timer = (Timer*)(self + 0x640);
        char* sub = self + 0x53C;
        float r = x_frand__Fff(-timer->jitter, timer->jitter);
        timer->duration = timer->base + r;

        float zero = lbl_80282A04;
        float tmp = zero;
        float m = max__H1Zf_5x_stdRCX01T1_RCX01(timer->duration, tmp);
        timer->elapsed = zero;
        timer->duration = m;

        *(int*)(self + 0x694) = -1;
        *(float*)(self + 0x698) = lbl_80282A08;
        fn_801D3518(sub, Player__6CLevelCFi(*(void**)(self + 0x58), 0));

        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 4);
    } else {
        Vec3 dir = *(const Vec3*)(self + 0x48);
        const Vec3* ref = (const Vec3*)(self + 0xC4);
        dir.x -= ref->x;
        dir.y -= ref->y;
        dir.z -= ref->z;

        float sq = dir.y * dir.y + dir.x * dir.x + dir.z * dir.z;
        bool ok = (sq >= lbl_80282A14);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            dir.x *= inv;
            dir.y *= inv;
            dir.z *= inv;
        }

        float z = lbl_80282A04;
        if (fn_801CD650(self, &dir, lbl_80282A0C, z, lbl_80282A10, z) != 0) {
            *(float*)(self + 0x698) = lbl_80282A08;
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 34);
        } else if (fn_801B9E0C(self) == 0) {
            fn_801C43E4(self);
        }
    }
}
}
