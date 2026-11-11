// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B8FA8;
void fn_801AA4F8(void* self);
void fn_801AA6B4(void* self);

void* fn_801AA670(char* self) {
    fn_801AA4F8(self);
    *(void**)(self + 0x260) = &lbl_802B8FA8;
    fn_801AA6B4(self);
    return self;
}
}
