// Vexx (GJXP51) - Span Area 1: fn_8016e808
// Address: 0x8016E808 - 0x8016EAC8 (size 0x2C0)
// Symbol: PunchAttackSetup__13CPlayerObjectFR6CActor (PunchAttackSetup__13CPlayerObjectFR6CActor)

struct TurnHelper {
    int flag;
    float delta;
    bool IsNonZero() const { return flag != 0; }
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
    extern const float lbl_8027A1A0; // 0.0f
    extern const float lbl_8027A1A4; // 0.017453292f
    extern const float fPLAYER_MAX_STEP_HEIGHT; // 0.36f

    void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void*, int);
    void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
    float x_ModAngle2__Ff(float);
    void SetRotations__6CActorFRC7radian3(void*, const radian3&);
    void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
    void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
}

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A1A0) {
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
        if (maxTurn != lbl_8027A1A0) {
            float absDiff = (diff < lbl_8027A1A0) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A1A0) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A1A0;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

extern "C" void PunchAttackSetup__13CPlayerObjectFR6CActor(char* self) {
    int* pState = *(int**)(self + 324);
    int state = pState ? *pState : 0;

    switch (state) {
        case 57:
        default:
            StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 1);
            *(int*)(self + 1380) = 0;
            break;
        case 58:
            StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 2);
            *(int*)(self + 1384) = 0;
            break;
        case 59:
            StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 3);
            *(int*)(self + 1388) = 0;
            break;
        case 60:
        case 213:
            StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 10);
            break;
    }

    TurnHelper* th = (TurnHelper*)(self + 2856);
    if (th->IsNonZero()) {
        *(float*)(self + 1436) += th->delta;
        applyTurn(self, lbl_8027A1A0);
    } else {
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
        float maxStep = *(float*)(self + 860) * lbl_8027A1A4;
        applyTurn(self, maxStep);
    }

    *(float*)(self + 1436) = lbl_8027A1A0;
    SetStepping__13CPlayerObjectFiff(self, 1, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
