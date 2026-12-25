class CSprite {
public:
    int m_Field00;
    int m_Field04;
    int m_Field08;
    int m_Field0C;
    int m_Frame;        // 0x10
    int m_Mode;         // 0x14
    int m_Field18[13];  // 0x18..0x4B

    virtual ~CSprite();                         // vtbl +0x08
    virtual void VFunc1();                      // vtbl +0x10
    virtual void VFunc2();                      // vtbl +0x18
    virtual void SetTexture(int, const char*);  // vtbl +0x20
};

struct CFontMgrHolder {
    int m_Field00;
    void* m_FontMgr;
};

struct CGameSubA4 {
    int m_Field00;
    CFontMgrHolder* m_Holder;
};

struct CGameLayout {
    int m_Fields[0xA4 / 4];
    CGameSubA4* m_SubA4;
};

struct CHudCounter {
    int m_Field00;
    int m_Field04;
    int m_Field08;
    int m_Field0C;
    int m_Frame;        // 0x10
    int m_Mode;         // 0x14
    int m_Field18[13];  // 0x18..0x4B
    void* m_Vtbl;       // 0x4C
    float m_HideX;      // 0x50
    float m_HideY;      // 0x54
    float m_ShowX;      // 0x58
    float m_ShowY;      // 0x5C
    float m_SlideIn;    // 0x60
    float m_HoldTime;   // 0x64
    float m_SlideOut;   // 0x68
    float m_Timer;      // 0x6C
    int m_State;        // 0x70
    float m_Field74;    // 0x74
    float m_Field78;    // 0x78
    float m_PulseTimer; // 0x7C
    int m_Field80;      // 0x80
    int m_Field84;      // 0x84
    float m_Field88;    // 0x88
    int m_Field8C;      // 0x8C
    int m_Field90;      // 0x90
    float m_CharWidth;  // 0x94
    float m_Scales[6];  // 0x98..0xAF
    int m_FieldB0[6];   // 0xB0..0xC7
    int m_FieldC8;      // 0xC8
    CSprite* m_Sub;     // 0xCC
};

extern "C" {
extern CGameLayout* _g_Game;
extern char __vt__9CPowerBar;
extern const char lbl_80274454[];
extern const char lbl_80274488[];
extern const char lbl_80275790[];
extern float lbl_80275794[1];    // 0.0f
extern float lbl_80275798[1];    // 0.01f
extern const float lbl_8027579C; // 0.9f
extern const float lbl_802757A0; // -0.1f
extern const float lbl_802757A4; // 0.1f
extern const float lbl_802757A8; // 0.2f
extern const float lbl_802757AC; // 1.0f
extern const float lbl_802757B0; // 3.0f

void* __ct__13CScreenSpriteFi(void* obj, int arg);
void fn_80226014(float* first, float* last, const float& val);
void Load__13CScreenSpriteFiPCc(void* obj, int idx, const char* name);
void* __nw__FUi(unsigned int size);
void SetPosition__13CScreenSpriteFff(void* obj, float a, float b);
float Width__5CFontCFPCc(void* mgr, const char* name);

void* __ct__9CPowerBarFPCcPCc(CHudCounter* self, const char* name1, const char* name2) {
    __ct__13CScreenSpriteFi(self, 1);
    self->m_Sub = 0;
    self->m_Vtbl = &__vt__9CPowerBar;

    float zero = lbl_80275794[0];
    self->m_PulseTimer = zero;

    float fillVal = lbl_80275798[0];
    fn_80226014(self->m_Scales, self->m_Scales + 6, fillVal);

    self->m_Mode = 4;
    if (name1 == 0)
        name1 = lbl_80274454;
    Load__13CScreenSpriteFiPCc(self, 0, name1);
    self->m_Frame = 0;

    if (name2 == 0)
        name2 = lbl_80274488;

    CSprite* sub = (CSprite*)__ct__13CScreenSpriteFi(__nw__FUi(sizeof(CSprite)), 1);

    delete self->m_Sub;

    self->m_Sub = sub;
    sub->m_Mode = 5;

    self->m_Sub->SetTexture(0, name2);
    self->m_Sub->m_Frame = 0;

    float showX = lbl_8027579C;
    self->m_HideX = showX;
    self->m_HideY = lbl_802757A0;
    self->m_ShowX = showX;
    float showY = lbl_802757A4;
    self->m_ShowY = showY;
    showX = showY = 0;
    self->m_SlideIn = lbl_802757A8;
    self->m_HoldTime = lbl_802757AC;
    self->m_SlideOut = lbl_802757B0;
    self->m_Timer = zero;
    self->m_State = 1;
    self->m_Field74 = zero;
    self->m_Field78 = zero;
    SetPosition__13CScreenSpriteFff(self, self->m_ShowX, self->m_ShowY);

    self->m_CharWidth = Width__5CFontCFPCc(_g_Game->m_SubA4->m_Holder->m_FontMgr, lbl_80275790);

    self->m_Field90 = 0;
    self->m_Field8C = 0;
    self->m_FieldC8 = 0;
    self->m_Field80 = 0;
    self->m_Field84 = 0;
    self->m_Field88 = zero;
    return self;
}
}
