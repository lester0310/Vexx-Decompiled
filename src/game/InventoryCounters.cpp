// Vexx (GJXP51) - CInventoryCounter and the counters of shards, fragments and hearts
// Range: 0x8015C578 - 0x8015D128 (2992 bytes, 20 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x802753C0-0x802754F8, so the strings and float constants must stay literals.
#pragma implementation "inventory_counters.hpp"
#include "game/inventory_counters.hpp"
#include "game/text_params.hpp"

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
class CJinxedGame {
public:
    int CurrentShards();  // the number of shards
    int CurrentFragments();  // the number of fragments
    int GetTotalHeartsCollected();  // the number of hearts
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802753C0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802753EC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275408[] = "Filename not saved in release builds.";

extern CGame* _g_Game;
extern CJinxedGame* _g_JinxedGame;
extern const char RedShardCounter__13ResourceNames[];  // the names of the pictures
extern const char RedSoulJarCounter__13ResourceNames[];
extern const char HeartCounter__13ResourceNames[];

float x_cos__Ff(float);
int x_sprintf__FPcPCce(char*, const char*, ...);
int x_strlen__FPCc(const char*);
float Width__5CFontCFPCc(const CFont*, const char*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(CFont*, const char*, const CTextParams&);
}

// 0x8015C578 (304 bytes)
CInventoryCounter::CInventoryCounter(const char* fileName) : CScreenSprite(1), m_value(-1) {
    m_alignment = 4;
    if (fileName != 0) {
        CScreenSprite::Load(0, fileName);
        m_index = 0;
    }
    m_hiddenPlace.x = -0.13f;
    m_hiddenPlace.y = 0.35f;
    m_shownPlace.x = 0.13f;
    m_shownPlace.y = 0.35f;
    m_slideInTime = 0.2f;
    m_slideOutTime = 1.0f;
    m_showTime = 3.0f;
    m_stateTime = 0.0f;
    m_state = kSlidingIn;
    m_slide = 0.0f;
    m_changeTime = 1.0f;
    m_timeToHide = 0.0f;
    unknown136 = 0;
    CScreenSprite::SetScale(0.8f, 0.8f);
    m_digitWidth = Width__5CFontCFPCc(_g_Game->m_text->m_large->m_font, "3");
    CScreenSprite::SetPosition(m_shownPlace.x, m_shownPlace.y);
}

// 0x8015C6A8 (488 bytes)
void CInventoryCounter::Update(float time) {
    int value = ValueToShow();
    int grows = value > m_value;
    m_value = value;

    int hides = m_timeToHide > 0.0f;
    m_timeToHide -= time;
    m_stateTime += time;
    switch (m_state) {
    case kHidden:
        if (!hides) {
            m_state = kSlidingIn;
            m_slide = 0.0f;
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
            m_state = kHidden;
            m_slide = 0.0f;
            m_stateTime = 0.0f;
        } else {
            m_slide = 1.0f - m_stateTime / m_slideOutTime;
        }
        break;
    }

    if (grows)
        m_changeTime = 0.0f;
    else if (m_changeTime < 1.0f)
        m_changeTime += time / 0.4f;
}

// 0x8015C890 (764 bytes): like RenderCounterValueAsText__9CPowerBarFPCcPC7CCamerafffff of the power bar, but the text is in the middle
// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
void CInventoryCounter::RenderCounterValueAsText(const char* string, const CCamera* camera, float scaleX, float scaleY, float x, float y, float alpha) {
    CFont* font = _g_Game->m_text->m_large->m_font;
    int length = x_strlen__FPCc(string);
    float width = _g_Game->ScreenWidth();
    float height = _g_Game->ScreenHeight();
    float sx = scaleX * width / 640.0f;
    float sy = scaleY * height / 480.0f;
    float advance = m_digitWidth * sx * 0.7f;
    x = x * width;
    float right = x + (length - 2.0f) * advance * 0.5f;
    float top = y * height;
    CTextParams params;
    params.SetScale(sx, sy);
    params.SetCamera(camera);
    float shadowX = sx + sx;
    float shadowY = sy + sy;
    const char* end = string + length;
    char text[2];
    text[1] = 0;
    for (int pass = 1; pass <= 2; pass++) {
        float penX = right;
        if (pass == 1) {
            params.SetColor(Color(0, 0, 0));
            params.ClearEdge();
        } else {
            params.SetColor(Color(255, 255, 255));
            params.SetEdge(Color(250, 200, 10));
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

static inline float Ease(float from, float to, float t) {
    float eased = (1.0f - x_cos__Ff(t * 3.14159265f)) * 0.5f;
    return eased * (to - from) + from;
}

// 0x8015CB8C (528 bytes)
void CInventoryCounter::Render() {
    if (m_state == kHidden) return;

    float x = Ease(m_hiddenPlace.x, m_shownPlace.x, m_slide);
    float y = Ease(m_hiddenPlace.y, m_shownPlace.y, m_slide);
    SetPosition(x, y);
    DrawTexture(1.0f);

    float alpha = 1.0f;
    float numberX = x;
    float numberY = y;
    float scaleX, scaleY;
    float restY = 0.0f;
    if (m_changeTime < 1.0f) {
        numberX += Ease(0.04f, 0.01f, m_changeTime);
        numberY += Ease(0.04f, restY, m_changeTime);
        scaleX = Ease(2.0f, 1.0f, m_changeTime);
        scaleY = Ease(2.0f, 1.0f, m_changeTime);
        alpha = m_changeTime;
    } else {
        numberX += 0.01f;
        numberY += restY;
        scaleX = 1.0f;
        scaleY = 1.0f;
    }
    char text[16];
    x_sprintf__FPcPCce(text, "%i", m_value);
    RenderCounterValueAsText(text, _g_Game->m_camera, scaleX, scaleY, numberX, numberY, alpha);
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_802754A0[] = "Blocking on an async load for CRC=%x.\n";

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8015CD9C, and 0x8015D0FC at the end of the file

// 0x8015CDC4 - 0x8015D0FC: small functions. Retail has them behind the static initializer, as inline functions.
inline CInventoryCounter::~CInventoryCounter() {}

// Name INFERRED (not recovered): describes what the code does.
inline void CInventoryCounter::Dismiss(int isNow) {
    unknown136 = 0;
    m_timeToHide = 0.1f;
    if (isNow) {
        m_state = kHidden;
        m_slide = 0.0f;
        m_stateTime = 0.0f;
    }
}

inline void CInventoryCounter::LockOn() { unknown136 = 1; }

inline CShardCounter::CShardCounter() : CInventoryCounter(RedShardCounter__13ResourceNames) {
    m_shownPlace.Set(0.28f, 0.14f);
    CScreenSprite::SetPosition(m_shownPlace.x, m_shownPlace.y);
    m_hiddenPlace.Set(m_shownPlace.x, -0.2f);
}

inline CShardCounter::~CShardCounter() {}

inline int CShardCounter::ValueToShow() { return _g_JinxedGame->CurrentShards(); }

inline void CShardCounter::Render() { CInventoryCounter::Render(); }

inline CFragmentCounter::CFragmentCounter() : CInventoryCounter(RedSoulJarCounter__13ResourceNames) {
    m_shownPlace.Set(0.12f + 0.08f, 0.14f);
    CScreenSprite::SetPosition(m_shownPlace.x, m_shownPlace.y);
    m_hiddenPlace.Set(m_shownPlace.x, -0.2f);
}

inline CFragmentCounter::~CFragmentCounter() {}

inline int CFragmentCounter::ValueToShow() { return _g_JinxedGame->CurrentFragments(); }

inline void CFragmentCounter::Render() { CInventoryCounter::Render(); }

inline CHeartCounter::CHeartCounter() : CInventoryCounter(HeartCounter__13ResourceNames) {
    m_shownPlace.Set(0.12f, 0.14f);
    CScreenSprite::SetPosition(m_shownPlace.x, m_shownPlace.y);
    m_hiddenPlace.Set(m_shownPlace.x, -0.2f);
}

inline CHeartCounter::~CHeartCounter() {}

inline int CHeartCounter::ValueToShow() { return _g_JinxedGame->GetTotalHeartsCollected(); }
