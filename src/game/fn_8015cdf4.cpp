// Vexx (GJXP51)
extern "C" {
extern const float lbl_802754C8;
extern const float lbl_802754CC;

void fn_8015CDF4(char* self, int flag) {
    *(int*)(self + 0x88) = 0;
    *(float*)(self + 0x84) = lbl_802754C8;
    if (flag == 0) {
        return;
    }
    *(int*)(self + 0x74) = 0;
    float f = lbl_802754CC;
    *(float*)(self + 0x78) = f;
    *(float*)(self + 0x70) = f;
}
}
