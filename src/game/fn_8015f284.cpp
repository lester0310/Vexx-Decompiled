// Vexx (GJXP51) - Span Area 1: fn_8015f284
// Address: 0x8015F284 - 0x8015F2F0 (size 0x6C)
// Symbol: Make__12CAccentLightFPCcPCcPCc (Make__12CAccentLightFPCcPCcPCc)



extern void* __vt__12CAccentLight[];

extern "C" {
void* __nw__FUi(unsigned int size);
void __ct__6CLightFPCcPCcPCc(void* obj, void* a, void* b, void* c);
void fn_8015F238(void* obj);

void* Make__12CAccentLightFPCcPCcPCc(void* a, void* b, void* c) {
    void* obj = __nw__FUi(0x2F0);
    __ct__6CLightFPCcPCcPCc(obj, a, b, c);
    *(void**)((char*)obj + 0x260) = __vt__12CAccentLight;
    fn_8015F238(obj);
    *(int*)((char*)obj + 0x26C) = 0x41;
    return obj;
}
}
