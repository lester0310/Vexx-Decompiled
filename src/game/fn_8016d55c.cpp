// Vexx (GJXP51) - Span Area 1: fn_8016d55c
// Address: 0x8016D55C - 0x8016D960 (size 0x404)

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
int fn_80251790(void*, int);
void AddPhysics__6CActorFv(void*);
float fn_8016B604(void*);
extern vector3 m_ZeroVector__6CActor;
void ForwardInWorld__6CActorCFv(vector3*, void*);
void fn_80197AB0(void*);
void AddFollowAdditionalMovement(void*, const vector3*);
void fn_801AC6D0(float);

void fn_8016D55C(void* self) {
    if (*(float*)((char*)self + 1444) == 0.0f && *(float*)((char*)self + 1448) == 0.0f) {
        vector3 angles;
        if (*(int*)((char*)self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
        } else {
            angles = *(vector3*)((char*)self + 264);
        }
        angles.y = *(float*)((char*)self + 1496);
        SetRotations__6CActorFRC7radian3(self, (const radian3*)&angles);
    }

    void* r29 = (char*)self + 1328;
    if (fn_80251790(r29, 5) != 0) {
        if (*(void**)((char*)self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        void* pPhys = *(void**)((char*)self + 276);
        float speed = *(float*)((char*)self + 1052);
        if (fn_80251790(r29, 1) != 0) {
            *(float*)((char*)pPhys + 32) = speed * 4.0f;
        } else {
            *(float*)((char*)pPhys + 32) = speed;
        }
    } else if (fn_80251790(r29, 6) != 0) {
        if (*(void**)((char*)self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        void* pPhys = *(void**)((char*)self + 276);
        float speed = -*(float*)((char*)self + 1052);
        if (fn_80251790(r29, 1) != 0) {
            *(float*)((char*)pPhys + 32) = speed * 4.0f;
        } else {
            *(float*)((char*)pPhys + 32) = speed;
        }
    } else {
        if (*(void**)((char*)self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        *(float*)((char*)*(void**)((char*)self + 276) + 32) = 0.0f;
    }

    float f1 = fn_8016B604(self);
    float f31 = f1 * *(float*)((char*)self + 1056);
    if (fn_80251790(r29, 1) != 0) {
        f31 *= 4.0f;
    }

    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)((char*)*(void**)((char*)self + 276) + 28) = 0.0f;

    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)((char*)*(void**)((char*)self + 276) + 36) = 0.0f;

    if (fn_80251790(r29, 0) != 0) {
        *(char*)((char*)self + 50) |= 2;
        if (*(int*)((char*)self + 244) != 0) {
            *(int*)((char*)self + 244) = 0;
            BuildAngles__15CSchizoRotationFRC10quaternion((vector3*)((char*)self + 264), (const quaternion*)((char*)self + 248));
        }
        *(float*)((char*)self + 268) = 0.0f;

        float f0 = *(float*)((char*)self + 1056);
        float f13 = *(float*)((char*)self + 1444) * f0;
        float f12 = *(float*)((char*)self + 1448) * f0;
        if (fn_80251790(r29, 1) != 0) {
            f12 *= 4.0f;
            f13 *= 4.0f;
        }

        void* phys = *(void**)((char*)self + 276);
        vector3* pVel = phys ? (vector3*)((char*)phys + 28) : &m_ZeroVector__6CActor;
        vector3 v8;
        v8.x = f13;
        v8.y = pVel->y;
        v8.z = f12;

        if (*(void**)((char*)self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        *(vector3*)((char*)*(void**)((char*)self + 276) + 28) = v8;
    } else {
        if (*(void**)((char*)self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        void* pPhys = *(void**)((char*)self + 276);
        vector3 fwd;
        ForwardInWorld__6CActorCFv(&fwd, self);

        vector3 vScaled;
        vScaled.x = fwd.x * f31;
        vScaled.y = fwd.y * f31;
        vScaled.z = fwd.z * f31;

        *(float*)((char*)pPhys + 28) += vScaled.x;
        *(float*)((char*)pPhys + 32) += vScaled.y;
        *(float*)((char*)pPhys + 36) += vScaled.z;
    }

    vector3 diff = *(vector3*)((char*)self + 72);
    diff.x -= *(float*)((char*)self + 196);
    diff.y -= *(float*)((char*)self + 200);
    diff.z -= *(float*)((char*)self + 204);
    diff.x = 0.0f;
    diff.z = 0.0f;

    fn_80197AB0(self);
    AddFollowAdditionalMovement(self, &diff);
    fn_80197AB0(self);
    fn_801AC6D0(1.0f);
}
}
