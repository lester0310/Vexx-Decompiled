// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void CrouchedSkidSetup__13CPlayerObjectFR6CActor(char* self) {
    *(int*)(self + 0xA70) = 2;
    SetStepping__13CPlayerObjectFiff(self, 1, lbl_802A7A3C, lbl_802A7A3C);
}
}
