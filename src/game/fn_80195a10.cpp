// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void fn_80196F8C(void*, int, float, float);

void fn_80195A10(char* self) {
    fn_80196F8C(self, 0, lbl_802A7A3C, lbl_802A7A3C);
    *(int*)(self + 0xf54) = 1;
}
}
