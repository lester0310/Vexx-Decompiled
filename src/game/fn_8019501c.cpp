// Vexx (GJXP51)
extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void CrouchedSkidExit__13CPlayerObjectFR6CActor(char* self) {
    *(int*)(self + 0xB0C) = 0;
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
