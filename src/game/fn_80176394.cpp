// Vexx (GJXP51) - Span Area 1: fn_80176394
// Address: 0x80176394 - 0x801766C0 (size 0x32C)
// Symbol: fn_80176394 (fn_80176394)

struct vector3 {
    float X, Y, Z;
};

struct radian3 {
    float X, Y, Z;
};

struct quaternion {
    float X, Y, Z, W;
};

class CActor {
public:
    void AddPhysics();
    vector3 ForwardInWorld() const;
    void SetRotations(const radian3& rot);
};

struct CSchizoRotation {
    static void BuildAngles(radian3* out, const quaternion& q);
};

extern "C" {
    float x_1oversqrt__Ff(float);
    float x_atan2__Fff(float y, float x);
    int fn_80196A84(void* actor);
    void fn_8019945C(void* actor, const vector3* vel, int arg3, float arg4);

    void fn_80176394(void* self, const vector3* targetPos);
}

extern "C" void fn_80176394(void* self, const vector3* targetPos) {
    char* actor = (char*)self;
    char* p324 = *(char**)(actor + 324);
    int state = (p324 != 0) ? *(int*)p324 : 0;

    if (state == 105 || state == 106) {
        return;
    }

    if (fn_80196A84(actor) != 0) {
        return;
    }

    const vector3* pPos = (const vector3*)(actor + 72);
    vector3 diff;
    diff.X = pPos->X - targetPos->X;
    diff.Y = pPos->Y - targetPos->Y;
    diff.Z = pPos->Z - targetPos->Z;

    float lenSq = diff.X * diff.X + diff.Y * diff.Y + diff.Z * diff.Z;
    if (lenSq > 1.0e-07f) {
        float inv = x_1oversqrt__Ff(lenSq);
        diff.X *= inv;
        diff.Y *= inv;
        diff.Z *= inv;
    } else {
        vector3 scaled;
        scaled.X = diff.X * 1.0e+06f;
        scaled.Y = diff.Y * 1.0e+06f;
        scaled.Z = diff.Z * 1.0e+06f;
        float sLenSq = scaled.X * scaled.X + scaled.Y * scaled.Y + scaled.Z * scaled.Z;
        if (sLenSq > 1.0e-07f) {
            float inv = x_1oversqrt__Ff(sLenSq);
            diff.X = scaled.X * inv;
            diff.Y = scaled.Y * inv;
            diff.Z = scaled.Z * inv;
        }
    }

    vector3 fwd = ((CActor*)actor)->ForwardInWorld();
    float dot = diff.X * fwd.X + diff.Y * fwd.Y + diff.Z * fwd.Z;

    char* physics = *(char**)(actor + 276);
    if (physics == 0) {
        ((CActor*)actor)->AddPhysics();
        physics = *(char**)(actor + 276);
    }

    *(float*)(physics + 28) = 0.0f;
    *(float*)(physics + 32) = 0.0f;
    *(float*)(physics + 36) = 0.0f;

    vector3 impulse;
    float impulseScale = *(float*)(actor + 1104);
    impulse.X = diff.X * impulseScale;
    impulse.Y = diff.Y * impulseScale;
    impulse.Z = diff.Z * impulseScale;

    int nextState;
    radian3 rot;
    if (dot > 0.0f) {
        if (*(int*)(actor + 244) != 0) {
            CSchizoRotation::BuildAngles(&rot, *(const quaternion*)(actor + 248));
        } else {
            rot = *(radian3*)(actor + 264);
        }
        rot.Y = x_atan2__Fff(diff.X, diff.Z) + 3.1415927f;
        ((CActor*)actor)->SetRotations(rot);
        nextState = 105;
    } else {
        if (*(int*)(actor + 244) != 0) {
            CSchizoRotation::BuildAngles(&rot, *(const quaternion*)(actor + 248));
        } else {
            rot = *(radian3*)(actor + 264);
        }
        rot.Y = x_atan2__Fff(diff.X, diff.Z);
        ((CActor*)actor)->SetRotations(rot);
        nextState = 106;
    }

    fn_8019945C(actor, &impulse, 1, *(float*)(actor + 1108));

    *(int*)(actor + 2704) = 0;
    *(float*)(actor + 2708) = 0.5f;

    char* r9 = *(char**)(actor + 608);
    short offset = *(short*)(r9 + 608);
    typedef void (*Func)(void*, int);
    Func fn = *(Func*)(r9 + 612);
    fn(actor + offset, nextState);
}
