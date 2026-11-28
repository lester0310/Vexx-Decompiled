struct Vec3 {
    float x, y, z;
};

struct CCollision {
    char data[104];
};

extern "C" {
extern const float lbl_8027A684; // 0.0f
extern const float lbl_8027A688; // 0.05f
extern const float lbl_8027A68C; // 0.25f
extern const float lbl_802A7A20; // 0.3f
extern const float lbl_802A7A3C; // 0.36f
extern const float lbl_8031E3AC;

float x_sqrt__Ff(float x);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision* hit, const void* actor, int flags, const Vec3* start, const Vec3* dir, float radius
);

int WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(const char* self, const CCollision* col) {
    struct {
        CCollision hit; // 8(r1), 104 B
        Vec3 start;     // 112(r1), 12 B
        int pad0;       // 124(r1), 4 B
        Vec3 dir;       // 128(r1), 12 B
        volatile char pad1[32];
    } loc;

    Vec3* pstart = &loc.start;
    Vec3* pdir = &loc.dir;
    float zero = lbl_8027A684;
    const Vec3* selfPos = (const Vec3*)(self + 72);
    float val = lbl_8031E3AC;
    *pstart = *selfPos;

    if (val < zero)
        val = -val;

    float f10 = lbl_802A7A20;
    float f12 = lbl_8027A688;
    float f13 = lbl_802A7A3C;
    pstart->y = (pstart->y - (val + f10)) + (f13 + f12);

    *pdir = *(const Vec3*)((const char*)col + 24);
    float f31 = f10 + lbl_8027A68C;

    pdir->x = pdir->x - selfPos->x;
    pdir->y = zero;
    pdir->z = pdir->z - selfPos->z;

    float dist = x_sqrt__Ff(pdir->x * pdir->x + zero + pdir->z * pdir->z);

    float scale;
    if (dist > zero)
        scale = f31 / dist;
    else
        scale = zero;

    pdir->x *= scale;
    pdir->y *= scale;
    pdir->z *= scale;

    void* level = *(void**)(self + 88);
    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        level, &loc.hit, self, 3, pstart, pdir, lbl_8027A684
    );
}
}
