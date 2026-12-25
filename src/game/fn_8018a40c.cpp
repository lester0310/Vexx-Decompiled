struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];
};

struct VEnt {
    short off;
    void (*fn)(void*, void*);
};

struct CCollision {
    char data[104];
};

extern "C" {
extern float g_NoControlDelay_22868;
extern const float lbl_8027C3BC; // 0.4f
extern const float lbl_8027C3C0; // 0.0f
extern const float lbl_8027C3C4; // 1.0f
extern const float lbl_8027C3C8; // 0.07f
extern const float lbl_8027C3CC; // -1.5f
extern const float lbl_8027C3D0; // 57.2958f
extern const float lbl_8027C3D4; // 128.0f
extern const float lbl_8027C3D8; // 2.35619f
extern const float lbl_8027C3DC; // 0.017f
extern const float lbl_8027C3E0; // 0.0001f
extern const float lbl_8027C3E4; // 1e-07f
extern const float lbl_8027C3E8; // 1e+06f
extern const float lbl_8027C3EC; // 0.785398f
extern const float lbl_8027C3F0; // 3.0f
extern const float lbl_8027C3F4; // 3.14159f
extern const float lbl_8027C3F8; // 2.0f
extern const float lbl_8027C3FC; // 1.5708f
extern const float lbl_8027C400; // 2.0944f
extern const float lbl_8027C404; // 1.22173f
extern const float lbl_8027C408; // 180.0f
extern const float lbl_8027C40C; // 120.0f
extern const float lbl_8027C410; // 100.0f
extern const float lbl_8027C414; // 35.0f
extern const float lbl_8027C418; // 0.0174533f
extern const float lbl_8027C41C; // 0.02f
extern const float lbl_8027C420; // 0.01f
extern const float lbl_8027C424; // -0.01f

extern const vector3 m_ZeroVector__6CActor;
extern const char lbl_8027C38C[]; // "Face..."
extern char lbl_80309C01[];

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, CCollision*, void*, int, const vector3*, const vector3*, float);
void FaceNormal__10CCollisionCFv(vector3*, const CCollision*);
void Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3*, void*, int);
float x_acos__Ff(float);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
float x_sqrt__Ff(float);
void GetRotations__6CActorCFP7radian3(void*, radian3*);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
void* Refresh__6CActorCFv(void*);
void AddPhysics__6CActorFv(void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);

