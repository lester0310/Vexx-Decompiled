// Vexx (GJXP51) - Span Area 1: fn_8015ef18
// Address: 0x8015EF18
// Symbol: __dt__12CScreenSlashFv

extern "C" {
extern void* __vt__12CScreenSlash;
void __dt__6CActorFv(void* self);

void __dt__12CScreenSlashFv(char* self) {
    *(void**)(self + 0x260) = &__vt__12CScreenSlash;
    __dt__6CActorFv(self);
}
}
