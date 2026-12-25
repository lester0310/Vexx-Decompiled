// Vexx (GJXP51) - Span Area 1: fn_801afc40
// Address: 0x801AFC40 - 0x801AFC98 (size 0x58)
// Symbol: Setup__Q26Bosses10CBaseMummyFv (Setup__Q26Bosses10CBaseMummyFv)



extern "C" {
extern const float lbl_802815D0;
void Setup__9CCreatureFv(void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void Setup__Q26Bosses10CBaseMummyFv(char* self) {
    Setup__9CCreatureFv(self);
    *(char*)(self + 0x3b0) = 1;
    *(float*)(self + 0x4a8) = lbl_802815D0;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 32);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}
