// Vexx (GJXP51) - Span Area 1: fn_80193c78
// Address: 0x80193C78 - 0x80193CC4 (size 0x4C)
// Symbol: fn_80193C78 (fn_80193C78)

extern "C" {
extern const float lbl_8027CD00;
extern const float lbl_8027CD04;

void *fn_80197AB0(void *self);
void fn_801AB574(void *camera);
float x_ModAngle2__Ff(float angle);

void fn_80193C78(void *self) {
    void *camera = fn_80197AB0(self);

    fn_801AB574(camera);
    *(float *)((char *)self + 0x59C) = lbl_8027CD00;
    *(float *)((char *)self + 0xE30) = x_ModAngle2__Ff(lbl_8027CD04);
}
}
