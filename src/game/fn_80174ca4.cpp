// Vexx (GJXP51) - Span Area 1: fn_80174ca4
// Address: 0x80174CA4 - 0x801752F4 (size 0x650)
// Symbol: fn_80174CA4 (fn_80174CA4)

struct vector3 {
    float x, y, z;
};

struct color {
    unsigned char r, g, b, a;
};

struct CCollision {
    char pad[0x70];
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern const vector3 lbl_8031E3CC;
extern const float lbl_8027A464; // 0.0f
extern const float lbl_8027A468; // 0.1f
extern const float lbl_8027A46C; // -1.6f
extern const float lbl_8027A470; // 1e-07f
extern const float lbl_8027A474; // 1e+06f
extern const float lbl_8027A478; // 0.3f

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void* level, CCollision& col, void* actor, int flags, const vector3& start, const vector3& dir, float radius);
vector3* FaceNormal__10CCollisionCFv(vector3* outNormal, const CCollision* col);
void UNREF_color(const color&) __asm__("UNREF_color");
int fn_80199054(void*, void*);
void SetCollides__6CActorFi(void*, int);
void fn_8011B180(vector3*, void*, int);
float x_1oversqrt__Ff(float);
int fn_801EAE7C(void*, const vector3&, const vector3&);
int fn_80188234(void*, float);
void fn_80174920(void*);
void fn_8017416C(vector3*, void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);
void AddPhysics__6CActorFv(void*);

static inline bool normalizeVec(vector3& v) {
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq > lbl_8027A470) {
        float inv = x_1oversqrt__Ff(lenSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
        return true;
    }
    float scaledX = v.x * lbl_8027A474;
    float scaledY = v.y * lbl_8027A474;
    float scaledZ = v.z * lbl_8027A474;
    float lenSq2 = scaledX * scaledX + scaledY * scaledY + scaledZ * scaledZ;
    if (lenSq2 > lbl_8027A470) {
        float inv2 = x_1oversqrt__Ff(lenSq2);
        v.x = scaledX * inv2;
        v.y = scaledY * inv2;
        v.z = scaledZ * inv2;
        return true;
    }
    return false;
}

