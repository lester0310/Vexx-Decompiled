// Vexx (GJXP51) - Span Area 1: fn_8015f254
// Address: 0x8015F254 - 0x8015F284 (size 0x30)
// Symbol: __dt__12CAccentLightFv (__dt__12CAccentLightFv)



extern "C" {
extern char __vt__12CAccentLight[];
void __dt__6CLightFv(void *self);

void __dt__12CAccentLightFv(void *self) {
    char *bytes = (char *)self;
    *(void **)(bytes + 0x260) = __vt__12CAccentLight;
    __dt__6CLightFv(self);
}
}
