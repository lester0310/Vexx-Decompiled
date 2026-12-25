// Vexx (GJXP51) - Span Area 1: fn_801938dc
// Address: 0x801938DC - 0x8019390C (size 0x30)
// Symbol: JogSetup__13CPlayerObjectFR6CActor (JogSetup__13CPlayerObjectFR6CActor)



extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void JogSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
