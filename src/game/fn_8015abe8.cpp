// Vexx (GJXP51) - 0x8015ABE8 - 0x8015AE28 (size 0x240)
// CHealthMeter::Initialize() (name suggested by the PS2 build)
//
// Owns .rodata 0x80275228-0x80275294, so the float constants must stay literals.
// Fields are set in declaration order after the shared reset; the scheduler then
// moves the last use of each constant forward.

struct vector2 {
    float x, y;
    void Set(float x_, float y_) { x = x_; y = y_; }
};
struct CSlot {
    float m_scale;
    vector2 m_offset;
};
struct CFontManager;
struct CFonts { int m_0; CFontManager* m_manager; };
struct CRenderer { int m_0; CFonts* m_fonts; };
struct CGame { char pad0[164]; CRenderer* m_renderer; };
extern CGame* _g_Game;
extern "C" {
extern const char lbl_80275224[]; // "3"
float Width__5CFontCFPCc(CFontManager*, const char*);
}
struct CMeterBase {
    char pad0[20];
    int m_type;       // 20
    char pad18[76 - 24];

    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void SetPosition(float x, float y); // +40
    virtual void SetScale(float x, float y);    // +48
};
struct CHealthMeter : CMeterBase {
    int m_80;
    float m_84, m_88, m_92, m_96;
    int m_100;
    float m_104, m_108;
    int m_112;
    float m_116;
    float m_120, m_124;
    int m_128, m_132;
    float m_136, m_140, m_144, m_148, m_152;
    CSlot m_slots[6];   // 156
    char padE4[708 - 228];
    int m_708;
    int m_712, m_716;
    int m_720;
    float m_724, m_728, m_732, m_736;
    vector2 m_position; // 740
    float m_748, m_752, m_756, m_760;
    int m_764;
    float m_768, m_772, m_776;

};
extern "C" void Initialize__12CHealthMeterFv(CHealthMeter* self) {
    self->m_80 = 0;
    self->m_84 = 0.0f;
    self->m_88 = 0.0f;
    self->m_92 = 0.0f;
    self->m_96 = 0.0f;
    self->m_100 = 0;
    self->m_104 = 1.0f;
    self->m_116 = 1.0f;
    self->m_112 = 0;
    self->m_108 = 0.0f;
    self->m_type = 4;
    self->m_732 = -0.142f;
    self->m_736 = 0.842f;
    self->m_position.Set(0.142f, 0.842f);
    self->m_748 = 0.2f;
    self->m_752 = 1.0f;
    self->m_756 = 3.0f;
    self->m_760 = 0.0f;
    self->m_764 = 1;
    self->m_768 = 0.0f;
    self->m_772 = 0.01501f;
    self->m_776 = -0.062410004f;
    self->m_708 = 0;
    self->m_720 = 0;
    self->m_724 = 0.0f;
    self->m_124 = 0.0f;
    self->m_128 = 0;
    self->m_136 = 0.0f;
    self->m_140 = 0.0f;
    self->m_144 = 0.0f;
    self->m_132 = 0;
    self->m_148 = 0.0f;
    self->m_slots[5].m_offset.Set(-0.037920002f, -0.04424f);
    self->m_slots[4].m_offset.Set(-0.04977f, -0.01185f);
    self->m_slots[3].m_offset.Set(-0.04345f, 0.02765f);
    self->m_slots[2].m_offset.Set(-0.018170001f, 0.05767f);
    self->m_slots[1].m_offset.Set(0.0158f, 0.056090005f);
    self->m_slots[0].m_offset.Set(0.04187f, 0.02291f);
    self->m_slots[5].m_scale = 0.55f;
    self->m_slots[4].m_scale = 0.61f;
    self->m_slots[3].m_scale = 0.71f;
    self->m_slots[2].m_scale = 0.8f;
    self->m_slots[1].m_scale = 0.92f;
    self->m_slots[0].m_scale = 1.0f;
    self->SetPosition(self->m_position.x, self->m_position.y);
    self->m_120 = Width__5CFontCFPCc(_g_Game->m_renderer->m_fonts->m_manager, lbl_80275224);
    self->SetScale(0.79f, 0.79f);
}
