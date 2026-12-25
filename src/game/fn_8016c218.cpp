// Vexx (GJXP51) - Span Area 1: fn_8016c218
// Address: 0x8016C218 - 0x8016C50C (size 0x2F4)
// Symbol: RunAdvance__13CPlayerObjectFR6CActorf (RunAdvance__13CPlayerObjectFR6CActorf)

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern float lbl_8027A0B8; // 0.0f
extern const float lbl_8027A0BC; // 1.0f
extern const float lbl_8027A0C0; // 2.35619f
extern const float lbl_8027A0C4; // 3.0f
extern const float lbl_8027A0C8; // 0.0174533f
extern const float lbl_8027A0CC; // 0.001f

void Fall__13CPlayerObjectFi(void* actor, int arg1);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* actor);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void* actor, int arg1, void* arg2);
float ReduceVelocity__13CPlayerObjectFf(void* actor, float dt);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* actor);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* actor);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* actor, float dt, float arg2);
int DetermineCurrentWalkMode__13CPlayerObjectCFv(void* actor);

// Shared caller tmp keeps the two-insn then-arm intact across cse/jump passes.
static inline float getSp(char* actor, float& tmp) {
    char* p = *(char**)(actor + 324);
    float sp;
    if (p != 0) {
        tmp = *(float*)(p + 16);
        sp = tmp;
    } else {
        sp = lbl_8027A0B8;
    }
    return sp;
}
static inline void applyTurn(char* self, float turnStep, float turnAngle) {
    float maxTurn = turnStep;
    if (turnAngle != lbl_8027A0B8) {
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, *(quaternion*)(self + 248));
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot.x = *(int*)(self + 264);
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (maxTurn != lbl_8027A0B8) {
            float absDiff = (diff < lbl_8027A0B8) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A0B8) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A0B8;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

void RunAdvance__13CPlayerObjectFR6CActorf(char* actor, float dt) {
    float tmp;
    char* p324 = *(char**)(actor + 324);
    float speed = (p324 != 0) ? *(float*)(p324 + 16) : lbl_8027A0B8;

    float threshold = lbl_8027A0BC;
    do {} while (0);
    int ready = speed < threshold ? 0 : 1;
    *(int*)(actor + 3924) = ready;

    do {} while (0);
    if (*(int*)(actor + 2124) == 0) {
        Fall__13CPlayerObjectFi(actor, 1);
        return;
    }

    if (*(int*)(actor + 2632) == 0) {
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(actor);
    }

    typedef void (*Virt)(void*, int);
    tmp = *(float*)(actor + 1436);
    float turnAngle = tmp;
    if (turnAngle > lbl_8027A0C0) {
        if (*(float*)(actor + 1428) > lbl_8027A0C4) {
            char* vtbl = *(char**)(actor + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(actor + adj, 224);
            return;
        } else {
            char* vtbl = *(char**)(actor + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(actor + adj, 1);
            return;
        }
    } else {
        float turnStep = *(float*)(actor + 676) * lbl_8027A0C8 * dt;
        applyTurn(actor, turnStep, turnAngle);

        if (*(int*)(actor + 2632) == 0) {
            CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(actor, 0, actor + 2368);
        }

        float diffTurn = *(float*)(actor + 1436);
        if (diffTurn < lbl_8027A0B8) diffTurn = -diffTurn;
        if (diffTurn < lbl_8027A0CC || getSp(actor, tmp) > lbl_8027A0BC) {
            *(int*)(actor + 2632) = 0;
        }

        float f31 = ReduceVelocity__13CPlayerObjectFf(actor, dt);
        *(float*)(actor + 2120) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(actor);
        *(float*)(actor + 2120) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(actor);
        AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(actor, dt, f31);

        if (*(float*)(actor + 2120) == lbl_8027A0B8 && *(float*)(actor + 1428) > lbl_8027A0C4) {
            char* vtbl = *(char**)(actor + 608);
            short adj = *(short*)(vtbl + 608);
            Virt fn = *(Virt*)(vtbl + 612);
            fn(actor + adj, 224);
            return;
        } else {
            int state = DetermineCurrentWalkMode__13CPlayerObjectCFv(actor);
            char* p = *(char**)(actor + 324);
            int targetState = (p != 0) ? *(int*)p : 0;
            if (state != targetState) {
                char* vt = *(char**)(actor + 608);
                short adj = *(short*)(vt + 608);
                Virt fn = *(Virt*)(vt + 612);
                fn(actor + adj, state);
            }
            return;
        }
    }
}
}
