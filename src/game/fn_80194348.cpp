// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void fn_80196F8C(void*, int, float, float);

void fn_80194348(char* self) {
    fn_80196F8C(self, 1, lbl_802A7A3C, lbl_802A7A3C);
    *(int*)(self + 0x574) = 0;
}
}
