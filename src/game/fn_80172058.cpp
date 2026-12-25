// Vexx (GJXP51) - Span Area 1: fn_80172058
// Address: 0x80172058 - 0x80172190 (size 0x138)

extern "C" {
extern const float lbl_8027A33C;

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void fn_801934FC(void* self, float value);
void fn_8016A2E8(void* self, int a, void* b);
float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
float fn_8016B604(void* self);
float fn_8017F8D8(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float a);
void fn_8017A820(void* self, int a);
void SetCarriedActorPositionRotation__13CPlayerObjectFv(void* self);

void fn_80172058(void* self, float dt) {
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
    fn_8016A2E8(s, 0, s + 0x940);
    float a = ReduceVelocity__13CPlayerObjectFf(s, dt);
    *(float*)(s + 0x848) = fn_8016B604(s);
    *(float*)(s + 0x848) *= fn_8017F8D8(s);
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(s, dt, a);
    if (*(float*)(s + 0x848) > *(float*)(s + 0x458)) {
        void* vt = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
            s + *(short*)((char*)vt + 0x260), 9);
    }
    if (*(int*)(s + 0x84c) == 0) {
        fn_8017A820(s, 0);
    } else {
        SetCarriedActorPositionRotation__13CPlayerObjectFv(s);
    }
}
}
