// Vexx (GJXP51) - fn_8015e43c
// Address: 0x8015E43C - 0x8015E98C (size 0x550)
// Symbol: Render__9CPowerBarFv
//
// PS2 name: CPowerBar::Render (high). Built with -mps-float.
// Owns .rodata 0x802757D0-0x80275848, so the constants must stay literals. "+%i" at 0x802757CC stays
// external because the section needs 8-byte alignment. Member names are descriptive.

struct CCamera;

struct CGame {
    CCamera* m_camera; // 0
};

struct CPowerBar;

extern "C" {
extern CGame* _g_Game;
extern const char lbl_802757CC[]; // "+%i"

int FollowBehavior__13CJinxedCameraCFv(const CCamera*); // flags
float x_cos__Ff(float);
float x_sin__Ff(float);
int x_sprintf__FPcPCce(char*, const char*, ...);
const int& fn_8022F1F8(const int&, const int&); // min
void fn_8015E98C(CPowerBar*, const char* text, CCamera*, float x, float y, float scaleX, float scaleY, float alpha);
}

struct CScreenSprite {
    char pad0[76];

    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void SetPosition(float x, float y); // +40
    virtual void SetScale(float x, float y);    // +48
};
extern "C" void DrawTexture__13CScreenSpriteFf(CScreenSprite*, float alpha); // DrawTexture

struct CGain {
    int m_amount; // 0
    float m_time; // 4, 0 to 1
};

struct CPowerBar : CScreenSprite {
    float m_hiddenX;       // 80
    float m_hiddenY;       // 84
    float m_shownX;        // 88
    float m_shownY;        // 92
    char pad60[112 - 96];
    int m_isActive;        // 112
    float m_slide;         // 116, 0 hidden to 1 shown
    int m_120;
    float m_flashTime;     // 124
    int m_128;
    int m_total;           // 132
    float m_totalAlpha;    // 136
    int m_power;           // 140
    int m_maximum;         // 144
    int m_148;
    float m_pulses[6];     // 152
    CGain m_gains[3];      // 176
    int m_gainCount;       // 200
    CScreenSprite* m_fill; // 204
};

static inline float Clamp(float value, float low, float high) {
    return value <= low ? low : value >= high ? high : value;
}

static inline int Clamp(int value, int low, int high) {
    return value <= low ? low : value >= high ? high : value;
}

// Turns 0-1 into an eased 0-1.
static inline float Smooth(float t) {
    return (1.0f - x_cos__Ff(t * 3.1415927f)) * 0.5f;
}

static inline float Ease(float from, float to, float t) {
    return Smooth(t) * (to - from) + from;
}

static inline bool IsVisible() {
    bool visible = false;
    if (_g_Game->m_camera && (FollowBehavior__13CJinxedCameraCFv(_g_Game->m_camera) & 1)) {
        visible = true;
    }
    return visible;
}

// Draws the power bars, the gains that float up from them, and the total. Each bar holds 100 points.
extern "C" void Render__9CPowerBarFv(CPowerBar* self) {
    if (!IsVisible() || !self->m_isActive) {
        return;
    }
    float x = Ease(self->m_hiddenX, self->m_shownX, self->m_slide);
    float y = Ease(self->m_hiddenY, self->m_shownY, self->m_slide);
    int bars = fn_8022F1F8(self->m_maximum / 100, 6);
    float alpha = 1.0f;
    if (self->m_flashTime > 0.0f) {
        alpha *= Clamp(x_cos__Ff(self->m_flashTime / 0.9f * 6.2831855f) * 0.4f + 0.6f, 0.0f, 1.0f);
    }
    for (int i = 0; i < bars; i++) {
        float barX = x + i * -0.06f;
        self->SetPosition(barX, y);
        int power = Clamp(self->m_power - i * 100, 0, 100);
        float fill = power / 100.0f;
        float pulse = self->m_pulses[i];
        float scale = 1.0f;
        if (pulse < 1.0f) {
            scale = pulse + x_sin__Ff(pulse * 3.1415927f);
        }
        self->SetScale(scale, scale);
        DrawTexture__13CScreenSpriteFf(self, 1.0f);
        if (power > 0) {
            self->m_fill->SetScale(fill * 2.21f * scale, scale * 0.8f);
            self->m_fill->SetPosition(barX + 0.04f, y + -0.001f);
            DrawTexture__13CScreenSpriteFf(self->m_fill, alpha);
        }
        y += 0.0f;
    }
    for (CGain* it = self->m_gains; it != self->m_gains + self->m_gainCount; ++it) {
        float scaleX = Ease(0.7f, 0.88f, it->m_time);
        float scaleY = Ease(0.3f, 0.12f, it->m_time);
        float gainX = it->m_time * -2.9f + 3.0f;
        float gainY = it->m_time * -3.05f + 3.2f;
        float gainAlpha = 1.0f - it->m_time;
        char text[24];
        x_sprintf__FPcPCce(text, lbl_802757CC, it->m_amount);
        fn_8015E98C(self, text, _g_Game->m_camera, gainX, gainY, scaleX, scaleY, gainAlpha);
    }
    if (self->m_totalAlpha > 0.0f && self->m_total > 0) {
        float totalAlpha = Clamp(self->m_totalAlpha, 0.0f, 1.0f);
        char text[24];
        x_sprintf__FPcPCce(text, "%i", self->m_total);
        fn_8015E98C(self, text, _g_Game->m_camera, 1.7f, 1.5f, 0.88f, 0.12f, totalAlpha);
    }
}
