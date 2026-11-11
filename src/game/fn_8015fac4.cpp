// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3A78;
void fn_80057594(void*);

void* fn_8015FAC4(char* self) {
    fn_80057594(self);
    *(void**)(self + 0x10) = &lbl_802B3A78;
    return self;
}
}
