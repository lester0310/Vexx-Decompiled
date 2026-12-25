// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CF10;
extern const float lbl_8027CF14;

void PauseDrowningTimer__13CPlayerObjectFi(char* self, int flag) {
    if (flag) {
        *(float*)(self + 0x82c) = lbl_8027CF10;
        return;
    }
    *(float*)(self + 0x82c) = lbl_8027CF14;
}
}
