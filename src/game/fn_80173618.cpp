struct Vec3 {
    float x, y, z;
};

struct HitInfo {
    char data[104];
};

extern "C" {
extern const float lbl_8027A418; // 0.0f
extern const float lbl_8027A41C; // 0.75f
extern const float lbl_8031E3C4;

void fn_8017A820(void* self, int flag);
int fn_801733D8(void* self, void* hit);
void LeftwardInWorld__6CActorCFv(Vec3* out, const void* self);
void RightwardInWorld__6CActorCFv(Vec3* out, const void* self);
int fn_80197160(void* self, Vec3 pos, const Vec3* dir, void* outHit);
void BackwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_sqrt__Ff(float x);

void fn_80173618(char* self) {
    if (*(int*)(self + 0x84C) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    int mode = fn_801733D8(self, self + 0xCB8);
    Vec3 v1;       // 8(r1)
    Vec3 v2;       // 24(r1)
    HitInfo hit1;  // 40(r1)
    HitInfo hit2;  // 144(r1)

    typedef void (*VFn)(void*, int);
    if (mode != 230) {
        int blocked = 0;
        float zero = lbl_8027A418;
        v1.x = zero;
        v1.z = zero;
        v1.y = zero;

        if (mode == 231) {
            LeftwardInWorld__6CActorCFv(&v2, self);
            v1 = v2;
        } else if (mode == 232) {
            RightwardInWorld__6CActorCFv(&v2, self);
            v1 = v2;
        }

        if (fn_80197160(self, *(const Vec3*)(self + 0x48), &v1, &hit1) != 0) {
            blocked = 1;
        }
        if (blocked == 0) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), mode);
            return;
        }
    }

    v1 = *(const Vec3*)(self + 0x48);
    v1.y += lbl_8031E3C4;
    BackwardInWorld__6CActorCFv(&v2, self);

    float targetLen = lbl_8027A41C;
    float len = x_sqrt__Ff(v2.y * v2.y + v2.x * v2.x + v2.z * v2.z);
    float zero = lbl_8027A418;
    float mult = (len > zero) ? (targetLen / len) : zero;
    v2.x *= mult;
    v2.y *= mult;
    v2.z *= mult;

    if (fn_80197160(self, v1, &v2, &hit2) == 0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
    }
}
}
