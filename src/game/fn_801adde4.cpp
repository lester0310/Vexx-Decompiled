extern "C" {
extern void* lbl_802B9FD0;
extern void* lbl_802AFC40;

void fn_802546E0(void* member, int flags);
void __dt__6CActorFv(void* actor, int flags);

void fn_801ADDE4(char* self, int flags) {
    *(void**)(self + 0x260) = &lbl_802B9FD0;
    fn_802546E0(self + 0x2f8, 0);
    *(void**)(self + 0x260) = &lbl_802AFC40;
    __dt__6CActorFv(self, flags);
}
}
