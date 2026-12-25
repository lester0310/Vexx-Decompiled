// MATCHING

class CActor {
public:
    void SetAnimationMultiplier(float, int);
};

extern "C" {
extern const float lbl_8027A0D0;
extern const float lbl_8027A0D4;
extern const float lbl_8027A0D8;

void Fall__13CPlayerObjectFi(void*, int);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void fn_801934FC(void*, float);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void*, int, void*);
float ReduceVelocity__13CPlayerObjectFf(void*, float);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void*);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void*);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void*, float, float);

void StoneRunAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    float stack_pad[4];
    (void)stack_pad;

    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    fn_801934FC(self, *(float*)(self + 0x2A4) * lbl_8027A0D0 * dt);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 0, self + 0x940);
    float f31 = ReduceVelocity__13CPlayerObjectFf(self, dt);
    float f1 = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 0x848) = f1;
    float mult = CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    *(float*)(self + 0x848) = *(float*)(self + 0x848) * mult;
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, f31);

    float f10 = *(float*)(self + 0x848);
    float f13 = *(float*)(self + 0x2A0);
    if (f10 <= f13) {
        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*VFunc)(void*, int);
        VFunc vfunc = *(VFunc*)(vtable + 0x264);
        vfunc(self + offset, 4);
        return;
    }

    float f0 = *(float*)(self + 0x29C);
    float animMult = (f10 - f0) / (f13 - f0) + lbl_8027A0D4;
    animMult = (animMult <= lbl_8027A0D8) ? animMult : lbl_8027A0D8;
    ((CActor*)self)->SetAnimationMultiplier(animMult, 1);
}
}