int fn_80174CA4(char* self, int unused, char* hitInfo) {
    char* phys = *(char**)(self + 276);
    const vector3* vel = (phys != 0) ? (const vector3*)(phys + 28) : &m_ZeroVector__6CActor;

    if (vel->y > lbl_8027A464) return 0;
    if (*(float*)(self + 3252) > lbl_8027A464) return 0;
    if (*(int*)(self + 2220) == 2) return 0;

    vector3 start = *(vector3*)(self + 72);
    start.x += lbl_8031E3CC.x;
    start.y += lbl_8031E3CC.y;
    start.z += lbl_8031E3CC.z;

    const vector3* hitPos = (const vector3*)(hitInfo + 24);
    vector3 dir;
    dir.x = hitPos->x - start.x;
    dir.y = hitPos->y - start.y;
    dir.z = hitPos->z - start.z;

    CCollision col;
    void* level = *(void**)(self + 88);
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col, self, 3, start, dir, 0.0f))
    {
        if (*(int*)(hitInfo + 52) != *(int*)((char*)&col + 52)) {
            return 0;
        }
        vector3 n1, n2;
        FaceNormal__10CCollisionCFv(&n1, &col);
        FaceNormal__10CCollisionCFv(&n2, (CCollision*)hitInfo);
        if (n1.x != n2.x || n1.y != n2.y || n1.z != n2.z) {
            return 0;
        }
    }

    vector3 spherePos = *(vector3*)(self + 72);
    spherePos.y = hitPos->y;

    vector3 sphereDir;
    sphereDir.x = lbl_8027A464;
    sphereDir.y = lbl_8027A46C;
    sphereDir.z = lbl_8027A464;

    color c1, c2;
    c1.r = 0; c1.g = 0; c1.b = 0xFF; c1.a = 0;
    UNREF_color(c1);

    vector3 probeTarget;
    probeTarget.x = spherePos.x + sphereDir.x;
    probeTarget.y = spherePos.y + sphereDir.y;
    probeTarget.z = spherePos.z + sphereDir.z;

    c2.r = 0; c2.g = 0xFF; c2.b = 0; c2.a = 0;
    UNREF_color(c2);

    CCollision col2;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            level, col2, self, 3, spherePos, sphereDir, lbl_8027A468))
    {
        if (*(int*)((char*)&col2 + 80) != 0) {
            if (fn_80199054(self, &col2) == 0) {
                SetCollides__6CActorFi(self, 1);
                return 0;
            }
        }
    }

    SetCollides__6CActorFi(self, 0);

    if (*(int*)hitInfo == 0 && *(int*)(hitInfo + 92) < 0) {
        goto fallthrough;
    }

    {
        vector3 v1;
        fn_8011B180(&v1, hitInfo, *(int*)(hitInfo + 92));
        vector3 v2 = v1;
        if (!normalizeVec(v2)) {
            goto fallthrough;
        }

        vector3 vDelta;
        vDelta.x = *(float*)(hitInfo + 24) - *(float*)(self + 72);
        vDelta.y = *(float*)(hitInfo + 28) - *(float*)(self + 76);
        vDelta.z = *(float*)(hitInfo + 32) - *(float*)(self + 80);

        float lenSq = vDelta.x * vDelta.x + vDelta.y * vDelta.y + vDelta.z * vDelta.z;
        if (lenSq > lbl_8027A470) {
            float inv = x_1oversqrt__Ff(lenSq);
            vDelta.x *= inv;
            vDelta.y *= inv;
            vDelta.z *= inv;
        } else {
            float sx = vDelta.y * lbl_8027A474;
            float sy = vDelta.x * lbl_8027A474;
            float sz = vDelta.z * lbl_8027A474;
            float lenSq2 = sx * sx + sy * sy + sz * sz;
            if (lenSq2 > lbl_8027A470) {
                float inv2 = x_1oversqrt__Ff(lenSq2);
                vDelta.x = sy * inv2;
                vDelta.y = sx * inv2;
                vDelta.z = sz * inv2;
            }
        }

        float dot = -vDelta.z * v2.x + vDelta.y * v2.y + vDelta.x * v2.z;
        vDelta.x = -vDelta.z;
        vDelta.z = vDelta.x;
        if (dot < lbl_8027A464) {
            v2.x = -v2.x;
            v2.y = -v2.y;
            v2.z = -v2.z;
        }

        vector3 vScaled;
        vScaled.x = v2.x * lbl_8027A478;
        vScaled.y = v2.y * lbl_8027A478;
        vScaled.z = v2.z * lbl_8027A478;

        vector3 p1, p2;
        p2.x = *(float*)(hitInfo + 24) + vScaled.x;
        p2.y = *(float*)(hitInfo + 28) + vScaled.y;
        p2.z = *(float*)(hitInfo + 32) + vScaled.z;

        p1.x = *(float*)(hitInfo + 24) - vScaled.x;
        p1.y = *(float*)(hitInfo + 28) - vScaled.y;
        p1.z = *(float*)(hitInfo + 32) - vScaled.z;

        if (fn_801EAE7C(self + 14340, p1, p2) == 0) {
            SetCollides__6CActorFi(self, 1);
            return 0;
        }
    }

fallthrough:
    if (fn_80188234(self, lbl_8027A464) == 0) {
        SetCollides__6CActorFi(self, 1);
        fn_80174920(self);
        vector3 newPos;
        fn_8017416C(&newPos, self);
        SetPosition__6CActorFRC7vector3(self, newPos);
        if (*(void**)(self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        char* pPhys = *(char**)(self + 276);
        *(float*)(pPhys + 28) = lbl_8027A464;
        *(float*)(pPhys + 32) = lbl_8027A464;
        *(float*)(pPhys + 36) = lbl_8027A464;
        *(float*)(self + 284) = lbl_8027A464;
        *(float*)(self + 288) = lbl_8027A464;
        *(float*)(self + 292) = lbl_8027A464;

        char* p608 = *(char**)(self + 608);
        short off = *(short*)(p608 + 608);
        void (*fn)(char*, int) = *(void (**)(char*, int))(p608 + 612);
        fn(self + off, 38);

        *(int*)(self + 2836) = 1;
        *(int*)(self + 2832) = 1;
        return 1;
    }

    SetCollides__6CActorFi(self, 1);
    return 0;
}
}
