// Vexx (GJXP51) - Span Area 1: fn_80193490
// Address: 0x80193490 - 0x801934FC (size 0x6C)
// Symbol: fn_80193490 (fn_80193490)



extern "C" {
extern const float lbl_8027CC74;
int fn_80196A84(void *self);
void fn_80178534(void *self);

void fn_80193490(void *self, void *source) {
    void *physics = *(void **)((char *)source + 0x118);
    float value = physics != 0
        ? *(float *)((char *)physics + 0x18)
        : lbl_8027CC74;

    if (!(value <= lbl_8027CC74) && fn_80196A84(self) == 0)
        fn_80178534(self);
}
}
