extern "C" {
extern const float lbl_8027C2B0;
extern const float lbl_8027C2B4;
extern const float lbl_8027C2B8;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mask, const void* origin,
    const void* direction, float radius);
int IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(void* actor, void* collision);
}

struct CCollision {
    char pad[0x50];
    int blocking;
    char pad2[0x14];
};

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

extern "C" bool JinxCanStandHere__13CPlayerObjectFv(char* player, float f) {
    const float* radius = &lbl_8027C2B0;
    float a = f;
    CCollision collision;
    CCollision* col = &collision;
    vector3 origin = *(vector3*)(player + 72);
    vector3 direction;
    const float* one = &lbl_8027C2B4;

    if (a < lbl_8027C2B8)
        a = -a;

    vector3* pd = &direction;
    direction.x = lbl_8027C2B8;
    direction.y = *one - a;
    pd->z = lbl_8027C2B8;

    void* level = *(void**)(player + 88);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, player, 3, &origin, pd, *radius)
        && col->blocking)
        return IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(player, col) == 0;

    return false;
}
