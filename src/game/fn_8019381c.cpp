// Vexx (GJXP51) - Span Area 1: fn_8019381c
// Address: 0x8019381C - 0x8019384C (size 0x30)
// Symbol: SneakSetup__13CPlayerObjectFR6CActor (SneakSetup__13CPlayerObjectFR6CActor)



extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void SneakSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
