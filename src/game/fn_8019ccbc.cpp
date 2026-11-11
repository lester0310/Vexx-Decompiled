// Vexx (GJXP51) - Span Area 1: fn_8019ccbc
// Address: 0x8019CCBC - 0x8019CCF8 (size 0x3C)
// Symbol: fn_8019CCBC (fn_8019CCBC)



extern "C" {
extern char lbl_802B5830;
void *__ct__6CActorFPCcPCcPCc_800BA2D4(void *object, const char *name,
                                      const char *geometry,
                                      const char *animation);

void *fn_8019CCBC(void *object, const char *name, const char *geometry,
                  const char *animation) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(object, name, geometry, animation);
    *(void **)((char *)object + 0x260) = &lbl_802B5830;
    return object;
}
}
