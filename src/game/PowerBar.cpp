// Vexx (GJXP51) - CPowerBar: the power of Vexx on the screen, up to six bars of 100 points
// Range: 0x8015DDF8 - 0x8015EE80 (4232 bytes, 10 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80275720-0x802758A8, so the strings and float constants must stay literals.
#pragma implementation "power_bar.hpp"
#include "game/power_bar.hpp"

struct CFont;
struct CFonts {
    int unknown0;
    CFont* m_font;    // 4
};
struct CTextResources {
    int unknown0;
    CFonts* m_large;  // 4
};
class CGame {
public:
    int ScreenWidth() const;
    int ScreenHeight() const;

    CCamera* m_camera;       // 0
    char unknown4[160];
    CTextResources* m_text;  // 164
};

// A number with a highest value
struct CLimitedNumber {
    int LimitTo(int maximum);
    void Reset() {
        m_value = 0;
        LimitTo(m_maximum);
    }

    int m_value;
    int m_maximum;
};
struct CPlayerHistory {
    char unknown0[912];
    CLimitedNumber m_powerToCollect;  // 912. INFERRED: the name
};
struct CGameHistory {
    int unknown0;
    CPlayerHistory* m_player;  // 4
};
struct ActorList {
    int m_words[3];
};
struct CLevel {
    char unknown0[920];
    ActorList m_powerActors;   // 920. INFERRED: the name
};
class CJinxedGame {
public:
    int VexxPowerLevel() const;
    int VexxPowerLimit() const;
    void SetVexxPowerLevel(int level);
    CGameHistory* GameHistory() const;
};

struct Color {
    unsigned char r, g, b, a;
    Color() {}
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) { a = a_; r = r_; g = g_; b = b_; }
};

struct CTextParams {
    int m_flags;       // 0
    float m_x;         // 4
    float m_y;         // 8
    int unknown12;
    Color m_color;     // 16
    float m_scaleX;    // 20
    float m_scaleY;    // 24
    char unknown28[48 - 28];
    const CCamera* m_camera;  // 48
    Color m_edge;      // 52
    int m_hasEdge;     // 56
    int unknown60;

