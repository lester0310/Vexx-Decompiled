// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void fn_80194348(char* self) {
    SetStepping__13CPlayerObjectFiff(self, 1, lbl_802A7A3C, lbl_802A7A3C);
    *(int*)(self + 0x574) = 0;
}
}
