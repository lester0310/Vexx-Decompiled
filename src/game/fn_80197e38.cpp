// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CF00;
void StartCrushResponse__13CPlayerObjectFP6CActor(void*);

void HandleBeingCrushed__13CPlayerObjectFP6CActor(char* self) {
    if (!(*(float*)(self + 0xd8c) <= lbl_8027CF00)) {
        return;
    }
    StartCrushResponse__13CPlayerObjectFP6CActor(self);
}
}
