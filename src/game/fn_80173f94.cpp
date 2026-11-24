struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8031E3C4;
extern const float lbl_8027A440; // 1.5f
extern const float lbl_8027A444; // 0.0f

void BackwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_sqrt__Ff(float x);
int fn_80197160(void* self, Vec3 pos, const Vec3* dir, void* outHit);
int fn_801733D8(void* self, void* hit);

static inline int GetMode(const char* self) {
    const int* pMode = *(const int* const*)(self + 0x144);
    return pMode ? *pMode : 0;
}

void fn_80173F94(char* self) {
    Vec3 pos = *(const Vec3*)(self + 0x48);
    Vec3 back;
    volatile char pad[4];
    pos.y += lbl_8031E3C4;

    BackwardInWorld__6CActorCFv(&back, self);
    float targetLen = lbl_8027A440;
    float len = x_sqrt__Ff(back.y * back.y + back.x * back.x + back.z * back.z);
    float zero = lbl_8027A444;
    float mult = (len > zero) ? (targetLen / len) : zero;
    back.x *= mult;
    back.y *= mult;
    back.z *= mult;

    typedef void (*VFn)(void*, int);
    void* hit = self + 0xCB8;
    if (fn_80197160(self, pos, &back, hit) == 0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        return;
    }

    switch (fn_801733D8(self, hit)) {
    case 230: {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 230);
        break;
    }
    case 231:
        if (GetMode(self) != 233) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 231);
        }
        break;
    case 232:
        if (GetMode(self) != 234) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 232);
        }
        break;
    default: {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 230);
        break;
    }
    }
}
}
