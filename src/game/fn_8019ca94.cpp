// Vexx (GJXP51) - Span Area 1: fn_8019ca94
// Address: 0x8019CA94 - 0x8019CAE0 (size 0x4C)
// Symbol: fn_8019CA94 (fn_8019CA94)



extern "C" {
extern char lbl_802B5B48;
void *__ct__6CActorFPCcPCcPCc_800BA2D4(void *object, const char *name,
                                      const char *geometry,
                                      const char *animation);

void *fn_8019CA94(void *object, const char *name, const char *geometry,
                  const char *animation) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(object, name, geometry, animation);
    *(void **)((char *)object + 0x260) = &lbl_802B5B48;
    *(unsigned int *)((char *)object + 0x26C) = 0;
    *(unsigned int *)((char *)object + 0x278) = 1;
    return object;
}
}
