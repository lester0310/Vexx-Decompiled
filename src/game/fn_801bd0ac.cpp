// Vexx (GJXP51) - Span Area 1: fn_801bd0ac
// Address: 0x801BD0AC - 0x801BD14C (size 0xA0)
// Symbol: Update__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf

extern "C" {
extern const float lbl_80282D1C;
extern const float lbl_80282D20;

void Update__17CBaseShadowWraithFf(void* self);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);
void SetHealth__6CActorFfii(void* self, int a, int b, float value);

void Update__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf(void* self)
{
    Update__17CBaseShadowWraithFf(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);

    if (*(float*)((char*)self + 76) < lbl_80282D1C) {
        void* link = *(void**)((char*)self + 512);
        bool skip = (link == 0) ||
                    (*(float*)((char*)link + 4) <= lbl_80282D20);
        if (skip) {
            return;
        }

        *(unsigned char*)((char*)self + 941) = 1;
        SetHealth__6CActorFfii(self, 1, 1, lbl_80282D20);
    }
}
}
