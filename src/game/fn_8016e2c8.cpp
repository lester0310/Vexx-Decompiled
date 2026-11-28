// Vexx (GJXP51) - Span Area 1: fn_8016e2c8
// Address: 0x8016E2C8 - 0x8016E51C (size 0x254)
// Symbol: fn_8016E2C8

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A18C;
extern const float lbl_8027A190;

void Refresh__6CActorCFv(void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void fn_8016E2C8(char* self) {
    Refresh__6CActorCFv(self);

    vector3 pos = *(vector3*)(self + 0x48);
    pos.y += lbl_8027A18C;
    SetPosition__6CActorFRC7vector3(self, pos);

    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    *(float*)(self + 0x27C) = lbl_8027A190;
}
}