static inline void NormalizeVec(vector3& v, float big) {
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    float inv;
    if (lenSq >= lbl_8027C3E4) {
        inv = x_1oversqrt__Ff(lenSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    } else {
        float sx = v.x * big;
        float sy = v.y * big;
        float sz = v.z * big;
        lenSq = sx * sx + sy * sy + sz * sz;
        if (lenSq >= lbl_8027C3E4) {
            inv = x_1oversqrt__Ff(lenSq);
            v.x = sx * inv;
            v.y = sy * inv;
            v.z = sz * inv;
        }
    }
}

static inline vector3 mulMat(const vector3& v, const float* m) {
    vector3 r;
    r.x = v.x * m[0] + v.y * m[4] + v.z * m[8];
    r.y = v.x * m[1] + v.y * m[5] + v.z * m[9];
    r.z = v.x * m[2] + v.y * m[6] + v.z * m[10];
    return r;
}

static inline vector3 scaled(const vector3& v, float s) {
    vector3 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

static inline void addTo(vector3& a, const vector3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static inline void SetVel(char* s, const vector3& v) { *(vector3*)(*(char**)(s + 276) + 28) = v; }

static inline float* GetMat(char* self) {
    if (*(char*)(self + 50) != 0) {
        VEnt* ve = (VEnt*)(*(char**)(self + 608) + 776);
        char* tgt = self + ve->off;
        void* actor = *(void**)(self + 124);
        void* ref = actor ? Refresh__6CActorCFv(actor) : 0;
        ve->fn(tgt, ref);
        *(char*)(self + 50) = 0;
    }
    return (float*)(self + 328);
}

static inline void InitV(vector3* v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
static inline vector3 MakeV(float x, float y, float z) { vector3 r; r.x = x; r.y = y; r.z = z; return r; }

static inline void Cross(vector3* r, const vector3& a, const vector3& b) {
    InitV(r, a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

void SlopeSlideAdvanceNormal__13CPlayerObjectFf(char* self, float dt) {
    void* sPtr;
    int r22, st;
    sPtr = *(void**)(self + 324);
    g_NoControlDelay_22868 = g_NoControlDelay_22868 - dt;
    r22 = 0;
    st = 0;
    do {} while (0);

    if (sPtr != 0) {
        st = *(int*)sPtr;
    }
    if (st == 87) {
        r22 = 1;
        g_NoControlDelay_22868 = lbl_8027C3BC;
    }

    vector3 start;
    CCollision col;
    vector3 dir;
    vector3* pd = &dir;
    InitV(&start, lbl_8027C3C0, lbl_8027C3C4, lbl_8027C3C0);

    dir.x = lbl_8027C3C0;
    pd->y = lbl_8027C3CC;
    pd->z = lbl_8027C3C0;

    vector3* pos = (vector3*)(self + 72);
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 88), &col, self, 3, pos, pd, lbl_8027C3C8);

    if (hit != 0) {
        do {
        vector3 normal;
        vector3* pn = &normal;
        FaceNormal__10CCollisionCFv(pn, &col);
        start = normal;

        normal.y = *(float*)((char*)&col + 28) - pos->y;
        normal.x = lbl_8027C3C0;
        pn->z = lbl_8027C3C0;
        Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &normal, 0, 0);
        } while (0);
    }

    float angle = x_acos__Ff(start.y);
    float angleDeg = angle * lbl_8027C3D0;
    CDebugI_PrintToScreen_802269B0(lbl_80309C01, lbl_8027C38C, lbl_8027C3D4, lbl_8027C3D4, angleDeg);
    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);

    // Reuse this temporary for the speed scale to keep both values in f11.
    float angleOrScale = *(float*)(self + 1436);
    if (angleOrScale < lbl_8027C3C0) {
        do {
            angleOrScale = -angleOrScale;
        } while (0);
    }

    int steps = (int)(dt / lbl_8027C3DC);
    int flag = (angleOrScale > lbl_8027C3D8);
    int count = steps + 1;
    {
        for (int i = 0; i < count; i++) {
            float big = lbl_8027C3E8;
            float f13 = *(float*)(self + 1436);
            float f0 = *(float*)(self + 1148);
            float f26 = f13 * f0;

            vector3* pVel = *(void**)(self + 276) ? (vector3*)(*(char**)(self + 276) + 28) : (vector3*)&m_ZeroVector__6CActor;
            vector3 velCopy = *pVel;

            float spd = x_sqrt__Ff(velCopy.x * velCopy.x + velCopy.y * velCopy.y + velCopy.z * velCopy.z);

            radian3 rot;
            GetRotations__6CActorCFP7radian3(self, &rot);

            vector3 horizVec;
            float sx = start.x;
            horizVec.x = -start.z;
            vector3* hv = &horizVec;
            hv->y = lbl_8027C3C0;
            horizVec.z = sx;

            float normalHoriz = x_sqrt__Ff(horizVec.x * horizVec.x + horizVec.y * horizVec.y + horizVec.z * horizVec.z);
            float f29 = lbl_8027C3C0;

            if (normalHoriz > lbl_8027C3E0) {
                NormalizeVec(horizVec, big);

                vector3 tangent;
                Cross(&tangent, horizVec, start);
                horizVec = tangent;

                NormalizeVec(horizVec, big);

                float t_yaw = x_atan2__Fff(horizVec.x, horizVec.z);
                f29 = x_MinAngleDiff__Fff(t_yaw, rot.y + f26);
                horizVec.x = -horizVec.x;
                horizVec.y = -horizVec.y;
                horizVec.z = -horizVec.z;
            }

            float absF29;
            if (r22 != 0 && (absF29 = (f29 < lbl_8027C3C0) ? -f29 : f29, absF29 < lbl_8027C3EC)) {
                char* vtbl = *(char**)(self + 608);
                short off = *(short*)(vtbl + 608);
                void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                fn(self + off, 86);
            } else {
                float absF29 = (f29 < lbl_8027C3C0) ? -f29 : f29;
                if (absF29 > lbl_8027C3D8) {
                    vector3* pV2 = *(void**)(self + 276) ? (vector3*)(*(char**)(self + 276) + 28) : (vector3*)&m_ZeroVector__6CActor;
                    float spd2 = x_sqrt__Ff(pV2->x * pV2->x + pV2->y * pV2->y + pV2->z * pV2->z);
                    if (spd2 < lbl_8027C3F0) {
                        do {
                        char* vtbl = *(char**)(self + 608);
                        short off = *(short*)(vtbl + 608);
                        void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                        fn(self + off, 87);
                        r22 = 1;
                        } while (0);
                    }
                }
            }

            if (!flag) {
                do {
                do {
                rot.y += f26;
                } while (0);
                } while (0);
            }

            float normalYaw = x_atan2__Fff(velCopy.x, velCopy.z);
            float rotDiff = x_MinAngleDiff__Fff(normalYaw + lbl_8027C3F4, rot.y);

            if (g_NoControlDelay_22868 <= lbl_8027C3C0 && (angle * lbl_8027C3D0 > lbl_8027C3F8)) {
                rot.y += rotDiff * *(float*)(self + 1144);
            }

            if (rotDiff < lbl_8027C3C0) {
                rotDiff = -rotDiff;
            }
            float f31 = rotDiff;
            if (f31 > lbl_8027C3FC) {
                f31 = lbl_8027C3FC - (f31 - lbl_8027C3FC);
            }

            float f13_2 = *(float*)(self + 1152) * lbl_8027C3FC;
            angleOrScale = f31 / (*(float*)(self + 1156) * lbl_8027C3FC);
            float f30_2 = lbl_8027C3C4 - (f31 / f13_2);
            if (f31 > lbl_8027C3FC) {
                f30_2 = f30_2 * f30_2;
            }

            vector3 vecA;
            vector3* pa = &vecA;
            do {
                float q = f31 / lbl_8027C3FC;
                float z = lbl_8027C3C0;
                float tm = g_NoControlDelay_22868;
                vecA.x = z;
                pa->y = z;
                spd *= angleOrScale;
                f31 = lbl_8027C3C4 - q;
                vecA.z = -spd;
                if (!(tm <= z)) goto skipA;
            } while (0);
            {
                float* m1 = GetMat(self);

                vector3 trans;
                trans.x = m1[0] * vecA.x + m1[4] * vecA.y + m1[8] * vecA.z;
                trans.y = m1[1] * vecA.x + m1[5] * vecA.y + m1[9] * vecA.z;
                trans.z = m1[2] * vecA.x + m1[6] * vecA.y + m1[10] * vecA.z;
                vecA = trans;
                velCopy.x = velCopy.x * f30_2 + vecA.x * f31;
                velCopy.y = velCopy.y * f30_2 + vecA.y * f31;
                velCopy.z = velCopy.z * f30_2 + vecA.z * f31;
                vecA.x *= f31;
                vecA.y *= f31;
                vecA.z *= f31;
            }
        skipA:;

            vector3 vecB;
            vector3* pb = &vecB;
            {
                vector3* p1472 = (vector3*)(self + 1472);
                float speed1472 = x_sqrt__Ff(p1472->x * p1472->x + p1472->y * p1472->y + p1472->z * p1472->z);
                vecB.x = lbl_8027C3C0;
                pb->y = lbl_8027C3C0;
                vecB.z = -speed1472;
            }
            float* m2 = GetMat(self);
            {
                vector3 trans;
                InitV(&trans, m2[0] * vecB.x + m2[4] * vecB.y + m2[8] * vecB.z,
                      m2[1] * vecB.x + m2[5] * vecB.y + m2[9] * vecB.z,
                      m2[2] * vecB.x + m2[6] * vecB.y + m2[10] * vecB.z);
                vecB = trans;
            }
            vecB.x *= f31;
            vecB.y *= f31;
            vecB.z *= f31;

            float f1_scale = (f29 < lbl_8027C3C0) ? -f29 : f29;
            if (f1_scale > lbl_8027C400) {
                f1_scale -= lbl_8027C400;
                f1_scale = lbl_8027C3C4 - f1_scale / lbl_8027C404;
            } else {
                do { do { f1_scale = lbl_8027C3C4; } while (0); } while (0);
            }

            vecB.x *= f1_scale;
            vecB.y *= f1_scale;
            vecB.z *= f1_scale;

            float f11_3 = *(float*)(self + 1136);
            vector3 tB;
            tB.x = vecB.x * f11_3;
            tB.y = vecB.y * f11_3;
            tB.z = vecB.z * f11_3;
            velCopy.x += tB.x;
            velCopy.y += tB.y;
            velCopy.z += tB.z;

            if (flag) {
                float f0_mul = *(float*)(self + 1160);
                velCopy.x *= f0_mul;
                velCopy.y *= f0_mul;
                velCopy.z *= f0_mul;
            }

            float f0_add = *(float*)(self + 1140);
            tB.x = horizVec.x * f0_add;
            tB.y = horizVec.y * f0_add;
            tB.z = horizVec.z * f0_add;
            velCopy.x += tB.x;
            velCopy.y += tB.y;
            velCopy.z += tB.z;

            if (*(void**)(self + 276) == 0) {
                AddPhysics__6CActorFv(self);
            }
            SetVel(self, velCopy);
            vector3 pad;
            (void)&pad;

            vector3 d1, d2, d3;
            SetRotations__6CActorFRC7radian3(self, &rot);
        }
    }

    float f12_post = *(float*)(self + 1436) * lbl_8027C3D0;
    float f1_post = lbl_8027C3C0;
    if (f12_post < f1_post) {
        f12_post = -f12_post;
    }

    f1_post = f12_post / lbl_8027C408;
    f1_post *= lbl_8027C40C;
    vector3* physPost = *(vector3**)(self + 276);
    vector3* pVPost = physPost ? (vector3*)((char*)physPost + 28) : (vector3*)&m_ZeroVector__6CActor;
    float lenSqPost = pVPost->x * pVPost->x + pVPost->y * pVPost->y + pVPost->z * pVPost->z;
    if (lenSqPost > lbl_8027C410) {
        lenSqPost = lbl_8027C410;
    }
    f1_post *= (lenSqPost / lbl_8027C410);
    if (f1_post > lbl_8027C414) {
        f1_post = lbl_8027C414;
    }

    if (*(float*)(self + 1436) < lbl_8027C3C0) {
        f1_post = -(f1_post * lbl_8027C418);
    } else {
        f1_post = f1_post * lbl_8027C418;
    }

    float diff3 = x_MinAngleDiff__Fff(f1_post, *(float*)(self + 14456));
    *(float*)(self + 14456) += diff3 * lbl_8027C41C;
    *(float*)(self + 1436) = lbl_8027C3C0;

    if (r22 == 0) {
        float f13_anim = *(float*)(self + 1444);
        if (f13_anim > lbl_8027C420) {
            if (*(int*)(self + 2620) != 186) {
                *(int*)(self + 2620) = 186;
                PlayAnyModeAnimationFrom__6CActorFi(self, 186);
            }
        } else if (f13_anim < lbl_8027C424) {
            if (*(int*)(self + 2620) != 185) {
                *(int*)(self + 2620) = 185;
                PlayAnyModeAnimationFrom__6CActorFi(self, 185);
            }
        } else {
            if (*(int*)(self + 2620) != 86) {
                *(int*)(self + 2620) = 86;
                PlayAnyModeAnimationFrom__6CActorFi(self, 86);
            }
        }
    }
}
}
