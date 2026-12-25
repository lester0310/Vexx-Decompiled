extern "C" {
extern const float lbl_80281EAC;

void ResetTargets__10CGeneralAiFv(void*);
void SetCollides__6CActorFi(void*, int);
void* Player__6CLevelCFi(void*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

struct TargetB38B8 {
    char pad[0x58];
    void* m_level;     // 0x58
    char pad2[0x224 - 0x5c];
    int field_224;     // 0x224
    char pad3[0x450 - 0x228];
    float field_450;   // 0x450
    float field_454;   // 0x454
    char pad4[0x5d4 - 0x458];
    int field_5d4;     // 0x5d4
};

void CommonKnockoutSetup__Q26Bosses5CSumoFv(TargetB38B8* self) {
    ResetTargets__10CGeneralAiFv(self);
    SetCollides__6CActorFi(self, 0);
    self->field_450 = lbl_80281EAC;
    self->field_454 = lbl_80281EAC;
    self->field_5d4 += 1;
    self->field_224 |= 8;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(Player__6CLevelCFi(self->m_level, 0), 0x2000);
}
}
