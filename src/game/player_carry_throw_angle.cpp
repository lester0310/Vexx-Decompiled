// MATCHING: 79/79 instructions (316 bytes)

// 0x80184420: Calculate forward aiming vector for object toss
struct Vec3 {
    float x, y, z;
};

struct PosFrame {
    Vec3 pos;
    char pad[5];
};

struct CCollision {
    char data[0x68];
};

extern "C" {
extern const float lbl_8027C1C0;
extern const float lbl_8027C1C4;
extern const float lbl_8031E3AC;
extern const float lbl_802A7A20;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, void* collision, void* actor, int mask, const Vec3* origin,
    const Vec3* direction, float radius);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* position);

void SnapToNearbyGround__13CPlayerObjectFv(void* self) {
    char* p = static_cast<char*>(self);
    float radius = lbl_8027C1C0;

    CCollision collision;
    CCollision* col = &collision;
    Vec3 direction;
    Vec3* pDir = &direction;
    direction.x = radius;
    pDir->y = lbl_8027C1C4;
    pDir->z = radius;

    PosFrame posFrame;

    void* level = *(void**)(p + 0x58);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, self, 3, reinterpret_cast<const Vec3*>(p + 0x48),
            pDir, radius) != 0) {
        posFrame.pos = *reinterpret_cast<Vec3*>(col->data + 0x18);
        const float* pA = &lbl_8031E3AC;
        float a = *pA;
        if (a < radius) {
            a = -a;
        }
        posFrame.pos.y += a + lbl_802A7A20;

        SetPosition__6CActorFRC7vector3(self, &posFrame.pos);

        *reinterpret_cast<CCollision*>(p + 0x8C8) = *col;
        *(void**)(p + 0x8C4) = p + 0x8C8;
        *(int*)(p + 0x84C) = 1;
    }
}
}
