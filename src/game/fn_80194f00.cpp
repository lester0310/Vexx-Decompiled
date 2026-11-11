// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void fn_80196F8C(void* self, int flag, float a, float b);

void fn_80194F00(char* self) {
    *(int*)(self + 0xA70) = 2;
    fn_80196F8C(self, 1, lbl_802A7A3C, lbl_802A7A3C);
}
}
