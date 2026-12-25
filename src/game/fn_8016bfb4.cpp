// Vexx (GJXP51) - Span Area 1: fn_8016bfb4
// Address: 0x8016BFB4 - 0x8016C218 (size 0x264)
// Symbol: JogAdvance__13CPlayerObjectFR6CActorf

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern float lbl_8027A0A4; // 0.0f
extern const float lbl_8027A0A8; // 1.0f
extern const float lbl_8027A0AC; // 2.35619f
extern const float lbl_8027A0B0; // 0.0174533f
extern const float lbl_8027A0B4; // 3.0f

void Fall__13CPlayerObjectFi(void*, int);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void*, int, void*);
float ReduceVelocity__13CPlayerObjectFf(void*, float);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void*);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void*);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void*, float, float);
int DetermineCurrentWalkMode__13CPlayerObjectCFv(void*);

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A0A4) {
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
        if (maxTurn != lbl_8027A0A4) {
            float absDiff = (diff < lbl_8027A0A4) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A0A4) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A0A4;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

void JogAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    char* state = *(char**)(self + 324);
    float progress = state ? *(float*)(state + 16) : lbl_8027A0A4;
    // Keep the threshold load, flag update and next state check in separate groups.
    float threshold = lbl_8027A0A8;
    do {} while (0);
    int ready = progress < threshold ? 0 : 1;
    *(int*)(self + 3924) = ready;

    do {} while (0);
    if (*(int*)(self + 2124) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    if (*(float*)(self + 1436) > lbl_8027A0AC) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, 224);
        return;
    }

    float turnStep = *(float*)(self + 676) * lbl_8027A0B0 * dt;
    applyTurn(self, turnStep);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 1, self + 2368);
    float motion = ReduceVelocity__13CPlayerObjectFf(self, dt);
    float speed = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 2120) = speed;
    float rate = CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    *(float*)(self + 2120) = *(float*)(self + 2120) * rate;
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, motion);

    if (*(float*)(self + 2120) == lbl_8027A0A4 && *(float*)(self + 1428) > lbl_8027A0B4) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, 224);
        return;
    }

    int res = DetermineCurrentWalkMode__13CPlayerObjectCFv(self);
    char* current = *(char**)(self + 324);
    int curState = current ? *(int*)current : 0;
    if (res != curState) {
        typedef void (*Virt)(void*, int);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 608);
        Virt fn = *(Virt*)(vtbl + 612);
        fn(self + adj, res);
    }
}
}
