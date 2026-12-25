// Vexx (GJXP51) - Span Area 1: fn_801aa9f0
// Address: 0x801AA9F0 - 0x801AAA34 (size 0x44)
// Symbol: fn_801AA9F0 (fn_801AA9F0)



extern "C" {
void __ct__9CBackdropFPCcPCcPCc(void* object);
void fn_801AAA34(void* object);
extern unsigned char lbl_802B92C8[];

void* fn_801AA9F0(void* object, void*, void*, void*) {
    __ct__9CBackdropFPCcPCcPCc(object);
    *(void**)((char*)object + 0x260) = (void*)lbl_802B92C8;
    fn_801AAA34(object);
    return object;
}
}
