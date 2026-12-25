// Vexx (GJXP51) - Span Area 1: fn_801b3564
// Address: 0x801B3564 - 0x801B35E0 (size 0x7C)
// Symbol: Setup__Q26Bosses5CSumoFv (Setup__Q26Bosses5CSumoFv)

extern "C" {
extern const float lbl_80281E90;

void Setup__9CCreatureFv(void*);
void UseStep__6CActorFi(void*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void Setup__Q26Bosses5CSumoFv(void* self) {
    char* p = (char*)self;
    char* t = *(char**)(p + 608);
    *(int*)(p + 1488) = 0;
    *(int*)(p + 1492) = 0;
    short off = *(short*)(t + 1696);
    void (*f)(void*) = *(void (**)(void*))((char*)t + 1700);
    f(p + off);
    Setup__9CCreatureFv(p);
    *(char*)(p + 943) = 0;
    *(float*)(p + 900) = lbl_80281E90;
    UseStep__6CActorFi(p, 0);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(p, 32);
}
}
