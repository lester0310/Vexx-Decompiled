// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CF38;

int TestForJoystickDirectionSnap__13CPlayerObjectCFv(char* self) {
    float* v1 = (float*)(self + 0x5c0);
    float* v2 = (float*)(self + 0x5cc);
    float dot = v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2];
    int res = 0;
    if (dot < lbl_8027CF38) {
        res = 1;
    }
    return res;
}
}
