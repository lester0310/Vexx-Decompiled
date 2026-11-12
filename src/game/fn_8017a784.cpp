// NONMATCHING: 160/156 instructions (-16 bytes)
// BLOCKER: bool-idiom
// NOTES: ### fn_8017a784 — size 160/156

struct Vec3 {
    float x, y, z;
};

struct CCollision {
    double align;
    char pad[96];
};

extern "C" {
extern const float lbl_8027A650;
extern const float lbl_8031E3AC;
extern const float lbl_802A7A20;
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, void*, void*, int, const Vec3*, const Vec3*, float);

bool fn_8017A784(char* self) {
    CCollision col;
    Vec3 a;
    Vec3 dir;

    a.x = lbl_8027A650;
    a.y = -*(float*)(self + 0x4C4);
    a.z = lbl_8027A650;

    float radius = lbl_8031E3AC;
    if (radius < lbl_8027A650) {
        radius = -radius;
    }

    dir.x = *(float*)(self + 0x48);
    dir.y = *(float*)(self + 0x4C) - (radius + lbl_802A7A20);
    dir.z = *(float*)(self + 0x50);

    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 0x58), &col, self, 3, &dir, &a, lbl_8027A650);
}
}
