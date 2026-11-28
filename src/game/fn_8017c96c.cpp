// Vexx (GJXP51) - Span Area 1: fn_8017c96c
// Address: 0x8017C96C - 0x8017CC58 (size 0x2EC)
// Symbol: fn_8017C96C (fn_8017C96C)

struct vector3 {
    float X, Y, Z;
};

class CActor {
public:
    vector3 RightwardInWorld() const;
    vector3 LeftwardInWorld() const;
};

class CCollision {};

class CLevel {
public:
    int FindClosestBlockingCollisionFromSphere(CCollision& col, const CActor* actor, int mask, const vector3& start, const vector3& end, float radius) const;
};

extern "C" {
    float x_sqrt__Ff(float);
    extern vector3 lbl_8031E3C0;
    extern vector3 lbl_8031E3A8;
    extern const float lbl_8027A6E0; // 0.75f
    extern const float lbl_802A7A24; // 0.3f

    int fn_8017C96C(void* self, void* arg1);
}

extern "C" int fn_8017C96C(void* self, void* arg1) {
    char* actor = (char*)self;
    vector3 vec = *(const vector3*)((char*)arg1 + 36);

    float f0_75 = lbl_8027A6E0;
    vec.X = -vec.X;
    vec.Y = -vec.Y;
    vec.Z = -vec.Z;

    float len = x_sqrt__Ff(vec.X * vec.X + vec.Y * vec.Y + vec.Z * vec.Z);
    float scale = (len > 0.0f) ? (f0_75 / len) : 0.0f;
    vec.X *= scale;
    vec.Y *= scale;
    vec.Z *= scale;

    char col[104];
    CLevel* level = *(CLevel**)(actor + 88);
    const vector3* pPos = (const vector3*)(actor + 72);

    vector3 start;
    start.X = lbl_8031E3C0.X + pPos->X;
    start.Y = lbl_8031E3C0.Y + pPos->Y;
    start.Z = lbl_8031E3C0.Z + pPos->Z;

    if (!level->FindClosestBlockingCollisionFromSphere(*(CCollision*)col, (CActor*)actor, 3, start, vec, 0.0f)) {
        return 0;
    }

    vector3 right = ((CActor*)actor)->RightwardInWorld();
    float f0_3 = lbl_802A7A24;
    start.X = right.X * f0_3 + pPos->X;
    start.Y = right.Y * f0_3 + pPos->Y;
    start.Z = right.Z * f0_3 + pPos->Z;

    if (!level->FindClosestBlockingCollisionFromSphere(*(CCollision*)col, (CActor*)actor, 3, start, vec, 0.0f)) {
        return 0;
    }

    vector3 left = ((CActor*)actor)->LeftwardInWorld();
    start.X = left.X * f0_3 + pPos->X;
    start.Y = left.Y * f0_3 + pPos->Y;
    start.Z = left.Z * f0_3 + pPos->Z;

    if (!level->FindClosestBlockingCollisionFromSphere(*(CCollision*)col, (CActor*)actor, 3, start, vec, 0.0f)) {
        return 0;
    }

    start.X = lbl_8031E3A8.X + pPos->X;
    start.Y = lbl_8031E3A8.Y + pPos->Y;
    start.Z = lbl_8031E3A8.Z + pPos->Z;

    if (!level->FindClosestBlockingCollisionFromSphere(*(CCollision*)col, (CActor*)actor, 3, start, vec, 0.0f)) {
        return 0;
    }

    return 1;
}
