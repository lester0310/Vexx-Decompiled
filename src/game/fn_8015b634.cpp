// Vexx (GJXP51) - 0x8015B634 - 0x8015BC3C (size 0x608)
// CHealthMeter::Render() (name suggested by the PS2 build)
//
// Draws the health meter: the backdrop, up to six health wedges, the number of lives and, while
// the marker is active, the orbiting marker with its trail.
// Owns .rodata 0x802752B8-0x80275300, so the float constants must stay literals. "%i" at 0x802752B4 stays
// external because the section needs 8-byte alignment.
// Build note: retail needs -mps-float (frame 304 = 13 saved FPRs x 16 bytes).

struct vector2 {
    float x, y;
};
struct color {
    unsigned char r, g, b, a;
    color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

struct CPlayerObject;
struct CLevel;
struct CJinxedGame {
    CLevel* m_level;
};
struct CScreenSprite {
    char pad0[76];

    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void SetPosition(float x, float y); // +40
    virtual void SetScale(float x, float y);    // +48
};
struct CSlot {
    float m_scale;
    vector2 m_offset;
};
struct CTrailItem {
    vector2 m_offset;
    float m_scale;
    float m_12, m_16, m_20;
    float m_alpha;
    float m_28;
};
struct CHealthMeter : CScreenSprite {
    int m_80;
    float m_84;
    float m_flashAlpha; // 88
    float m_92;
    float m_health; // 96
    int m_lives;    // 100
    float m_livesTime;  // 104
    float m_livesAlpha; // 108
    int m_markerActive; // 112
    float m_markerTime; // 116
    float m_120, m_124;
    int m_128, m_132;
    float m_markerAngle; // 136
    float m_140;
    vector2 m_shake;            // 144
    CScreenSprite* m_wedge;     // 152
    CSlot m_slots[6];           // 156
    CTrailItem m_trail[15];     // 228
    int m_trailCount;           // 708
    vector2 m_markerOffset;     // 712
    int m_720;
    float m_724;
    CScreenSprite* m_marker;    // 728
    vector2 m_hidden, m_shown;  // 732, 740
    float m_748, m_752, m_756, m_760;
    int m_state; // 764
    float m_slide; // 768
    vector2 m_livesOffset; // 772

    bool HasMarker() const {
        bool has = true;
        if (!m_marker)
            has = false;
        return has;
    }
};

extern CJinxedGame* _g_JinxedGame;

extern "C" {
extern const char lbl_802752B4[]; // "%i"

float x_cos__Ff(float);
float x_sin__Ff(float);
int x_sprintf__FPcPCce(char*, const char*, ...);
void DrawTexture__13CScreenSpriteFf(CScreenSprite*, float alpha);  // CScreenSprite::DrawTexture
void fn_80130310(CScreenSprite*, color);        // CScreenSprite::SetColor
const int& fn_8022F1F8(const int&, const int&); // x_std::min<int>
int fn_80154B88(CJinxedGame*);                  // CJinxedGame::AnyTextMessagesPending
CPlayerObject* Player__11CJinxedGameCFv(const CJinxedGame*);
int LivesLeft__13CPlayerObject(CPlayerObject*);
// CHealthMeter::RenderNumber
void fn_8015C108(const CHealthMeter*, const char*, const CLevel*, float scaleX, float scaleY, float x, float y, float alpha);

// Turns 0-1 into an eased 0-1.
static inline float Smooth(float t) {
    return (1.0f - x_cos__Ff(t * 3.1415927f)) * 0.5f;
}

static inline float Ease(float from, float to, float t) {
    return Smooth(t) * (to - from) + from;
}

void fn_8015B634(CHealthMeter* self) {
    if (self->m_state == 0)
        return;

    float x = Ease(self->m_hidden.x, self->m_shown.x, self->m_slide) + self->m_shake.x;
    float y = Ease(self->m_hidden.y, self->m_shown.y, self->m_slide) + self->m_shake.y;
    self->SetPosition(x, y);
    DrawTexture__13CScreenSpriteFf(self, 1.0f);

    int count = fn_8022F1F8((int)self->m_health, 6);
    for (int i = 0; i < count; i++) {
        const CSlot& slot = self->m_slots[i];
        self->m_wedge->SetPosition(x + slot.m_offset.x, y + slot.m_offset.y);
        float scale = slot.m_scale * 0.79f;
        self->m_wedge->SetScale(scale, scale);
        color tint(255, (i + 1) * 255 / 6, 0, 255);
        fn_80130310(self->m_wedge, tint);
        bool flash = self->m_health == 1.0f && i == 0;
        DrawTexture__13CScreenSpriteFf(self->m_wedge, flash ? self->m_flashAlpha : 1.0f);
    }

    if (self->m_livesAlpha > 0.0f && !fn_80154B88(_g_JinxedGame)) {
        CJinxedGame* game = _g_JinxedGame;
        CPlayerObject* player = Player__11CJinxedGameCFv(game);
        int lives = player ? LivesLeft__13CPlayerObject(player) : 0;

        const float fromX = 0.25f;
        const float fromY = 0.45f;
        float targetX = self->m_livesOffset.x + x;
        float targetY = self->m_livesOffset.y + y;
        float livesX = Ease(fromX, targetX, self->m_livesTime);
        float livesY = Ease(fromY, targetY, self->m_livesTime);
        float scale = Ease(8.0f, 0.9f, self->m_livesTime);
        float alpha = Ease(0.0f, 1.0f, self->m_livesTime) * self->m_livesAlpha;
        if (alpha > 0.0f) {
            char text[16];
            x_sprintf__FPcPCce(text, lbl_802752B4, lives);
            fn_8015C108(self, text, game->m_level, scale, scale, livesX, livesY, alpha);
        }
    } else {
        self->m_livesAlpha = 0.0f;
    }

    if (self->HasMarker() && self->m_markerActive) {
        // 0.09 by 0.12 at the 0.79 scale of the meter (0.0711f alone is one bit below the retail constant).
        const float radiusX = 0.79f * 0.09f;
        const float radiusY = 0.79f * 0.12f;
        float angle = self->m_markerAngle * -6.2831855f;
        float offsetX = x_cos__Ff(angle) * radiusX;
        float offsetY = x_sin__Ff(angle) * radiusY;
        float markerX = x + offsetX;
        float markerY = y + offsetY;
        float scale = 1.0f;
        float alpha = 0.98f;
        if (self->m_markerTime < 1.0f) {
            markerX += Ease(0.0f, 0.0f, self->m_markerTime);
            markerY += Ease(0.0f, 0.0f, self->m_markerTime);
            scale = Ease(8.0f, 1.0f, self->m_markerTime);
            alpha = Ease(0.0f, 0.98f, self->m_markerTime);
        }
        self->m_markerOffset.x = offsetX;
        self->m_markerOffset.y = offsetY;
        self->m_marker->SetPosition(markerX, markerY);
        self->m_marker->SetScale(scale * 0.96f, scale * 1.2f);
        DrawTexture__13CScreenSpriteFf(self->m_marker, alpha);

        for (int i = 0; i < self->m_trailCount; i++) {
            CTrailItem& item = self->m_trail[i];
            self->m_marker->SetPosition(x + item.m_offset.x, y + item.m_offset.y);
            self->m_marker->SetScale(item.m_scale * 0.6f, item.m_scale * 0.75f * 0.8f);
            DrawTexture__13CScreenSpriteFf(self->m_marker, item.m_alpha * 0.98f);
        }
        self->m_720 = 1;
    }
}
}
