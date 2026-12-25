// Vexx (GJXP51)
extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CDD0;
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void InhibitorShakeExit__13CPlayerObjectFR6CActor(char* self) {
    *(float*)(self + 0x59c) = lbl_8027CDD0;
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
