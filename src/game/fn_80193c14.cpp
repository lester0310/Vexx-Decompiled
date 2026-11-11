// Vexx (GJXP51) - Span Area 1: fn_80193c14
// Address: 0x80193C14 - 0x80193C78 (size 0x64)
// Symbol: fn_80193C14 (fn_80193C14)

extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CCF8;
extern const float lbl_8027CCFC;

void fn_80196F8C(void *self, int enabled, float first, float second);
void *fn_80197AB0(void *self);
void fn_801AB574(void *camera);
float x_ModAngle2__Ff(float angle);

void fn_80193C14(void *self) {
    float value = lbl_802A7A3C;
    void *camera;

    fn_80196F8C(self, 0, value, value);
    camera = fn_80197AB0(self);
    fn_801AB574(camera);
    *(float *)((char *)self + 0x59C) = lbl_8027CCF8;
    *(float *)((char *)self + 0xE30) = x_ModAngle2__Ff(lbl_8027CCFC);
}
}
