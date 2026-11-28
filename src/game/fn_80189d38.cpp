// Vexx (GJXP51) - Span Area 1: fn_80189d38
// Address: 0x80189D38 - 0x8018A288 (size 0x550)

struct vector3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct radian3 {
    float x, y, z;
};

extern "C" {
void FaceNormal__10CCollisionCFv(vector3*, void*);
void fn_8017E6E0(void*);
float x_acos__Ff(float);
float x_atan2__Fff(float, float);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, void*);
float x_ModAngle2__Ff(float);
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
void* Refresh__6CActorCFv(void*);
void AddPhysics__6CActorFv(void*);

extern vector3 m_ZeroVector__6CActor;

void fn_80189D38(void* self) {
    void* statePtr = *(void**)((char*)self + 324);
    int state = 0;
    if (statePtr != 0) {
        state = *(int*)statePtr;
    }
    if (state == 86 || state == 87) {
        return;
    }

    vector3 normal;
    FaceNormal__10CCollisionCFv(&normal, (char*)self + 2248);

    if (normal.x == 0.0f && normal.y == 0.0f) {
        return;
    }

    if (*(void**)((char*)self + 3376) == 0) {
        fn_8017E6E0(self);
    }

    float angleDeg = x_acos__Ff(normal.y) * 57.2958f;
    float f28 = ((angleDeg - 10.0f) / 60.0f) * 5.0f + 1.0f;
    if (angleDeg > 60.0f) {
        angleDeg = 60.0f;
    }

    float faceYaw = x_atan2__Fff(normal.x, normal.z);
    radian3 rot;
    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (char*)self + 248);
    } else {
        rot = *(radian3*)((char*)self + 264);
    }

    float diffYaw = x_ModAngle2__Ff((rot.y + 3.14159f) - faceYaw);
    float absDiff = (diffYaw >= 0.0f) ? diffYaw : -diffYaw;

    if (absDiff > 1.5708f && angleDeg > 5.0f) {
        int subState = 0;
        void* sPtr = *(void**)((char*)self + 324);
        if (sPtr != 0) {
            subState = *(int*)sPtr;
        }
        if (subState >= 2 && subState <= 5) {
            vector3* vel = (vector3*)((char*)self + 276);
            vector3* pV = (vel != 0) ? (vector3*)((char*)vel + 28) : &m_ZeroVector__6CActor;
            float speed = x_sqrt__Ff(pV->x * pV->x + pV->y * pV->y + pV->z * pV->z);
            if (speed > 2.0f) {
                return;
            }
        }
    }

    if (angleDeg > 5.0f) {
        vector3 pushVec;
        pushVec.x = 0.0f;
        pushVec.y = 0.0f;
        pushVec.z = f28;
        float s, c;
        x_sincos__FfRfRf(faceYaw, s, c);
        float nx = pushVec.x * c - pushVec.z * s;
        float nz = pushVec.x * s + pushVec.z * c;
        pushVec.x = nx;
        pushVec.z = nz;

        vector3* vel = (vector3*)((char*)self + 276);
        vector3* pV = (vel != 0) ? (vector3*)((char*)vel + 28) : &m_ZeroVector__6CActor;
        float currentSpeed = x_sqrt__Ff(pV->x * pV->x + pV->y * pV->y + pV->z * pV->z);
        float pushSpeed = x_sqrt__Ff(pushVec.x * pushVec.x + pushVec.y * pushVec.y + pushVec.z * pushVec.z);

        if (currentSpeed < pushSpeed) {
            goto apply_vel;
        }
    } else {
        vector3* vel = (vector3*)((char*)self + 276);
        vector3* pV = (vel != 0) ? (vector3*)((char*)vel + 28) : &m_ZeroVector__6CActor;
        vector3 localVel;
        localVel.x = pV->x;
        localVel.y = pV->z;
        localVel.z = 0.0f;

        float horizSpeed = x_sqrt__Ff(localVel.x * localVel.x + localVel.y * localVel.y);
        float maxSpeed = *(float*)((char*)self + 1128);

        if (horizSpeed < maxSpeed) {
            if (horizSpeed > 0.01f) {
                float inv = 1.0f / x_sqrt__Ff(localVel.x * localVel.x + localVel.y * localVel.y);
                localVel.x = (localVel.x * inv) * maxSpeed;
                localVel.y = (localVel.y * inv) * maxSpeed;
            } else {
                vector3* pVel28 = (vector3*)((char*)self + 276);
                if (pVel28 != 0) {
                    pVel28 = (vector3*)((char*)pVel28 + 28);
                }
                localVel.x = 0.0f;
                localVel.y = -maxSpeed;
                if (*(char*)((char*)self + 50) != 0) {
                    if (pVel28 != 0) {
                        pVel28->x = 0.0f;
                    }
                    char* vtbl = *(char**)((char*)self + 608);
                    void* actor = *(void**)((char*)self + 124);
                    void* ref = (actor != 0) ? Refresh__6CActorCFv(actor) : 0;
                    short off = *(short*)(vtbl + 776);
                    void* func = *(void**)(vtbl + 780);
                    ((void (*)(void*, void*))func)((char*)self + off, ref);
                    *(char*)((char*)self + 50) = 0;
                }
                float* pMat = (float*)((char*)self + 328);
                vector3 trans;
                trans.x = localVel.x * pMat[4] + localVel.y * pMat[0];
                trans.y = localVel.x * pMat[5] + localVel.y * pMat[1];
                trans.z = localVel.x * pMat[6] + localVel.y * pMat[2];
                localVel.x = trans.x;
                localVel.y = trans.y;
                localVel.z = trans.z;
                if (pVel28 != 0) {
                    *pVel28 = trans;
                }
            }
        }
    }

apply_vel:
    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    vector3* phys = *(vector3**)((char*)self + 276);
    if (phys != 0) {
        // assign velocities
    }

    float absYaw = (diffYaw >= 0.0f) ? diffYaw : -diffYaw;
    if (absYaw > 1.5708f && angleDeg > 5.0f) {
        char* vtbl = *(char**)((char*)self + 608);
        short off = *(short*)(vtbl + 608);
        void* func = *(void**)(vtbl + 612);
        ((void (*)(void*, int))func)((char*)self + off, 87);
    } else {
        char* vtbl = *(char**)((char*)self + 608);
        short off = *(short*)(vtbl + 608);
        void* func = *(void**)(vtbl + 612);
        ((void (*)(void*, int))func)((char*)self + off, 86);
    }
}
}
