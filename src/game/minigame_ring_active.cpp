extern "C" {
extern void* lbl_802B7030;
void __dt__6CActorFv(void*);

void fn_801A0564(void* self) {
    *(void**)((char*)self + 0x260) = &lbl_802B7030;
    __dt__6CActorFv(self);
}
}
