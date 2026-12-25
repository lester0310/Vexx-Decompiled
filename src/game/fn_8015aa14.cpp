extern "C" {
void* __nw__FUi(unsigned int);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void __t8safe_ptr1Z6CActor(void*);
extern void* __vt__9CHudProxy;
void* Make__9CHudProxyFPCcPCcPCc(const char* a, const char* b, const char* c);
}

void* Make__9CHudProxyFPCcPCcPCc(const char* a, const char* b, const char* c) {
    char* obj = (char*)__nw__FUi(0x278);
    __ct__6CActorFPCcPCcPCc_800BA2D4(obj, a, b, c);
    *(void**)(obj + 0x260) = &__vt__9CHudProxy;
    __t8safe_ptr1Z6CActor(obj + 0x268);
    return obj;
}
