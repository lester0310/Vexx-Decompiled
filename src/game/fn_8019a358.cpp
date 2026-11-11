// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B4548;
void __dt__6CActorFv(void* self);

void fn_8019A358(char* self) {
    *(void**)(self + 0x260) = &lbl_802B4548;
    __dt__6CActorFv(self);
}
}
