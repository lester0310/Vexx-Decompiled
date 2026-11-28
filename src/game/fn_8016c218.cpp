// Vexx (GJXP51) - Span Area 1: fn_8016c218
// Address: 0x8016C218 - 0x8016C50C (size 0x2F4)
// Symbol: fn_8016C218 (fn_8016C218)

struct radian3 {
    float X, Y, Z;
};

struct quaternion {
    float X, Y, Z, W;
};

class CActor {
public:
    void SetRotations(const radian3& rot);
};

struct CSchizoRotation {
    static void BuildAngles(radian3* out, const quaternion& q);
};

extern "C" {
    float x_ModAngle2__Ff(float);
    void fn_8017A820(void* actor, int arg1);
    void fn_8016A638(void* actor);
    void fn_8016A2E8(void* actor, int arg1, void* arg2);
    float fn_8016A064(void* actor, float dt);
    float fn_8016B604(void* actor);
    float fn_8017F8D8(void* actor);
    void fn_80169CA0(void* actor, float dt, float arg2);
    int fn_801970A8(void* actor);

    void fn_8016C218(void* self, float dt);
}

extern "C" void fn_8016C218(void* self, float dt) {
    char* actor = (char*)self;
    char* p324 = *(char**)(actor + 324);
    float speed = (p324 != 0) ? *(float*)(p324 + 16) : 0.0f;

    *(int*)(actor + 3924) = (speed >= 1.0f) ? 1 : 0;

    if (*(int*)(actor + 2124) == 0) {
        fn_8017A820(actor, 1);
        return;
    }

    if (*(int*)(actor + 2632) == 0) {
        fn_8016A638(actor);
    }

    float turnAngle = *(float*)(actor + 1436);
    if (turnAngle > 2.35619f && *(float*)(actor + 1428) > 3.0f) {
        char* r9 = *(char**)(actor + 608);
        short offset = *(short*)(r9 + 608);
        typedef void (*Func)(void*, int);
        Func fn = *(Func*)(r9 + 612);
        fn(actor + offset, 1);
        return;
    }

    float step = *(float*)(actor + 676) * 0.0174533f * dt;
    if (turnAngle != 0.0f) {
        radian3 rot;
        if (*(int*)(actor + 244) != 0) {
            CSchizoRotation::BuildAngles(&rot, *(const quaternion*)(actor + 248));
        } else {
            rot = *(radian3*)(actor + 264);
        }

        turnAngle = x_ModAngle2__Ff(*(float*)(actor + 1436));
        *(float*)(actor + 1436) = turnAngle;

        if (step != 0.0f) {
            float absTurn = (turnAngle >= 0.0f) ? turnAngle : -turnAngle;
            if (absTurn > step) {
                float s = (turnAngle >= 0.0f) ? step : -step;
                *(float*)(actor + 1436) = turnAngle - s;
                rot.Y += s;
            } else {
                rot.Y += turnAngle;
                *(float*)(actor + 1436) = 0.0f;
            }
        } else {
            rot.Y += turnAngle;
        }

        ((CActor*)actor)->SetRotations(rot);
    }

    if (*(int*)(actor + 2632) == 0) {
        fn_8016A2E8(actor, 0, actor + 2368);
    }

    float diffTurn = *(float*)(actor + 1436);
    if (diffTurn < 0.0f) diffTurn = -diffTurn;
    if (diffTurn < 0.001f) {
        char* p = *(char**)(actor + 324);
        float sp = (p != 0) ? *(float*)(p + 16) : 0.0f;
        if (sp <= 1.0f) {
            *(int*)(actor + 2632) = 0;
        }
    }

    float f31 = fn_8016A064(actor, dt);
    float val2120 = fn_8016B604(actor);
    *(float*)(actor + 2120) = val2120;
    float mult = fn_8017F8D8(actor);
    *(float*)(actor + 2120) = val2120 * mult;
    fn_80169CA0(actor, dt, f31);

    if (*(float*)(actor + 2120) == 0.0f && *(float*)(actor + 1428) > 3.0f) {
        char* r9 = *(char**)(actor + 608);
        short offset = *(short*)(r9 + 608);
        typedef void (*Func)(void*, int);
        Func fn = *(Func*)(r9 + 612);
        fn(actor + offset, 224);
    } else {
        int state = fn_801970A8(actor);
        char* p = *(char**)(actor + 324);
        int targetState = (p != 0) ? *(int*)p : 0;
        if (state != targetState) {
            char* r9 = *(char**)(actor + 608);
            short offset = *(short*)(r9 + 608);
            typedef void (*Func)(void*, int);
            Func fn = *(Func*)(r9 + 612);
            fn(actor + offset, state);
        }
    }
}
