// NONMATCHING: 47/52 instructions; direction/radius register setup differs.

extern "C" {
extern const float lbl_8027C2B0;
extern const float lbl_8027C2B4;
extern const float lbl_8027C2B8;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mask, const void* origin,
    const void* direction, float radius);
int fn_80199054(void* actor, void* collision);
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

extern "C" bool fn_80188234(char* player, float f) {
    float a = f;
    CCollision collision;
    CCollision* col = &collision;
    vector3 origin = *(vector3*)(player + 72);

    if (a < lbl_8027C2B8)
        a = -a;

    vector3 direction(lbl_8027C2B8, lbl_8027C2B4 - a, lbl_8027C2B8);

    void* level = *(void**)(player + 88);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, player, 3, &origin, &direction, lbl_8027C2B0)
        && col->blocking)
        return fn_80199054(player, col) == 0;

    return false;
}
