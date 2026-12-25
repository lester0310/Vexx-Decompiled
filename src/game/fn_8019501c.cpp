// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void CrouchedSkidExit__13CPlayerObjectFR6CActor(char* self) {
    *(int*)(self + 0xB0C) = 0;
    SetStepping__13CPlayerObjectFiff(self, 0, lbl_802A7A3C, lbl_802A7A3C);
}
}
