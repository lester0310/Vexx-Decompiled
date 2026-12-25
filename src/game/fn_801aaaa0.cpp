// Vexx (GJXP51) - Span Area 1: fn_801aaaa0
// Address: 0x801AAAA0 - 0x801AAAE4 (size 0x44)
// Symbol: __ct__10CStarFieldFPCcPCcPCc (__ct__10CStarFieldFPCcPCcPCc)



extern "C" {
void __ct__9CBackdropFPCcPCcPCc(void* object);
void fn_801AAB2C(void* object);
extern unsigned char __vt__10CStarField[];

void* __ct__10CStarFieldFPCcPCcPCc(void* object, void*, void*, void*) {
    __ct__9CBackdropFPCcPCcPCc(object);
    *(void**)((char*)object + 0x260) = (void*)__vt__10CStarField;
    fn_801AAB2C(object);
    return object;
}
}
