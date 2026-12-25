// Vexx (GJXP51)
extern "C" {
extern void* __vt__12CPlayerProxy;
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void* __ct__12CPlayerProxyFPCcPCcPCc(char* self) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self);
    *(void**)(self + 0x260) = &__vt__12CPlayerProxy;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x20000);
    return self;
}
}
