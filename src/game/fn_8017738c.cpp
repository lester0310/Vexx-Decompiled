// Vexx (GJXP51) - Span Area 1: fn_8017738c
// Address: 0x8017738C - 0x80177690 (size 0x304)
// Symbol: fn_8017738C (fn_8017738C)

struct vector3 {
    float X, Y, Z;
};

class CActor {
public:
    static vector3 m_ZeroVector;
};

extern "C" {
    float x_sqrt__Ff(float);
    int fn_801982B8(void* actor);
    void fn_80197A34(void* actor);
    void fn_80184624(void* actor);

    int fn_8017738C(void* self);
}

extern "C" int fn_8017738C(void* self) {
    char* actor = (char*)self;
    int changed = 0;
    char* p324 = *(char**)(actor + 324);
    int oldState = (p324 != 0) ? *(int*)p324 : 0;

    if ((*(int*)(actor + 2652) & 0x80) == 0) {
        char* newP = *(char**)(actor + 324);
        int newState = (newP != 0) ? *(int*)newP : 0;
        if (newState != oldState) {
            changed = 1;
        }
        return changed;
    }

    int state = oldState;
    float speed = (p324 != 0) ? *(float*)(p324 + 16) : 0.0f;

    typedef void (*Func)(void*, int);
    char* r9 = *(char**)(actor + 608);
    short offset = *(short*)(r9 + 608);
    Func fn = *(Func*)(r9 + 612);

    if (state >= 1 && state <= 3) {
        fn(actor + offset, 24);
    } else if ((state >= 4 && state <= 5) || state == 36) {
        fn(actor + offset, 25);
    } else if (state == 37) {
        if (speed >= 0.3f) {
            if (fn_801982B8(actor)) {
                fn(actor + offset, 56);
            }
        }
    } else if (state == 28 || state == 29) {
        if (*(int*)(actor + 2220) != 2) {
            if (speed <= *(float*)(actor + 728)) {
                int nextState = 85;
                char* physics = *(char**)(actor + 276);
                const vector3* pVel = (physics != 0) ? (const vector3*)(physics + 28) : &CActor::m_ZeroVector;
                vector3 vel = *pVel;
                vel.Y = 0.0f;
                bool hasAngle = (*(float*)(actor + 1444) != 0.0f) || (*(float*)(actor + 1448) != 0.0f);
                if (!hasAngle) {
                    float len = x_sqrt__Ff(vel.X * vel.X + vel.Y * vel.Y + vel.Z * vel.Z);
                    if (len > 1.0f) {
                        nextState = 37;
                    }
                }
                fn(actor + offset, nextState);
            } else {
                if (fn_801982B8(actor)) {
                    fn(actor + offset, 56);
                }
            }
        }
    } else if (state == 48 || state == 30 || (state >= 33 && state <= 35) || state == 56 || state == 70 || state == 92) {
        if (fn_801982B8(actor)) {
            fn_80197A34(actor);
            fn(actor + offset, 56);
        }
    } else if (state == 91) {
        if (speed > *(float*)(actor + 884)) {
            if (fn_801982B8(actor)) {
                fn(actor + offset, 56);
            }
        }
    } else if (state == 63 || state == 64) {
        fn_80184624(actor);
    } else if (state == 81 || state == 79 || (state >= 83 && state <= 84) || (state >= 230 && state <= 234)) {
        if (fn_801982B8(actor)) {
            fn(actor + offset, 56);
        }
    }

    char* newP = *(char**)(actor + 324);
    int newState = (newP != 0) ? *(int*)newP : 0;
    if (newState != oldState) {
        changed = 1;
    }
    return changed;
}
