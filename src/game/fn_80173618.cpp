struct Vec3 {
    float x, y, z;
};

struct HitInfo {
    char data[104];
};

extern "C" {
extern const float lbl_8027A418;
extern const float lbl_8027A41C;
extern const float lbl_8031E3C4;

void Fall__13CPlayerObjectFi(void* self, int flag);
int fn_801733D8(void* self, void* hit);
void LeftwardInWorld__6CActorCFv(Vec3* out, const void* self);
void RightwardInWorld__6CActorCFv(Vec3* out, const void* self);
int fn_80197160(void* self, const Vec3* pos, const Vec3* dir, void* outHit);
void BackwardInWorld__6CActorCFv(Vec3* out, const void* self);
float x_sqrt__Ff(float x);

void WallSneakIdleAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    int mode = fn_801733D8(self, self + 0xCB8);
    Vec3 storage;
    Vec3* p = &storage;
    Vec3 v2;


    typedef void (*VFn)(void*, int);
    if (mode != 230) {
        HitInfo hit1;
        int blocked = 0;
        float zero = lbl_8027A418;
        p->x = zero;
        p->y = zero;
        p->z = zero;

        switch (mode) {
        case 231:
            LeftwardInWorld__6CActorCFv(&v2, self);
            *p = v2;
            break;
        case 232:
            RightwardInWorld__6CActorCFv(&v2, self);
            *p = v2;
        }

        v2 = *(const Vec3*)(self + 0x48);
        if (fn_80197160(self, &v2, &storage, &hit1) != 0) {
            blocked = 1;
        }
        if (blocked == 0) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), mode);
            return;
        }
    }

    storage = *(const Vec3*)(self + 0x48);
    storage.y += lbl_8031E3C4;
    BackwardInWorld__6CActorCFv(&v2, self);

    float targetLen = lbl_8027A41C;
    float len = x_sqrt__Ff(v2.x * v2.x + v2.y * v2.y + v2.z * v2.z);
    float zero = lbl_8027A418;
    if (len > zero) {
        len = targetLen / len;
    } else {
        len = zero;
    }
    v2.x *= len;
    v2.y *= len;
    v2.z *= len;

    // The position copy reuses the first hit record's stack slot.
    struct Position {
        Vec3 value;
        char pad[92];
    } buffer;
    buffer.value = storage;
    HitInfo hit2;
    if (fn_80197160(self, &buffer.value, &v2, &hit2) == 0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
    }
}
}
