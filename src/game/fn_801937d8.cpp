// Vexx (GJXP51) - Span Area 1: fn_801937d8
// Address: 0x801937D8 - 0x8019381C (size 0x44)
// Symbol: IdleExit__13CPlayerObjectFR6CActor (IdleExit__13CPlayerObjectFR6CActor)



extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void IdleExit__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
    *(unsigned int *)((char *)self + 0xF54) = 1;
}
}
