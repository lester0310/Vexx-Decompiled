// Vexx (GJXP51)
extern "C" {
extern const float lbl_80281EA0;

float MovingSpeed__Q26Bosses5CSumoCFv(char* self) {
    char* target = *(char**)(self + 0x144);
    int type = 0;
    if (target != 0) {
        type = *(int*)target;
    }
    if (type == 5) {
        return lbl_80281EA0;
    }
    return *(float*)(self + 0x59c);
}
}
