// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B6828;
void fn_8019B91C(void*);

void fn_8019E738(void* self) {
    *(void**)self = &lbl_802B6828;
    fn_8019B91C(self);
}
}
