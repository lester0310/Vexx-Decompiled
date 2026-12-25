struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A4E8;
int SurfaceIsWall__13CPlayerObjectCF7vector3(void* self, const Vec3* pos);

static inline bool HasPtr(const void* p) {
    return p != 0;
}

void HandleKnockedBackSphereCollision__13CPlayerObjectFR6CActorR10CCollisionR18CCollisionResponse(char* self, void* unused, const char* arg2) {
    (void)unused;
    Vec3 pos = *(const Vec3*)(arg2 + 0x24);
    int canTransition = 0;
    int c = SurfaceIsWall__13CPlayerObjectCF7vector3(self, &pos);
    int* m2 = (int*)c;
    if (c == 0) {
        int* m = *(int**)(self + 0x144);
        int isNull = (m == 0);
        int v1 = 0;
        m2 = m;
        if (!isNull)
            v1 = *m2;
        if (v1 != 103) {
            int v2 = 0;
            if (!isNull)
                v2 = *m2;
            if (v2 != 100) {
                int v3 = 0;
                m2 = (int*)v3;
                if (!isNull)
                    v3 = *m;
                m2 = (int*)v1;
                if (v3 != 101) {
                    canTransition = 1;
                }
            }
        }
    }

    if (canTransition != 0) {
        float* p512 = *(float**)(self + 0x200);
        int dead = (p512 == 0 || p512[1] <= lbl_8027A4E8);
        typedef void (*VFn)(void*, int);
        if (dead != 0) {
            char* mode = *(char**)(self + 0x144);
            if (HasPtr(mode)) {
                *(int*)(mode + 0x24) = 0;
            }
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 190);
            char* mode2 = *(char**)(self + 0x144);
            if (HasPtr(mode2)) {
                *(int*)(mode2 + 0x24) = 1;
            }
        } else {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 103);
        }
    }
}
}
