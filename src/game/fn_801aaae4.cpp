// Vexx (GJXP51) - Span Area 1: fn_801aaae4
// Address: 0x801AAAE4 - 0x801AAB2C (size 0x48)
// Symbol: __dt__10CStarFieldFv (__dt__10CStarFieldFv)



extern "C" {
void fn_801AAB2C(void* object);
void __dt__9CBackdropFv(void* object, int flags);
extern unsigned char __vt__10CStarField[];

void __dt__10CStarFieldFv(void* object, int flags) {
    *(void**)((char*)object + 0x260) = (void*)__vt__10CStarField;
    fn_801AAB2C(object);
    __dt__9CBackdropFv(object, flags);
}
}
