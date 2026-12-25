struct Vec3 {
    float x, y, z;
};

struct Mat4 {
    float m[4][4];
};

extern "C" {
extern char* _g_pMaterialManager;
extern const float lbl_8027C4F0;
extern const float lbl_8027C4F4;
extern const float lbl_8027C4F8;
extern const float lbl_8027C4FC;

void* Refresh__6CActorCFv(const void* obj);
void SetShadowLightSourcePosition__14CShadowManagerF7vector3(void* matMgr, Vec3 pos);

static inline int ReadMode(int* m) {
    int isNull = m == 0;
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void SetupPlayerShadowLightPosition__13CPlayerObjectFv(char* self) {
    int* mode = *(int**)(self + 0x144);
    Vec3 offset;
    Vec3* d = &offset;
    void* tmp = self;

    offset.x = lbl_8027C4F0;
    d->y = lbl_8027C4F4;
    d->z = lbl_8027C4F0;

    int second;
    int missing = mode == 0;
    Vec3* p = d;
    d = 0;
    // Keep the copied mode pointer for 43 through 48. The last read uses the original.
    // Reuse the temporary for the virtual table after the mode checks.
    if (ReadMode(mode) == 42 ||
        (second = 0, tmp = mode, !missing ? (second = *(int*)tmp) : 0, second == 43) ||
        ReadMode(mode) == 44 ||
        ReadMode(mode) == 45 ||
        ReadMode(mode) == 46 ||
        ReadMode(mode) == 47 ||
        ReadMode(mode) == 48 ||
        (tmp = 0, ReadMode(mode) == 49)) {
        offset.x = lbl_8027C4F0;
        p->y = lbl_8027C4F8;
        p->z = lbl_8027C4FC;

        if (*(unsigned char*)(self + 0x32) != 0) {
            typedef void (*VFn1)(void*, void*);
            tmp = *(char**)(self + 0x260);
            char* vt = (char*)tmp + 0x308;
            char* adjusted = self + *(short*)vt;
            void* sub = *(void**)(self + 0x7C);
            void* ref = (sub != 0) ? Refresh__6CActorCFv(sub) : 0;
            (*(VFn1*)(vt + 4))(adjusted, ref);
            *(unsigned char*)(self + 0x32) = 0;
        }

        const Mat4* mat = (const Mat4*)(self + 0x148);
        float x = offset.x;
        float y = p->y;
        float z = p->z;
        Vec3 world;
        Vec3* w = &world;
        world.x = mat->m[0][0] * x + mat->m[1][0] * y + mat->m[2][0] * z + mat->m[3][0];
        world.y = mat->m[0][1] * x + mat->m[1][1] * y + mat->m[2][1] * z + mat->m[3][1];
        world.z = mat->m[0][2] * x + mat->m[1][2] * y + mat->m[2][2] * z + mat->m[3][2];
        SetShadowLightSourcePosition__14CShadowManagerF7vector3(*(void**)(_g_pMaterialManager + 4), *w);
    }
}
}
