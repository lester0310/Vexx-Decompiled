// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B8C88;
void fn_801AA4F8(void* self);
void fn_801AA64C(void* self);

void* fn_801AA608(char* self) {
    fn_801AA4F8(self);
    *(void**)(self + 0x260) = &lbl_802B8C88;
    fn_801AA64C(self);
    return self;
}
}
