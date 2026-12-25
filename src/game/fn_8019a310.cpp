// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B4548;
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void* __ct__Q36Bosses12CNormalYabu118CYabuSmallFireballFPCcPCcPCc(char* self) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self);
    *(void**)(self + 0x260) = &lbl_802B4548;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x20000);
    return self;
}
}
