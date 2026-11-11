// Vexx (GJXP51) - Span Area 1: fn_801afc40
// Address: 0x801AFC40 - 0x801AFC98 (size 0x58)
// Symbol: fn_801AFC40 (fn_801AFC40)



extern "C" {
extern const float lbl_802815D0;
void fn_801C3A0C(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void fn_801AFC40(char* self) {
    fn_801C3A0C(self);
    *(char*)(self + 0x3b0) = 1;
    *(float*)(self + 0x4a8) = lbl_802815D0;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 32);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}