    CTextParams() { m_flags = 37; }
    void SetScale(float x, float y) {
        m_scaleX = x;
        m_scaleY = y;
        m_flags |= 4;
    }
    void SetCamera(const CCamera* camera) {
        m_camera = camera;
        m_flags |= 32;
    }
    void SetColor(const Color& color) {
        m_color = color;
        m_flags |= 1;
    }
    void SetEdge(const Color& color) {
        m_edge = color;
        m_hasEdge = 1;
        m_flags |= 64;
    }
    void ClearEdge() {
        m_hasEdge = 0;
        m_flags &= ~64;
    }
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275720[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027574C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275768[] = "Filename not saved in release builds.";

extern CGame* _g_Game;
extern CJinxedGame* _g_JinxedGame;
extern const char lbl_80274454[];  // the names of the usual pictures
extern const char lbl_80274488[];

void* __nw__FUi(unsigned int size);
float x_cos__Ff(float);
float x_sin__Ff(float);
int x_sprintf__FPcPCce(char*, const char*, ...);
int x_strlen__FPCc(const char*);
float Width__5CFontCFPCc(const CFont*, const char*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(CFont*, const char*, const CTextParams&);
int Flags__6CLevelCFv(const CCamera*);
CLevel* TopmostLevel__5CGameCFUiii(CJinxedGame*, unsigned int, int, int);
unsigned int ActorCount(const ActorList*) __asm__("size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");

// Functions of the standard templates
void Fill(float* first, float* last, const float& value) __asm__("fn_80226014");
const int& Smallest(const int& a, const int& b) __asm__("fn_8022F1F8");
const float& SmallestFloat(const float& a, const float& b) __asm__("fn_0x8022DBB4");
CPowerBar::CGain* CopyGains(const CPowerBar::CGain* first, const CPowerBar::CGain* last, CPowerBar::CGain* to) __asm__("fn_8024FB5C");
CPowerBar::CGain* CopyGainsBackward(const CPowerBar::CGain* first, const CPowerBar::CGain* last, CPowerBar::CGain* end) __asm__("fn_8024FB8C");
}

// INFERRED: the function. Retail loads the 0 late, as an inline function does.
static inline void ResetPulses(CPowerBar& bar) {
    bar.m_flashTime = 0.0f;
    Fill(bar.m_pulses, bar.m_pulses + 6, 0.01f);
}

// 0x8015DDF8 (476 bytes)
CPowerBar::CPowerBar(const char* fileName, const char* fillFileName) : CScreenSprite(1), m_fill(0) {
    ResetPulses(*this);
    m_alignment = 4;
    if (fileName == 0) fileName = lbl_80274454;
    CScreenSprite::Load(0, fileName);
    m_index = 0;

    if (fillFileName == 0) fillFileName = lbl_80274488;
    CScreenSprite* fill = new CScreenSprite(1);
    delete m_fill;
    m_fill = fill;
    m_fill->m_alignment = 5;
    m_fill->Load(0, fillFileName);
    m_fill->m_index = 0;

    m_hiddenPlace.Set(0.9f, -0.1f);
    m_shownPlace.Set(0.9f, 0.1f);
    m_slideInTime = 0.2f;
    m_slideOutTime = 1.0f;
    unknown104 = 3.0f;
    m_stateTime = 0.0f;
    m_state = kSlidingIn;
    m_slide = 0.0f;
    m_timeToHide = 0.0f;
    CScreenSprite::SetPosition(m_shownPlace.x, m_shownPlace.y);
    m_digitWidth = Width__5CFontCFPCc(_g_Game->m_text->m_large->m_font, "3");
    m_power = m_maximum = 0;
    m_gainCount = 0;
    m_collected = 0;
    m_total = 0;
    m_totalAlpha = 0.0f;
}

// The number of the last bar that is in use, or -1
static inline int LastBar(int maximum) {
    if (maximum > 0) return Smallest(maximum / 100 - 1, 6);
    return -1;
}

// 0x8015DFD4 (1128 bytes)
void CPowerBar::Update(float time) {
    CJinxedGame* game = _g_JinxedGame;
    CLevel* level = TopmostLevel__5CGameCFUiii(game, 1, 0, 0);
    if (level == 0) return;

    int power = game->VexxPowerLevel();
    int maximum = game->VexxPowerLimit();
    bool wasFull = m_flashTime > 0.0f;
    bool isFull = game->VexxPowerLevel() >= game->VexxPowerLimit();

    int collected = game->GameHistory()->m_player->m_powerToCollect.m_value;
    int gain = collected - m_collected;
    int before = m_collected;
    m_collected = collected;
    if (collected > 0) {
        if (before <= 0) m_total = 0;
        m_totalAlpha = 3.0f;
        if (ActorCount(&level->m_powerActors) == 0) {
            game->GameHistory()->m_player->m_powerToCollect.Reset();
            m_collected = 0;
        }
    } else {
        m_totalAlpha -= time;
    }
    if (gain > 0) {
        fn_8015EDB0(gain);
        game->SetVexxPowerLevel(game->VexxPowerLevel() + gain);
    }
    fn_8015ECD8(time);

    int lastBar = LastBar(m_maximum);
    int newLastBar = LastBar(maximum);
    if (newLastBar > lastBar && newLastBar <= 5) {
        for (int i = lastBar + 1; i <= newLastBar; ++i)
            m_pulses[i] = 0.02f;
    }
    m_power = power;
    m_maximum = maximum;

    if (!isFull) {
        m_flashTime = 0.0f;
    } else if (!wasFull) {
        m_flashTime = 0.9f;
    } else {
        m_flashTime -= time;
        while (m_flashTime <= 0.0f)
            m_flashTime += 0.9f;
    }

    bool hides = m_timeToHide > 0.0f;
    m_timeToHide -= time;
    m_stateTime += time;
    switch (m_state) {
    case kHidden:
        if (!hides) {
            m_slide = 0.0f;
            m_state = kSlidingIn;
            m_stateTime = 0.0f;
        }
        break;
    case kSlidingIn:
        if (hides) {
            m_state = kSlidingOut;
            m_slide = 1.0f - m_slide;
            m_stateTime = m_slide * m_slideOutTime;
        } else if (m_stateTime >= m_slideInTime) {
            m_state = kShown;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        } else {
            m_slide = m_stateTime / m_slideInTime;
        }
        break;
    case kShown:
        if (!hides) {
            m_stateTime = 0.0f;
        } else {
            m_state = kSlidingOut;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        }
        break;
    case kSlidingOut:
        if (!hides) {
            m_state = kSlidingIn;
            m_stateTime = m_slide * m_slideInTime;
        } else if (m_stateTime >= m_slideOutTime) {
            m_slide = 0.0f;
            m_state = kHidden;
            m_stateTime = 0.0f;
        } else {
            m_slide = 1.0f - m_stateTime / m_slideOutTime;
        }
        break;
    }

    for (float* pulse = m_pulses; pulse != m_pulses + 6; pulse++) {
        if (*pulse < 1.0f) *pulse = SmallestFloat(*pulse + time / 0.58f, 1.0f);
    }
}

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
    if (_g_Game->m_camera && (Flags__6CLevelCFv(_g_Game->m_camera) & 1)) {
        visible = true;
    }
    return visible;
}

// 0x8015E43C (1360 bytes): draws the bars, the gains that float up from them, and the total
void CPowerBar::Render() {
    if (!IsVisible() || !m_state) {
        return;
    }
    float x = Ease(m_hiddenPlace.x, m_shownPlace.x, m_slide);
    float y = Ease(m_hiddenPlace.y, m_shownPlace.y, m_slide);
    int bars = Smallest(m_maximum / 100, 6);
    float alpha = 1.0f;
    if (m_flashTime > 0.0f) {
        alpha *= Clamp(x_cos__Ff(m_flashTime / 0.9f * 6.2831855f) * 0.4f + 0.6f, 0.0f, 1.0f);
    }
    for (int i = 0; i < bars; i++) {
        float barX = x + i * -0.06f;
        SetPosition(barX, y);
        int power = Clamp(m_power - i * 100, 0, 100);
        float fill = power / 100.0f;
        float pulse = m_pulses[i];
        float scale = 1.0f;
        if (pulse < 1.0f) {
            scale = pulse + x_sin__Ff(pulse * 3.1415927f);
        }
        SetScale(scale, scale);
        DrawTexture(1.0f);
        if (power > 0) {
            m_fill->SetScale(fill * 2.21f * scale, scale * 0.8f);
            m_fill->SetPosition(barX + 0.04f, y + -0.001f);
            m_fill->DrawTexture(alpha);
        }
        y += 0.0f;
    }
    for (CGain* it = m_gains; it != m_gains + m_gainCount; ++it) {
        float scaleX = Ease(0.7f, 0.88f, it->m_time);
        float scaleY = Ease(0.3f, 0.12f, it->m_time);
        float gainX = it->m_time * -2.9f + 3.0f;
        float gainY = it->m_time * -3.05f + 3.2f;
        float gainAlpha = 1.0f - it->m_time;
        char text[24];
        x_sprintf__FPcPCce(text, "+%i", it->m_amount);
        fn_8015E98C(text, _g_Game->m_camera, gainX, gainY, scaleX, scaleY, gainAlpha);
    }
    if (m_totalAlpha > 0.0f && m_total > 0) {
        float totalAlpha = Clamp(m_totalAlpha, 0.0f, 1.0f);
        char text[24];
        x_sprintf__FPcPCce(text, "%i", m_total);
        fn_8015E98C(text, _g_Game->m_camera, 1.7f, 1.5f, 0.88f, 0.12f, totalAlpha);
    }
}

// 0x8015E98C (696 bytes): fn_8015C890 of another part of the screen is the same.
void CPowerBar::fn_8015E98C(const char* string, const CCamera* camera, float scaleX, float scaleY, float x, float y, float alpha) {
    CFont* font = _g_Game->m_text->m_large->m_font;
    int length = x_strlen__FPCc(string);
    const char* end = string + length;
    float width = _g_Game->ScreenWidth();
    float height = _g_Game->ScreenHeight();
    float sx = scaleX * width / 640.0f;
    float sy = scaleY * height / 480.0f;
    float advance = m_digitWidth * sx * 0.7f;
    float left = x * width;
    float top = y * height;
    CTextParams params;
    params.SetScale(sx, sy);
    params.SetCamera(camera);
    float shadowX = sx + sx;
    float shadowY = sy + sy;
    char text[2];
    text[1] = 0;
    for (int pass = 1; pass <= 2; pass++) {
        float penX = left;
        if (pass == 1) {
            params.SetColor(Color(0, 0, 0));
            params.ClearEdge();
        } else {
            params.SetColor(Color(255, 255, 255));
            params.SetEdge(Color(200, 200, 100));
        }
        params.m_edge.a = params.m_color.a = (unsigned char)(alpha * 255.99f);
        for (const char* p = end - 1; p >= string; p--) {
            unsigned char c = *p;
            if (c != ' ') {
                text[0] = c;
                params.m_x = penX;
                params.m_y = top;
                if (pass == 1) {
                    params.m_x = penX + shadowX;
                    params.m_y = top + shadowY;
                }
                PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            }
            penX -= advance;
        }
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80275860[] = "Blocking on an async load for CRC=%x.\n";

// The constants of the separate copy of ResetPulses. Retail kept them, but not the copy itself: nothing calls it.
extern "C" const float lbl_80275888[] = {0.0f, 0.01f};

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8015EC44, and 0x8015EE54 at the end of the file

// 0x8015EC6C - 0x8015EE54: small functions. Retail has them behind the static initializer, as inline functions.
inline CPowerBar::~CPowerBar() { delete m_fill; }

inline void CPowerBar::fn_8015ECD8(float time) {
    for (CGain* gain = m_gains; gain != m_gains + m_gainCount; ++gain) {
        gain->m_time += time / 0.7f;
        if (gain->m_time >= 1.0f) {
            m_total += gain->m_amount;
            CopyGains(gain + 1, m_gains + m_gainCount, gain);
            m_gainCount--;
            --gain;
        }
    }
}

inline void CPowerBar::fn_8015EDB0(int amount) {
    if (m_gainCount < 3) {
        CopyGainsBackward(m_gains, m_gains + m_gainCount, m_gains + m_gainCount + 1);
        m_gains[0].m_amount = amount;
        m_gains[0].m_time = 0.0f;
        m_gainCount++;
    } else {
        m_gains[0].m_amount += amount;
    }
}

inline void CPowerBar::fn_8015EE2C(float time) {
    if (time < 0.0f)
        m_timeToHide = 1e30f;
    else
        m_timeToHide = time;
}
