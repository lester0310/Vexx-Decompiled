extern "C" {
extern const float lbl_8027A094; // 0.0f
extern const float lbl_8027A098; // 1.0f
extern const float lbl_8027A09C; // 0.0174533f
extern const float lbl_8027A0A0; // 3.0f

void Fall__13CPlayerObjectFi(void* self, int flag);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void fn_801934FC(void* self, float angle);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void* self, int flag, void* arg);
float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float arg);
int DetermineCurrentWalkMode__13CPlayerObjectCFv(void* self);

void WalkAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    char* mode = *(char**)(self + 0x144);
    float modeTime = (mode != 0) ? *(float*)(mode + 0x10) : lbl_8027A094;
    *(int*)(self + 0xF54) = (modeTime < lbl_8027A098) ? 0 : 1;

    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    fn_801934FC(self, (*(float*)(self + 0x2A4) * lbl_8027A09C) * dt);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, self + 0x940);

    float f31 = ReduceVelocity__13CPlayerObjectFf(self, dt);
    *(float*)(self + 0x848) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 0x848) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, f31);

    typedef void (*VFn)(void*, int);
    if (*(float*)(self + 0x848) == lbl_8027A094 && *(float*)(self + 0x594) > lbl_8027A0A0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 224);
        return;
    }

    int nextState = DetermineCurrentWalkMode__13CPlayerObjectCFv(self);
    int* pMode = *(int**)(self + 0x144);
    int curState = (pMode != 0) ? *pMode : 0;
    if (nextState != curState) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), nextState);
    }
}
}