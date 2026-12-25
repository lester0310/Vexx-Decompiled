class CActor {
public:
    void SetAnimationMultiplier(float mult, int flag);
};

extern "C" {
extern const float lbl_8027A340; // 0.0174533f (deg2rad)
extern const float lbl_8027A344; // 1.0f

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void fn_801934FC(void* self, float angle);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void* self, int a, void* b);
float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float arg);
void Fall__13CPlayerObjectFi(void* self, int flag);
void SetCarriedActorPositionRotation__13CPlayerObjectFv(void* self);

void WalkCarryingActorAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    typedef void (*VFn)(void*, int);
    if (*(void**)(self + 0xD30) == 0) {
        *(unsigned int*)(self + 0x44) &= ~0x01000000U;
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    fn_801934FC(self, (*(float*)(self + 0x2A4) * lbl_8027A340) * dt);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, self + 0x940);
    float f31 = ReduceVelocity__13CPlayerObjectFf(self, dt);
    *(float*)(self + 0x848) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 0x848) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, f31);

    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 0);
        return;
    }

    float speed = *(float*)(self + 0x848);
    float minSpeed = *(float*)(self + 0x458);
    if (speed < minSpeed) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 8);
        return;
    }

    float ratio = (speed - minSpeed) / (*(float*)(self + 0x45C) - minSpeed);
    float mult = (ratio <= lbl_8027A344) ? ratio : lbl_8027A344;
    ((CActor*)self)->SetAnimationMultiplier(mult, 1);
    SetCarriedActorPositionRotation__13CPlayerObjectFv(self);
}
}
