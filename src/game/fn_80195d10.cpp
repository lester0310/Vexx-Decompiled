// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CDD0;
void fn_80196F8C(void*, int, float, float);

void fn_80195D10(char* self) {
    *(float*)(self + 0x59c) = lbl_8027CDD0;
    fn_80196F8C(self, 0, lbl_802A7A3C, lbl_802A7A3C);
}
}
