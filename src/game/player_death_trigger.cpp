// NONMATCHING: 212/208 instructions (-16 bytes)
// BLOCKER: codegen
// NOTES: ### player_death_trigger (fn_80188234) — body 52 insns, compiled 53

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

struct Vec3 {
    float x, y, z;
};

extern "C" bool fn_80188234(char* player, float f) {
    float a = f;
    CCollision collision;
    CCollision* col = &collision;
    Vec3 origin = *(Vec3*)(player + 72);

    if (a < lbl_8027C2B8)
        a = -a;

    Vec3 direction;
    direction.x = lbl_8027C2B8;
    direction.y = lbl_8027C2B4 - a;
    direction.z = lbl_8027C2B8;

    void* level = *(void**)(player + 88);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, player, 3, &origin, &direction, lbl_8027C2B0)
        && col->blocking)
        return fn_80199054(player, col) != 0;

    return false;
}
