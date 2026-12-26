// Vexx (GJXP51) - Span Area 1: cvexxtextmessage_ct
// Address: 0x801A2F28 - 0x801A30E4 (size 0x1BC)
// Symbol: CVexxTextMessage::__ct

struct color {
    unsigned int rgba;
};

class CActor;

struct CVexxTextMessageLayout {
    char pad0[0x44];
    unsigned int f44;
    char pad1[0x260 - 0x48];
    void* f260;
    char pad2[0x268 - 0x264];
    char f268[0x27C - 0x268];
    float f27C;
    float f280;
    int f284;
    int f288;
    float f28C;
    int f290;
    int f294;
    int f298;
    float f29C;
    float f2A0;
    int f2A4;
    int f2A8;
    int f2AC;
    float f2B0;
    void* f2B4;
    float f2B8;
    void* f2BC;
    int f2C0;
    float f2C4;
    int f2C8;
    float f2CC;
    color f2D0;
    color f2D4;
    int f2D8;
    int f2DC;
    int f2E0;
    int f2E4;
    int f2E8;
    int f2EC;
    char pad3[0x300 - 0x2F0];
    int f300;
};

extern "C" {
extern float lbl_8032084C;
extern const float lbl_8027DF90;
extern const float lbl_8027DF94; // 0.0f
extern const float lbl_8027DF98;
extern void* __vt__16CVexxTextMessage;
extern void* m_EmptyData__Q25x_std6string;

void __ct__6CActorFv_800BA1C4(void* self);
void __t8safe_ptr1Z6CActor(void* ptr);
void ClearAllInputButtonsCanRespond__16CVexxTextMessageFv(void* self);
void link__t8safe_ptr1Z6CActorP6CActor(void* ptr, CActor* actor);
int AssignAndFormatText__16CVexxTextMessageFPCc(void* self, const char* text);
void* __nwa__FUiPCci(unsigned int size);
void SetRenderOrder__6CActorFSc(void* self, int val);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int type);

void* __ct__16CVexxTextMessageFPCc5colorP6CActoriiifPC5color(
    CVexxTextMessageLayout* self,
    const char* text,
    color col,
    CActor* parent,
    float maxWidth,
    int a, int b, int c, int d,
    float timeout,
    const color* customCol)
{
    __ct__6CActorFv_800BA1C4(self);

    self->f260 = &__vt__16CVexxTextMessage;
    __t8safe_ptr1Z6CActor(self->f268);

    self->f29C = lbl_8027DF90;
    self->f294 = (int)(lbl_8032084C / lbl_8027DF90);
    self->f2A0 = maxWidth;
    self->f298 = 0;
    self->f2A4 = 0;
    self->f2A8 = 0;
    self->f2EC = 0;
    self->f2BC = m_EmptyData__Q25x_std6string;

    ClearAllInputButtonsCanRespond__16CVexxTextMessageFv(self);

    self->f2E0 = b;
    self->f2E4 = c;
    self->f2E8 = d;
    self->f300 = 0;
    self->f27C = lbl_8027DF94;
    self->f2C8 = 0;
    self->f28C = lbl_8027DF94;
    self->f288 = 0;

    self->f2D0 = col;
    if (customCol != 0) {
        self->f2D4 = *customCol;
    } else {
        self->f2D4 = col;
    }

    self->f2D8 = a;
    self->f280 = lbl_8027DF94;

    if (a == 0 && timeout == lbl_8027DF94) {
        self->f2CC = lbl_8027DF98;
    } else {
        self->f2CC = timeout;
    }

    self->f2C0 = 0;
    self->f2C4 = lbl_8027DF94;
    link__t8safe_ptr1Z6CActorP6CActor(self->f268, parent);
    self->f2B8 = lbl_8027DF94;

    int lineCount = AssignAndFormatText__16CVexxTextMessageFPCc(self, text);
    self->f284 = lineCount;
    self->f2B4 = __nwa__FUiPCci(lineCount * 4);

    self->f2B0 = lbl_8027DF94;
    self->f2AC = 0;
    self->f2DC = 0;

    SetRenderOrder__6CActorFSc(self, 0x73);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    self->f44 |= 0x2000U;
    return self;
}
}
