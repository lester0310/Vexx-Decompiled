// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void fn_80196F8C(void* self, int flag, float a, float b);

void fn_8019501C(char* self) {
    *(int*)(self + 0xB0C) = 0;
    fn_80196F8C(self, 0, lbl_802A7A3C, lbl_802A7A3C);
}
}
