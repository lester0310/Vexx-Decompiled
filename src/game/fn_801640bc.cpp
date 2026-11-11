// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3F08;
void fn_800E2520(void*);

void* fn_801640BC(char* self) {
    fn_800E2520(self);
    *(void**)(self + 0x260) = &lbl_802B3F08;
    return self;
}
}
