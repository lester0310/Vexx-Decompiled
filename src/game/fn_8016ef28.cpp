// Vexx (GJXP51) - Span Area 1: fn_8016ef28
// Address: 0x8016EF28 - 0x8016F20C (size 0x2E4)
// Symbol: fn_8016EF28 (fn_8016EF28)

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
    void fn_8017E934(void* actor);
    void fn_8017A820(void* actor, int arg1);

    void fn_8016EF28(void* self);
}

extern "C" void fn_8016EF28(void* self) {
    char* actor = (char*)self;
    char* physics = *(char**)(actor + 276);
    const vector3* pVel = (physics != 0) ? (const vector3*)(physics + 28) : &CActor::m_ZeroVector;
    vector3 vel = *pVel;

    char* ptr324 = *(char**)(actor + 324);
    float speed = (ptr324 != 0) ? *(float*)(ptr324 + 16) : 0.0f;
    float thresh = *(float*)(actor + 832);

    if (speed > thresh) {
        if (*(float*)(actor + 3464) == -1.0f) {
            *(float*)(actor + 3464) = x_sqrt__Ff(vel.X * vel.X + vel.Y * vel.Y + vel.Z * vel.Z);
        }

        char* p324 = *(char**)(actor + 324);
        float s = (p324 != 0) ? *(float*)(p324 + 16) : 0.0f;
        float t = (s - thresh) / *(float*)(actor + 836);
        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > 1.0f) {
            t = 1.0f;
        }

        float factor = 1.0f - t;
        float mag = *(float*)(actor + 3464) * (factor * factor);

        vector3 fwd = ((CActor*)actor)->ForwardInWorld();
        float fwdLen = x_sqrt__Ff(fwd.X * fwd.X + fwd.Y * fwd.Y + fwd.Z * fwd.Z);
        float scale = (fwdLen > 0.0f) ? (mag / fwdLen) : 0.0f;
        fwd.X *= scale;
        fwd.Y *= scale;
        fwd.Z *= scale;

        if (*(char**)(actor + 276) == 0) {
            ((CActor*)actor)->AddPhysics();
        }
        physics = *(char**)(actor + 276);
        *(vector3*)(physics + 28) = fwd;
    } else {
        char* p324 = *(char**)(actor + 324);
        float s = (p324 != 0) ? *(float*)(p324 + 16) : 0.0f;
        float ratio = s / thresh;
        float mag = *(float*)(actor + 3460) + (ratio * ratio) * (*(float*)(actor + 828) - *(float*)(actor + 3460));

        vector3 fwd = ((CActor*)actor)->ForwardInWorld();
        float fwdLen = x_sqrt__Ff(fwd.X * fwd.X + fwd.Y * fwd.Y + fwd.Z * fwd.Z);
        float scale = (fwdLen > 0.0f) ? (mag / fwdLen) : 0.0f;
        fwd.X *= scale;
        fwd.Y *= scale;
        fwd.Z *= scale;

        if (*(char**)(actor + 276) == 0) {
            ((CActor*)actor)->AddPhysics();
        }
        physics = *(char**)(actor + 276);
        *(vector3*)(physics + 28) = fwd;
        *(float*)(actor + 3464) = -1.0f;
    }

    if (*(int*)(actor + 2612) != 0) {
        fn_8017E934(actor);
        fn_8017A820(actor, 1);
    }
}
