struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];
};

struct CCollision {
    char data[104];
};

extern "C" {
extern float lbl_802A7A1C;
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
void CDebugI_PrintToScreen_802269B0(void*, const char*, ...);
void fn_8016A638(void*);
float x_sqrt__Ff(float);
void GetRotations__6CActorCFP7radian3(void*, radian3*);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);
void* Refresh__6CActorCFv(void*);
void AddPhysics__6CActorFv(void*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void fn_800D5944(void*, int, int);

static inline void NormalizeVec(vector3& v) {
    float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq >= lbl_8027C3E4) {
        float inv = x_1oversqrt__Ff(lenSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    } else {
        float sx = v.x * lbl_8027C3E8;
        float sy = v.y * lbl_8027C3E8;
        float sz = v.z * lbl_8027C3E8;
        float lenSq2 = sx * sx + sy * sy + sz * sz;
        if (lenSq2 >= lbl_8027C3E4) {
            float inv = x_1oversqrt__Ff(lenSq2);
            v.x = sx * inv;
            v.y = sy * inv;
            v.z = sz * inv;
        }
    }
}

void fn_8018A40C(char* self, float dt) {
    lbl_802A7A1C = lbl_802A7A1C - dt;
    void* sPtr = *(void**)(self + 324);
    int st = 0;
    if (sPtr != 0) {
        st = *(int*)sPtr;
    }
    int r22 = 0;
    if (st == 87) {
        r22 = 1;
        lbl_802A7A1C = lbl_8027C3BC;
    }

    vector3 start;
    start.x = lbl_8027C3C0;
    start.y = lbl_8027C3C4;
    start.z = lbl_8027C3C0;

    vector3 dir;
    dir.x = lbl_8027C3C0;
    dir.y = lbl_8027C3CC;
    dir.z = lbl_8027C3C0;

    CCollision col;
    vector3* pos = (vector3*)(self + 72);
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 88), &col, self, 3, pos, &dir, lbl_8027C3C8);

    if (hit != 0) {
        vector3 normal;
        FaceNormal__10CCollisionCFv(&normal, &col);
        start.x = normal.x;
        start.y = normal.y;
        start.z = normal.z;

        vector3 moveVec;
        moveVec.x = lbl_8027C3C0;
        moveVec.y = *(float*)((char*)&col + 28) - pos->y;
        moveVec.z = lbl_8027C3C0;
        Move__6CActorFRC7vector3P18CCollisionSubspacei(self, &moveVec, 0, 0);
    }

    float angle = x_acos__Ff(start.y);
    float angleDeg = angle * lbl_8027C3D0;
    CDebugI_PrintToScreen_802269B0(lbl_80309C01, lbl_8027C38C, angleDeg);
    fn_8016A638(self);

    float absAngle = angle;
    if (absAngle < lbl_8027C3C0) {
        absAngle = -absAngle;
    }

    int steps = (int)(dt / lbl_8027C3DC);
    int condAngle = (absAngle < lbl_8027C3D8);
    int count = steps + 1;

    if (count > 0) {
        for (int i = 0; i < count; i++) {
            float f13 = *(float*)(self + 1436);
            float f0 = *(float*)(self + 1148);
            float f26 = f13 * f0;

            vector3* phys = *(vector3**)(self + 276);
            vector3* pVel = phys ? (vector3*)((char*)phys + 28) : (vector3*)&m_ZeroVector__6CActor;
            vector3 velCopy = *pVel;

            float spd = x_sqrt__Ff(velCopy.x * velCopy.x + velCopy.y * velCopy.y + velCopy.z * velCopy.z);

            radian3 rot;
            GetRotations__6CActorCFP7radian3(self, &rot);

            vector3 horizVec;
            horizVec.x = -start.z;
            horizVec.y = lbl_8027C3C0;
            horizVec.z = start.x;

            float normalHoriz = x_sqrt__Ff(horizVec.x * horizVec.x + horizVec.z * horizVec.z);
            float f29 = lbl_8027C3C0;

            if (normalHoriz > lbl_8027C3E0) {
                NormalizeVec(horizVec);

                vector3 tangent;
                tangent.x = horizVec.y * start.z - horizVec.z * start.y;
                tangent.y = horizVec.z * start.x - horizVec.x * start.z;
                tangent.z = horizVec.x * start.y - horizVec.y * start.x;

                NormalizeVec(tangent);

                float t_yaw = x_atan2__Fff(tangent.x, tangent.z);
                f29 = x_MinAngleDiff__Fff(rot.y + f26, t_yaw);
                tangent.x = -tangent.x;
                tangent.y = -tangent.y;
                tangent.z = -tangent.z;
            }

            if (r22 != 0) {
                float absF29 = (f29 < lbl_8027C3C0) ? -f29 : f29;
                if (absF29 < lbl_8027C3EC) {
                    char* vtbl = *(char**)(self + 608);
                    short off = *(short*)(vtbl + 608);
                    void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                    fn(self + off, 86);
                }
            } else {
                float absF29 = (f29 < lbl_8027C3C0) ? -f29 : f29;
                if (absF29 > lbl_8027C3D8) {
                    vector3* pV2 = phys ? (vector3*)((char*)phys + 28) : (vector3*)&m_ZeroVector__6CActor;
                    float spd2 = x_sqrt__Ff(pV2->x * pV2->x + pV2->y * pV2->y + pV2->z * pV2->z);
                    if (spd2 < lbl_8027C3F0) {
                        char* vtbl = *(char**)(self + 608);
                        short off = *(short*)(vtbl + 608);
                        void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 612);
                        fn(self + off, 87);
                        r22 = 1;
                    }
                }
            }

            if (!condAngle) {
                rot.y += f26;
            }

            float normalYaw = x_atan2__Fff(start.x, start.z);
            float rotDiff = x_MinAngleDiff__Fff(rot.y + lbl_8027C3F4, normalYaw);

            if (lbl_802A7A1C > lbl_8027C3C0 && (rotDiff * lbl_8027C3D0 > lbl_8027C3F8)) {
                rot.y += rotDiff * *(float*)(self + 1144);
            }

            float absRotDiff = (rotDiff < lbl_8027C3C0) ? -rotDiff : rotDiff;
            float f31 = absRotDiff;
            if (f31 > lbl_8027C3FC) {
                f31 = lbl_8027C3FC - (f31 - lbl_8027C3FC);
            }

            float f13_2 = *(float*)(self + 1152) * f31;
            float f11_2 = f31 / (*(float*)(self + 1156) * f31);
            float f30_2 = lbl_8027C3C4 - (f31 / f13_2);
            if (f31 > lbl_8027C3FC) {
                f30_2 = f30_2 * f30_2;
            }

            float f31_2 = lbl_8027C3C4 - (f31 / lbl_8027C3FC);

            vector3 localVel;
            localVel.x = lbl_8027C3C0;
            localVel.y = lbl_8027C3C0;
            localVel.z = -(f11_2 * f30_2);

            if (lbl_802A7A1C <= lbl_8027C3C0) {
                if (*(char*)(self + 50) != 0) {
                    char* vtbl = *(char**)(self + 608);
                    short off = *(short*)(vtbl + 776);
                    void* (*fn)(void*, void*) = *(void* (**)(void*, void*))(vtbl + 780);
                    void* actor = *(void**)(self + 124);
                    void* ref = actor ? Refresh__6CActorCFv(actor) : 0;
                    fn(self + off, ref);
                    *(char*)(self + 50) = 0;
                }

                float* pMat = (float*)(self + 328);
                vector3 trans;
                trans.x = localVel.x * pMat[0] + localVel.y * pMat[4] + localVel.z * pMat[8];
                trans.y = localVel.x * pMat[1] + localVel.y * pMat[5] + localVel.z * pMat[9];
                trans.z = localVel.x * pMat[2] + localVel.y * pMat[6] + localVel.z * pMat[10];

                velCopy.x = trans.x;
                velCopy.y = trans.y;
                velCopy.z = trans.z;

                trans.x *= f31_2;
                trans.y *= f31_2;
                trans.z *= f31_2;
                localVel = trans;
            } else {
                vector3* p1472 = (vector3*)(self + 1472);
                float speed1472 = x_sqrt__Ff(p1472->x * p1472->x + p1472->y * p1472->y + p1472->z * p1472->z);
                localVel.x = lbl_8027C3C0;
                localVel.y = lbl_8027C3C0;
                localVel.z = -speed1472;

                if (*(char*)(self + 50) != 0) {
                    char* vtbl = *(char**)(self + 608);
                    short off = *(short*)(vtbl + 776);
                    void* (*fn)(void*, void*) = *(void* (**)(void*, void*))(vtbl + 780);
                    void* actor = *(void**)(self + 124);
                    void* ref = actor ? Refresh__6CActorCFv(actor) : 0;
                    fn(self + off, ref);
                    *(char*)(self + 50) = 0;
                }

                float* pMat = (float*)(self + 328);
                vector3 trans;
                trans.x = localVel.x * pMat[0] + localVel.y * pMat[4] + localVel.z * pMat[8];
                trans.y = localVel.x * pMat[1] + localVel.y * pMat[5] + localVel.z * pMat[9];
                trans.z = localVel.x * pMat[2] + localVel.y * pMat[6] + localVel.z * pMat[10];

                trans.x *= f31_2;
                trans.y *= f31_2;
                trans.z *= f31_2;
                localVel = trans;
            }

            float absAngle2 = (angle < lbl_8027C3C0) ? -angle : angle;
            float f1_scale = lbl_8027C3C4;
            if (absAngle2 > lbl_8027C400) {
                f1_scale = lbl_8027C3C4 - ((absAngle2 - lbl_8027C400) / lbl_8027C404);
            }

            localVel.x *= f1_scale;
            localVel.y *= f1_scale;
            localVel.z *= f1_scale;

            float f11_3 = *(float*)(self + 1136);
            localVel.x = velCopy.x + localVel.x * f11_3;
            localVel.y = velCopy.y + localVel.y * f11_3;
            localVel.z = velCopy.z + localVel.z * f11_3;

            if (!condAngle) {
                float f0_mul = *(float*)(self + 1160);
                localVel.x *= f0_mul;
                localVel.y *= f0_mul;
                localVel.z *= f0_mul;
            }

            float f0_add = *(float*)(self + 1140);
            localVel.x += *(float*)(self + 176) * f0_add;
            localVel.y += *(float*)(self + 180) * f0_add;
            localVel.z += *(float*)(self + 184) * f0_add;

            if (*(void**)(self + 276) == 0) {
                AddPhysics__6CActorFv(self);
            }
            float* physPtr = (float*)*(void**)(self + 276);
            physPtr[7] = localVel.x;
            physPtr[8] = localVel.y;
            physPtr[9] = localVel.z;

            SetRotations__6CActorFRC7radian3(self, &rot);
        }
    }

    float f0_post = *(float*)(self + 1436);
    float f12_post = f0_post * lbl_8027C3D0;
    if (f12_post < lbl_8027C3C0) {
        f12_post = -f12_post;
    }

    float f1_post = (f12_post / lbl_8027C408) * lbl_8027C40C;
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

    if (f0_post < lbl_8027C3C0) {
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
                fn_800D5944(self, 186, 186);
            }
        } else if (f13_anim < lbl_8027C424) {
            if (*(int*)(self + 2620) != 185) {
                *(int*)(self + 2620) = 185;
                fn_800D5944(self, 185, 185);
            }
        } else {
            if (*(int*)(self + 2620) != 86) {
                *(int*)(self + 2620) = 86;
                fn_800D5944(self, 86, 86);
            }
        }
    }
}
}
