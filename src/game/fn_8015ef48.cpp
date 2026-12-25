// Vexx (GJXP51) - Span Area 1: fn_8015ef48
// Address: 0x8015EF48 - 0x8015EFA4 (size 0x5C)
// Symbol: Make__12CScreenSlashFPCcPCcPCc (Make__12CScreenSlashFPCcPCcPCc)



extern "C" {
void* __nw__FUi(unsigned int);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
extern void* __vt__12CScreenSlash;

void* Make__12CScreenSlashFPCcPCcPCc(const char* a, const char* b, const char* c) {
    void* obj = __nw__FUi(0x268);
    __ct__6CActorFPCcPCcPCc_800BA2D4(obj, a, b, c);
    *(void**)((char*)obj + 0x260) = &__vt__12CScreenSlash;
    return obj;
}
}
