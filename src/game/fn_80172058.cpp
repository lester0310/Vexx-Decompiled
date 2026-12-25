// Vexx (GJXP51) - Span Area 1: IdleCarryingActorAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80172058 - 0x80172190 (size 0x138)

extern "C" {
extern const float lbl_8027A33C;

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void fn_801934FC(void* self, float value);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void* self, int a, void* b);
float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float a);
void Fall__13CPlayerObjectFi(void* self, int a);
void SetCarriedActorPositionRotation__13CPlayerObjectFv(void* self);

void IdleCarryingActorAdvance__13CPlayerObjectFR6CActorf(void* self, float dt) {
    // Unused 16-byte local: forces the retail 0x30 frame (stfd f30/f31 + r31).
    float stack_pad[4];
    (void)stack_pad;

    char* s = (char*)self;
    if (*(int*)(s + 0xd30) == 0) {
        *(unsigned*)(s + 0x44) &= ~0x01000000u;
        void* vt = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
            s + *(short*)((char*)vt + 0x260), 1);
        return;
    }

    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(s);
    fn_801934FC(s, *(float*)(s + 0x2a4) * lbl_8027A33C * dt);
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(s, 0, s + 0x940);
    float a = ReduceVelocity__13CPlayerObjectFf(s, dt);
    *(float*)(s + 0x848) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(s);
    *(float*)(s + 0x848) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(s);
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(s, dt, a);
    if (*(float*)(s + 0x848) > *(float*)(s + 0x458)) {
        void* vt = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
            s + *(short*)((char*)vt + 0x260), 9);
    }
    if (*(int*)(s + 0x84c) == 0) {
        Fall__13CPlayerObjectFi(s, 0);
    } else {
        SetCarriedActorPositionRotation__13CPlayerObjectFv(s);
    }
}
}
