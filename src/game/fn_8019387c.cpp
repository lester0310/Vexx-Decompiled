// Vexx (GJXP51) - Span Area 1: fn_8019387c
// Address: 0x8019387C - 0x801938AC (size 0x30)
// Symbol: WalkSetup__13CPlayerObjectFR6CActor (WalkSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void WalkSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
