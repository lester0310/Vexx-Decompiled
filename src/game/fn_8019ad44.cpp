struct Vec3 {
    float x, y, z;
};

struct Item {
    char data[16];
    Item(int a, float f);
};
struct VecItem {
    void push_back(const Item& it);
};
#define fn_802524CC _ZN4ItemC1Eif
#define fn_802524F0 _ZN7VecItem9push_backERC4Item
extern "C" {
void fn_802524CC(Item* self, int a, float f);
void fn_802524F0(VecItem* self, const Item* it);
}
inline Item::Item(int a, float f) { fn_802524CC(this, a, f); }
inline void VecItem::push_back(const Item& it) { fn_802524F0(this, &it); }


extern "C" {
extern int lbl_8031E754;
extern float lbl_8031E750;
extern const float lbl_8027D514; // 0.5f
extern const float lbl_8027D518; // 0.25f
extern const float lbl_8027D51C; // 0.0f
extern const float lbl_8027D520; // 0.1f
extern const float lbl_8027D524; // 0.2f
extern const float lbl_8027D528; // 1e-25f
extern const float lbl_8027D52C; // 0.95f

void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void fn_8019A564(void* self, float dt);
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

void fn_8019AD44(char* self, float dt) {
    volatile char pad[20];

    SetPosition__6CActorFRC7vector3(self, (const Vec3*)(*(char**)(self + 0x268) + 0x48));
    fn_8019A564(self, dt);

    char* owner = *(char**)(self + 0x268);
    const Vec3* tp = GetTargetPos(self);

    if (lbl_8031E754 == 0) {
        lbl_8031E754 = 1;
        lbl_8031E750 = lbl_8027D514 * lbl_8027D514;
    }

    char* curOwner = *(char**)(self + 0x268);
    float dz = *(float*)(curOwner + 0x50) - tp->z;
    float dx = *(float*)(curOwner + 0x48) - tp->x;
    float d2 = dx * dx + dz * dz;

    float t0 = *(float*)(self + 0x2E8);
    if (t0 > lbl_8027D518) {
        float diff = *(float*)(self + 0x2EC) - d2;
        if (diff < lbl_8027D51C)
            diff = -diff;
        if (diff < lbl_8027D520) {
            ((VecItem*)(self + 0x2B0))->push_back(Item(0, lbl_8027D524));
        }
        *(float*)(self + 0x2E8) = lbl_8027D51C;
        *(float*)(self + 0x2EC) = d2;
    } else {
        *(float*)(self + 0x2E8) = t0 + dt;
    }

    if (d2 < lbl_8031E750) {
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
    float zero = lbl_8027D51C;
    dir->x = tp2->x - *(float*)(owner2 + 0x48);
    float dz2 = tp2->z - *(float*)(owner2 + 0x50);
    dir->y = zero;
    dir->z = dz2;

    float sq = dir->x * dir->x + zero + dz2 * dz2;
    bool ok = (sq >= lbl_8027D528);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        dir->x *= inv;
        dir->y *= inv;
        dir->z *= inv;
    }

    *(float*)(self + 0x2A0) = lbl_8027D52C;
}
}
