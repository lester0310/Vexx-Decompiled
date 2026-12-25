// Vexx (GJXP51)
extern "C" {
extern void* __vt__12CPlayerProxy;
void __dt__6CActorFv(void* self);

void __dt__12CPlayerProxyFv(char* self) {
    *(void**)(self + 0x260) = &__vt__12CPlayerProxy;
    __dt__6CActorFv(self);
}
}
