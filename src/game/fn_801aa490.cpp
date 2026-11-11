// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B8648;
void fn_801AA4F8(void* self);
void fn_801AA4D4(void* self);

void* fn_801AA490(char* self) {
    fn_801AA4F8(self);
    *(void**)(self + 0x260) = &lbl_802B8648;
    fn_801AA4D4(self);
    return self;
}
}
