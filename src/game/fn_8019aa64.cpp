struct Vec3 {
    float x, y, z;
};

extern "C" {
extern int lbl_8031E74C;
extern float lbl_8031E748;
extern const float lbl_8027D4F8; // 0.5f
extern const float lbl_8027D4FC; // 0.0f
extern float lbl_8027D500[1]; // 1e-25f
extern const float lbl_8027D504; // 0.95f

void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void Update__Q28MiniGame17CJinxedMiniGameAIFf(void* self, float dt);
char* __rf__17safe_ptrCFv(void* sp);
void fn_801936B4(void* actor, int arg);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int flag);
float x_1oversqrt__Ff(float x);

static inline const Vec3* GetTargetPos(char* self) {
    char* sp = self + 0x2A4;
    int valid = (*(int*)(sp + 8) != 0) ? 1 : 0;
    if (valid != 0)
        return (const Vec3*)(__rf__17safe_ptrCFv(sp) + 0x48);
    return (const Vec3*)(self + 0x294);
}

void fn_8019AA64(char* self, float dt) {
    SetPosition__6CActorFRC7vector3(self, (const Vec3*)(*(char**)(self + 0x268) + 0x48));
    Update__Q28MiniGame17CJinxedMiniGameAIFf(self, dt);

    char* owner = *(char**)(self + 0x268);
    const Vec3* tp = GetTargetPos(self);

    if (lbl_8031E74C == 0) {
        lbl_8031E748 = lbl_8027D4F8 * lbl_8027D4F8;
        lbl_8031E74C = 1;
    }

    char* curOwner = *(char**)(self + 0x268);
    float dz = *(float*)(curOwner + 0x50) - tp->z;
    float dx = *(float*)(curOwner + 0x48) - tp->x;
    float d2 = dx * dx + dz * dz;

    float timeout = *(float*)(self + 0x2E8);
    if ((timeout >= lbl_8027D4FC && (*(float*)(self + 0x2EC) += dt) > timeout) ||
        d2 < lbl_8031E748) {
        fn_801936B4(owner, 0);
        AddPublicSetting__6CActorFQ26CActor17PublicSettingType(owner, 0x00040000);
        typedef void (*VFn0)(void*);
        char* vt = *(char**)(self + 0x260);
        ((VFn0)*(void**)(vt + 0x1BC))(self + *(short*)(vt + 0x1B8));
        return;
    }

    const Vec3* tp2 = GetTargetPos(self);
    char* owner2 = *(char**)(self + 0x268);
    Vec3* dir = (Vec3*)(self + 0x288);
    float zero = lbl_8027D4FC;
    float dx2 = tp2->x - *(float*)(owner2 + 0x48);
    float dz2 = tp2->z - *(float*)(owner2 + 0x50);
    *(float*)dir = dx2;
    dir->y = zero;
    dir->z = dz2;
    float sq = dir->x * dir->x + zero + dir->z * dir->z;
    bool ok = (sq >= lbl_8027D500[0]);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        dir->x *= inv;
        dir->y *= inv;
        dir->z *= inv;
    }

    *(float*)(self + 0x2A0) = lbl_8027D504;
}
}
