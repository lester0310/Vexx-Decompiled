struct Vec3 {
    float x, y, z;
};

struct Mat4 {
    float m[4][4];
};

extern "C" {
extern char* _g_pMaterialManager;
extern const float lbl_8027C4F0; // 0.0f
extern const float lbl_8027C4F4; // 100.0f
extern const float lbl_8027C4F8; // 20.0f
extern const float lbl_8027C4FC; // 500.0f

void* Refresh__6CActorCFv(const void* obj);
void fn_802187CC(void* matMgr, Vec3 pos);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

void fn_8018F658(char* self) {
    Vec3 offset;
    offset.x = lbl_8027C4F0;
    offset.y = lbl_8027C4F4;
    offset.z = lbl_8027C4F0;

    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    if (ReadMode(pMode, isNull) == 42 || ReadMode(pMode, isNull) == 43 ||
        ReadMode(pMode, isNull) == 44 || ReadMode(pMode, isNull) == 45 ||
        ReadMode(pMode, isNull) == 46 || ReadMode(pMode, isNull) == 47 ||
        ReadMode(pMode, isNull) == 48 || ReadMode(pMode, isNull) == 49) {
        offset.x = lbl_8027C4F0;
        offset.y = lbl_8027C4F8;
        offset.z = lbl_8027C4FC;

        if (*(unsigned char*)(self + 0x32) != 0) {
            typedef void (*VFn1)(void*, void*);
            char* vt = *(char**)(self + 0x260);
            void* sub = *(void**)(self + 0x7C);
            void* ref = (sub != 0) ? Refresh__6CActorCFv(sub) : 0;
            ((VFn1)*(void**)(vt + 0x30C))(self + *(short*)(vt + 0x308), ref);
            *(unsigned char*)(self + 0x32) = 0;
        }

        const Mat4* mat = (const Mat4*)(self + 0x148);
        Vec3 world;
        world.x = mat->m[0][0] * offset.x + mat->m[1][0] * offset.y + mat->m[2][0] * offset.z + mat->m[3][0];
        world.y = mat->m[0][1] * offset.x + mat->m[1][1] * offset.y + mat->m[2][1] * offset.z + mat->m[3][1];
        world.z = mat->m[0][2] * offset.x + mat->m[1][2] * offset.y + mat->m[2][2] * offset.z + mat->m[3][2];
        fn_802187CC(*(void**)(_g_pMaterialManager + 4), world);
    }
}
}
