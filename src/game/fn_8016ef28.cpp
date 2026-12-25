// Vexx (GJXP51) - Span Area 1: fn_8016ef28
// Address: 0x8016EF28 - 0x8016F20C (size 0x2E4)
// Symbol: DashUppercutAdvance__13CPlayerObjectFR6CActorf (DashUppercutAdvance__13CPlayerObjectFR6CActorf)

struct vector3 {
    float X, Y, Z;
};

class CActor {
public:
    static vector3 m_ZeroVector;
    void AddPhysics();
    vector3 ForwardInWorld() const;
};

extern "C" {
    float x_sqrt__Ff(float);
    void ActivateAutoTargetSystem__13CPlayerObjectFv(void* actor);
    void Fall__13CPlayerObjectFi(void* actor, int arg1);

    void DashUppercutAdvance__13CPlayerObjectFR6CActorf(void* self);
}

static inline void SetVel(char* actor, const vector3& v) {
    if (*(char**)(actor + 276) == 0) {
        ((CActor*)actor)->AddPhysics();
    }
    *(vector3*)(*(char**)(actor + 276) + 28) = v;
}

static inline float Length(const vector3& v) {
    return x_sqrt__Ff(v.X * v.X + v.Y * v.Y + v.Z * v.Z);
}

static inline float Clamp(float v, float lo, float hi) {
    return (v <= lo) ? lo : ((v >= hi) ? hi : v);
}

extern "C" void DashUppercutAdvance__13CPlayerObjectFR6CActorf(void* self) {
    char* actor = (char*)self;
    char* physics = *(char**)(actor + 276);
    const vector3* pVel = (physics != 0) ? (const vector3*)(physics + 28) : &CActor::m_ZeroVector;
    vector3 vel = *pVel;
    vel.Y = 0.0f;

    char* ptr324 = *(char**)(actor + 324);
    float speed = (ptr324 != 0) ? *(float*)(ptr324 + 16) : 0.0f;

    if (speed > *(float*)(actor + 832)) {
        if (*(float*)(actor + 3464) == -1.0f) {
            *(float*)(actor + 3464) = Length(vel);
        }

        char* p324 = *(char**)(actor + 324);
        float s = (p324 != 0) ? *(float*)(p324 + 16) : 0.0f;
        float t = (s - *(float*)(actor + 832)) / *(float*)(actor + 836);
        float c = Clamp(t, 0.0f, 1.0f);
        float factor = 1.0f - c;
        float mag = *(float*)(actor + 3464) * (factor * factor);

        vector3 fwd = ((CActor*)actor)->ForwardInWorld();
        float scale = Length(fwd);
        if (scale > 0.0f) {
            scale = mag / scale;
        } else {
            scale = 0.0f;
        }
        fwd.X *= scale;
        fwd.Y *= scale;
        fwd.Z *= scale;

        SetVel(actor, fwd);
    } else {
        char* p324 = *(char**)(actor + 324);
        float s = (p324 != 0) ? *(float*)(p324 + 16) : 0.0f;
        float ratio = s / *(float*)(actor + 832);
        float mag = *(float*)(actor + 3460) + (ratio * ratio) * (*(float*)(actor + 828) - *(float*)(actor + 3460));

        vector3 fwd = ((CActor*)actor)->ForwardInWorld();
        float fwdLen = Length(fwd);
        float scale = (fwdLen > 0.0f) ? (mag / fwdLen) : 0.0f;
        fwd.X *= scale;
        fwd.Y *= scale;
        fwd.Z *= scale;

        SetVel(actor, fwd);
        *(float*)(actor + 3464) = -1.0f;
    }

    if (*(int*)(actor + 2612) != 0) {
        ActivateAutoTargetSystem__13CPlayerObjectFv(actor);
        Fall__13CPlayerObjectFi(actor, 1);
    }
}
