// Vexx (GJXP51) - Span Area 1: cvexxtextmessage_ct
// Address: 0x801A0558 - 0x801A0714 (size 0x1BC)
// Symbol: CVexxTextMessage::__ct (CVexxTextMessage::__ct)

struct color {
    unsigned int rgba;
};

class CActor;

extern "C" {
extern const float lbl_8032084C;
extern const float lbl_8027DF90;
extern const float lbl_8027DF94; // 0.0f
extern const float lbl_8027DF98;
extern void* lbl_802B79D8;
extern void* m_EmptyData__Q25x_std6string;

void __ct__6CActorFv_800BA1C4(void* self);
void __t8safe_ptr1Z6CActor(void* ptr);
void fn_801A3284(void* self);
void link__t8safe_ptr1Z6CActorP6CActor(void* ptr, CActor* actor);
int AssignAndFormatText__16CVexxTextMessageFPCc(void* self, const char* text);
void* __nwa__FUiPCci(unsigned int size, const char* file, int line);
void fn_800D6450(void* self, int val);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);

void __ct__16CVexxTextMessageFPCc5colorP6CActoriiifPC5color(
    char* self,
    const char* text,
    color col,
    CActor* parent,
    int a, int b, int c,
    float timeout,
    const color* customCol)
{
    __ct__6CActorFv_800BA1C4(self);

    *(void**)(self + 0x260) = &lbl_802B79D8;
    __t8safe_ptr1Z6CActor(self + 0x268);

    float f12 = lbl_8027DF90;
    float f0 = lbl_8032084C / f12;
    int r11 = (int)f0;

    *(float*)(self + 0x2A0) = timeout;
    *(int*)(self + 0x298) = 0;
    *(int*)(self + 0x2A4) = 0;
    *(int*)(self + 0x2A8) = 0;
    *(int*)(self + 0x2EC) = 0;
    *(void**)(self + 0x2BC) = m_EmptyData__Q25x_std6string;
    *(float*)(self + 0x29C) = f12;
    *(int*)(self + 0x294) = r11;

    fn_801A3284(self);

    *(int*)(self + 0x2E0) = a;
    *(float*)(self + 0x28C) = lbl_8027DF94;
    *(int*)(self + 0x288) = 0;
    *(int*)(self + 0x300) = 0;
    *(float*)(self + 0x27C) = lbl_8027DF94;
    *(int*)(self + 0x2C8) = 0;
    *(int*)(self + 0x2E4) = b;
    *(int*)(self + 0x2E8) = c;

    *(unsigned int*)(self + 0x2D0) = col.rgba;
    if (customCol != 0) {
        *(unsigned int*)(self + 0x2D4) = customCol->rgba;
    } else {
        *(unsigned int*)(self + 0x2D4) = col.rgba;
    }

    *(int*)(self + 0x2D8) = 0;
    *(float*)(self + 0x280) = lbl_8027DF94;

    if (timeout == lbl_8027DF94) {
        *(float*)(self + 0x2CC) = lbl_8027DF98;
    } else {
        *(float*)(self + 0x2CC) = timeout;
    }

    *(int*)(self + 0x2C0) = 0;
    *(float*)(self + 0x2C4) = lbl_8027DF94;
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, parent);
    *(float*)(self + 0x2B8) = lbl_8027DF94;

    int lineCount = AssignAndFormatText__16CVexxTextMessageFPCc(self, text);
    *(int*)(self + 0x284) = lineCount;
    *(void**)(self + 0x2B4) = __nwa__FUiPCci(lineCount * 4, 0, 0);

    *(float*)(self + 0x2B0) = lbl_8027DF94;
    *(int*)(self + 0x2DC) = 0;
    *(int*)(self + 0x2AC) = 0;

    fn_800D6450(self, 0x73);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    *(unsigned int*)(self + 0x44) |= 0x2000U;
}
}
