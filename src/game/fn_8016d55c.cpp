// Vexx (GJXP51) - Span Area 1: fn_8016d55c
// Address: 0x8016D55C - 0x8016D960 (size 0x404)
// Built with -mps-float: retail saves paired-single halves of f30-f31 (+16 B frame).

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
extern const float lbl_8027A14C; // 0.0f
extern const float lbl_8027A150; // 4.0f
extern const float lbl_8027A154; // 1.0f

vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void AddPhysics__6CActorFv(void*);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void*);
extern vector3 m_ZeroVector__6CActor;
vector3 ForwardInWorld__6CActorCFv(void*);
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void AddFollowAdditionalMovement(void*, const vector3*);
void fn_801AC6D0(void*, float);

struct Input {
    bool IsZero(void* self) {
        return *(float*)((char*)self + 1444) == lbl_8027A14C &&
               *(float*)((char*)self + 1448) == lbl_8027A14C;
    }
};

struct ActorPhys {
    char pad[28];
    vector3 vel;
};

static inline vector3 CallBA(const quaternion* q) {
    return BuildAngles__15CSchizoRotationFRC10quaternion(q);
}

static inline void CopyVec3(vector3& dst, const vector3& src) {
    int a = *(const int*)&src.x;
    int b = *(const int*)&src.y;
    int c = *(const int*)&src.z;
    *(int*)&dst.x = a;
    *(int*)&dst.y = b;
    *(int*)&dst.z = c;
}

static inline void SetVec(vector3* v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void SubAssign(vector3& a, const vector3& b) {
    float bx = b.x;
    float by = b.y;
    a.x -= bx;
    a.y -= by;
    a.z -= b.z;
}

static inline vector3* EnsureVel(void* self) {
    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    return &(*(ActorPhys**)((char*)self + 276))->vel;
}

static inline vector3 GetAngles(void* self) {
    if (*(int*)((char*)self + 244) != 0) {
        return BuildAngles__15CSchizoRotationFRC10quaternion((const quaternion*)((char*)self + 248));
    }
    return *(vector3*)((char*)self + 264);
}

void FlyAdvance__13CPlayerObjectFR6CActorf(void* self) {
    Input inp;
    if (!inp.IsZero(self)) {
        float yaw = *(float*)((char*)self + 1496);
        vector3 angles = GetAngles(self);
        angles.y = yaw;
        SetRotations__6CActorFRC7radian3(self, (const radian3*)&angles);
    }

    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 5) != 0) {
        vector3* vel = EnsureVel(self);
        float speed = *(float*)((char*)self + 1052);
        float vy;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 1) != 0) {
            vy = speed * lbl_8027A150;
        } else {
            vy = speed;
        }
        vel->y = vy;
    } else if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 6) != 0) {
        vector3* vel = EnsureVel(self);
        float speed = -*(float*)((char*)self + 1052);
        float vy;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 1) != 0) {
            vy = speed * lbl_8027A150;
        } else {
            vy = speed;
        }
        vel->y = vy;
    } else {
        EnsureVel(self)->y = lbl_8027A14C;
    }

    float f1 = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    float f31 = f1 * *(float*)((char*)self + 1056);
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 1) != 0) {
        f31 *= lbl_8027A150;
    }

    EnsureVel(self)->x = lbl_8027A14C;
    EnsureVel(self)->z = lbl_8027A14C;

    vector3 tmp;
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 0) != 0) {
        *(char*)((char*)self + 50) |= 2;
        vector3* rot = (vector3*)((char*)self + 264);
        if (*(int*)((char*)self + 244) != 0) {
            *(int*)((char*)self + 244) = 0;
            CopyVec3(*rot, CallBA((const quaternion*)((char*)self + 248)));
        }
        rot->y = lbl_8027A14C;

        float f0 = *(float*)((char*)self + 1056);
        float f13 = *(float*)((char*)self + 1444) * f0;
        float f12 = *(float*)((char*)self + 1448) * f0;
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 1) != 0) {
            f13 *= lbl_8027A150;
            f12 *= lbl_8027A150;
        }

        void* phys = *(void**)((char*)self + 276);
        vector3* pVel = phys ? (vector3*)((char*)phys + 28) : &m_ZeroVector__6CActor;
        SetVec(&tmp, f13, pVel->y, f12);
        *EnsureVel(self) = tmp;
    } else {
        EnsureVel(self);
        char* pPhys = *(char**)((char*)self + 276);
        vector3* vel = (vector3*)(pPhys + 28);
        vector3 fwd = ForwardInWorld__6CActorCFv(self);
        float x = fwd.x * f31;
        float y = fwd.y * f31;
        float z = fwd.z * f31;
        vector3* pt = &tmp;
        tmp.x = x;
        tmp.y = y;
        tmp.z = z;
        *(float*)(pPhys + 28) += x;
        vel->y += pt->y;
        vel->z += pt->z;
    }

    tmp = *(vector3*)((char*)self + 72);
    SubAssign(tmp, *(vector3*)((char*)self + 196));
    tmp.z = lbl_8027A14C;
    tmp.x = lbl_8027A14C;

    AddFollowAdditionalMovement(GetJinxedCamera__13CPlayerObjectFv(self), &tmp);
    fn_801AC6D0(GetJinxedCamera__13CPlayerObjectFv(self), lbl_8027A154);
}
}
