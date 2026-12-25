// MATCHING

class CActor {
public:
    void SetAnimationMultiplier(float, int);
};

extern "C" {
extern const float lbl_8027A0D0;
extern const float lbl_8027A0D4;
extern const float lbl_8027A0D8;

void fn_8017A820(void*, int);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
void fn_801934FC(void*, float);
void fn_8016A2E8(void*, int, void*);
float ReduceVelocity__13CPlayerObjectFf(void*, float);
float fn_8016B604(void*);
float fn_8017F8D8(void*);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void*, float, float);

void fn_8016C50C(char* self, float dt) {
    float stack_pad[4];
    (void)stack_pad;

    if (*(int*)(self + 0x84C) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    fn_801934FC(self, *(float*)(self + 0x2A4) * lbl_8027A0D0 * dt);
    fn_8016A2E8(self, 0, self + 0x940);
    float f31 = ReduceVelocity__13CPlayerObjectFf(self, dt);
    float f1 = fn_8016B604(self);
    *(float*)(self + 0x848) = f1;
    float mult = fn_8017F8D8(self);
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
