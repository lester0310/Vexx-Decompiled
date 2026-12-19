struct Vec3 {
    float x, y, z;
};

struct CCollision {
    char data[104];
};

inline float AbsF(float x) { return (x < 0.0f) ? -x : x; }
extern "C" {
extern const float lbl_802A7A20; // 0.3f
extern const float lbl_802A7A3C; // 0.36f
extern float lbl_8031E3AC;

float x_sqrt__Ff(float x);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision* hit, const void* actor, int flags, const Vec3* start, const Vec3* dir, float radius
);

int WallInFrontOfPlayer__13CPlayerObjectCFRC10CCollision(const char* self, const CCollision* col) {
    CCollision hit;
    const Vec3& pos = *(const Vec3*)(self + 72);
    Vec3 start = pos;
    float val = AbsF(lbl_8031E3AC);
    float radius = lbl_802A7A20;
    start.y = (start.y - (val + radius)) + (lbl_802A7A3C + 0.05f);

    Vec3 dir = *(const Vec3*)((const char*)col + 24);
    Vec3 unused; // unused 16-byte local: reproduces the retail frame (playbook "unused local")
    float reach = radius + 0.25f;
    dir.x -= pos.x;
    dir.z -= pos.z;
    dir.y = 0.0f;

    float dist = x_sqrt__Ff(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    float scale;
    if (dist > 0.0f)
        scale = reach / dist;
    else
        scale = 0.0f;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;

    return FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 88), &hit, self, 3, &start, &dir, 0.0f);
}
}
