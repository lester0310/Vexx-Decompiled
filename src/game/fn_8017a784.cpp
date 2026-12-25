// Symbol: GroundClearanceToGlide__13CPlayerObjectFv (GroundClearanceToGlide__13CPlayerObjectFv)
// Matches: 39/39 (100.0%)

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

int GroundClearanceToGlide__13CPlayerObjectFv(char* self) {
    CCollision col;
    Vec3 a;
    const float* const pA = &lbl_8027A650;
    a.x = *pA;
    a.y = -*(float*)(self + 0x4C4);
    Vec3* pa = &a;
    const float* const pB = &lbl_8031E3AC;
    float f12 = *pB;
    const float* pDir = (const float*)(self + 0x48);
    CCollision* pCol = &col;
    pa->z = *pA;

    if (f12 < *pA) {
        f12 = -f12;
    }

    Vec3 dir;
    dir.x = *(float*)(self + 0x48);
    dir.y = pDir[1] - (f12 + lbl_802A7A20);
    dir.z = pDir[2];

    return !FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 0x58), pCol, self, 3, &dir, pa, *pA);
}
}
