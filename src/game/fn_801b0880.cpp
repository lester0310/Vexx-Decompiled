// Vexx (GJXP51)
extern "C" {
extern void* lbl_802BB060;
void fn_801CF850(void*);

void fn_801B0880(void* self) {
    *(void**)((char*)self + 0x260) = &lbl_802BB060;
    fn_801CF850(self);
}
}
