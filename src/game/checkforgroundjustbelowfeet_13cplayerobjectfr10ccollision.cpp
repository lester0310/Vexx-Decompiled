// Vexx (GJXP51) - Span Area 1: checkforgroundjustbelowfeet_13cplayerobjectfr10ccollision
// Address: 0x8017AEC8 - 0x8017B454 (size 0x58C)
// Symbol: CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision (CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision)

struct Vec3 {
    float x, y, z;
};

struct CCollision {
    char data[104];
};

extern "C" {
extern const float lbl_8027A674; // 0.03f
extern const float lbl_8027A678; // 0.0f
extern const float lbl_8027A67C; // 1.0f
extern const float lbl_8027A680; // 0.02f
extern const float lbl_802A7A20; // 0.3f
extern const float lbl_802A7A3C; // 0.36f
extern float lbl_8031E400;
extern float lbl_8031E3AC;

int HasAnyModeFlags__6CActorCFi(const void* actor, int flags);
float x_sqrt__Ff(float);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision* hit, const void* actor, int flags, const Vec3* start, const Vec3* dir, float radius
);
void FaceNormal__10CCollisionCFv(Vec3* out, const CCollision* col);
void SourcePosition__10CCollisionCFv(Vec3* out, const CCollision* col);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);

int CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(char* self, CCollision& col) {
    CCollision hitCol; // 8(r1)
    Vec3 v1;           // 112(r1)
    Vec3 v2;           // 128(r1)
    Vec3 v3;           // 144(r1)
    Vec3 v4;           // 160(r1)
    Vec3 v5;           // 176(r1)
    Vec3 v6;           // 192(r1)
    Vec3 v7;           // 208(r1)
    Vec3 normal;       // 224(r1) or 240(r1)

    // 0x24: lwz r10, 36(col) -> v1
    v1 = *(Vec3*)((char*)&col + 36);

    v2.x = lbl_8027A678;
    v2.y = lbl_8027A67C;
    v2.z = lbl_8027A678;

    float f5 = lbl_802A7A3C;
    float f4 = lbl_802A7A20;
    float f31 = lbl_8027A674;

    // Cross product: v3 = v2 x v1 (or v1 x v2)
    // 98: fmuls f7, f0(v2.y), f9(v1.x)
    // 9c: fmuls f6, f12(v2.z), f10(v1.y)
    // a4: fmuls f11, f13(v2.x), f8(v1.z)
    // ac: fmsubs f13, f13(v2.x), f10(v1.y), f7
    // b0: fmsubs f0, f0(v2.y), f8(v1.z), f6
    // b8: fmsubs f12, f12(v2.z), f9(v1.x), f11
    v3.x = v2.y * v1.z - v2.z * v1.y;
    v3.y = v2.z * v1.x - v2.x * v1.z;
    v3.z = v2.x * v1.y - v2.y * v1.x;

    // Cross product: v4 = v3 x v1
    v4.x = v3.y * v1.z - v3.z * v1.y;
    v4.y = v3.z * v1.x - v3.x * v1.z;
    v4.z = v3.x * v1.y - v3.y * v1.x;

    float len = (f5 + f4) + f31;

    if (HasAnyModeFlags__6CActorCFi(self, 0x80000)) {
        v5 = v1;
        float d = x_sqrt__Ff(v5.x * v5.x + v5.y * v5.y + v5.z * v5.z);
        float s = (d > lbl_8027A678) ? (lbl_802A7A20 / d) : lbl_8027A678;

        const Vec3* colPt = (const Vec3*)((const char*)&col + 24);
        v5.x = v5.x * s + colPt->x;
        v5.y = v5.y * s + colPt->y;
        v5.z = v5.z * s + colPt->z;

        v6 = v1;
        float d2 = x_sqrt__Ff(v6.x * v6.x + v6.y * v6.y + v6.z * v6.z);
        float s2 = (d2 > lbl_8027A678) ? (lbl_8027A680 / d2) : lbl_8027A678;

        v6.x *= s2;
        v6.y *= s2;
        v6.z *= s2;

        v7 = v4;
        v7.x += v6.x;
        v7.y += v6.y;
        v7.z += v6.z;

        void* level = *(void**)(self + 88);
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, &hitCol, self, 3, &v5, &v7, lbl_802A7A20))
        {
            FaceNormal__10CCollisionCFv(&normal, &hitCol);
            float ny = normal.y;
            if (ny < lbl_8027A678) ny = -ny;
            if (ny < lbl_8031E400) {
                return 0;
            }

            SourcePosition__10CCollisionCFv(&normal, &hitCol);
            float off = lbl_8031E3AC;
            if (off < lbl_8027A678) off = -off;
            normal.y += off;
            SetPosition__6CActorFRC7vector3(self, &normal);
            col = hitCol;
            return 1;
        }
    } else {
        v5 = v1;
        float d = x_sqrt__Ff(v5.x * v5.x + v5.y * v5.y + v5.z * v5.z);
        float s = (d > lbl_8027A678) ? (lbl_8027A680 / d) : lbl_8027A678;

        v5.x *= s;
        v5.y *= s;
        v5.z *= s;

        const Vec3* colPt = (const Vec3*)((const char*)&col + 24);
        v6.x = colPt->x + v5.x;
        v6.y = colPt->y + v5.y;
        v6.z = colPt->z + v5.z;

        v7 = v4;
        float d3 = x_sqrt__Ff(v7.x * v7.x + v7.y * v7.y + v7.z * v7.z);
        float s3 = (d3 > lbl_8027A678) ? (len / d3) : lbl_8027A678;

        v7.x = v7.x * s3 + v5.x;
        v7.y = v7.y * s3 + v5.y;
        v7.z = v7.z * s3 + v5.z;

        void* level = *(void**)(self + 88);
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, &hitCol, self, 3, &v6, &v7, lbl_8027A678))
        {
            FaceNormal__10CCollisionCFv(&normal, &hitCol);
            float ny = normal.y;
            if (ny < lbl_8027A678) ny = -ny;
            if (ny < lbl_8031E400) {
                return 0;
            }

            col = hitCol;
            return 1;
        }
    }

    return 0;
}
}
