extern "C" {
extern float lbl_8027A084;       // 0.0f
extern const float lbl_8027A088; // 1.0f
extern const float lbl_8027A08C; // deg2rad
extern const float lbl_8027A090; // 3.0f

void Fall__13CPlayerObjectFi(void* self, int flag);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void fn_801934FC(void* self, float angle);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void* self, int a, void* b);
float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float arg);
int DetermineCurrentWalkMode__13CPlayerObjectCFv(void* self);

void SneakAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    char* mode = *(char**)(self + 0x144);
    float modeTime = (mode != 0) ? *(float*)(mode + 0x10) : lbl_8027A084;
    *(int*)(self + 0xF54) = (modeTime < lbl_8027A088) ? 0 : 1;
    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    fn_801934FC(self, (*(float*)(self + 0x2A4) * lbl_8027A08C) * dt);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, self + 0x940);
    float f31 = ReduceVelocity__13CPlayerObjectFf(self, dt);
    *(float*)(self + 0x848) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 0x848) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, f31);

    typedef void (*VFn)(void*, int);
    if (*(float*)(self + 0x848) == lbl_8027A084 && *(float*)(self + 0x594) > lbl_8027A090) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 224);
    } else {
        int nextMode = DetermineCurrentWalkMode__13CPlayerObjectCFv(self);
        int* pMode = *(int**)(self + 0x144);
        int curMode = pMode ? *pMode : 0;
        if (nextMode != curMode) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), nextMode);
        }
    }
}
}