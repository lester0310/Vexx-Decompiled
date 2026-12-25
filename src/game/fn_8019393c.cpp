// Vexx (GJXP51) - Span Area 1: fn_8019393c
// Address: 0x8019393C - 0x801939A0 (size 0x64)
// Symbol: RunSetup__13CPlayerObjectFR6CActor (RunSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;

void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void *self);
void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(void *self, int enabled, const void *vector);

void RunSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;

    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
    *(unsigned int *)((char *)self + 0xF54) = 0;
    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    *(unsigned int *)((char *)self + 0xA48) = 1;
    CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(self, 1, (char *)self + 0x940);
}
}
