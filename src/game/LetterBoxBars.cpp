// Vexx (GJXP51) - CLetterBoxBars: the two dark bars of a film scene, above and below the picture
// Range: 0x8015D128 - 0x8015D670 (1352 bytes, 9 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x802754F8-0x802755D8, so the strings and float constants must stay literals.
#pragma implementation "letter_box_bars.hpp"
#include "game/letter_box_bars.hpp"

class CGame {
public:
    int ScreenWidth() const;
    int ScreenHeight() const;
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802754F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275524[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275540[] = "Filename not saved in release builds.";

extern CGame* _g_Game;
extern const char LetterBoxPane__13ResourceNames[];  // the name of the usual picture
float x_cos__Ff(float);
}


// 0x8015D128 (316 bytes)
CLetterBoxBars::CLetterBoxBars(const char* fileName) : CScreenSprite(1) {
    if (fileName == 0 || fileName[0] == 0)
        fileName = LetterBoxPane__13ResourceNames;
    vector2& size = m_size;
    m_alignment = 0;
    CScreenSprite::SetScale(1.0f, 1.0f);
    m_state = kHidden;
    m_time = 0.0f;
    m_slideTime = 1.1f;
    size.x = size.y = 0.0f;
    if (CScreenSprite::Load(0, fileName)) {
        m_index = 0;
        int width, height;
        GetSize(width, height);
        size.x = width;
        size.y = height;
    }
}

static inline float Ease(float from, float to, float t) {
    float eased = (1.0f - x_cos__Ff(t * 3.14159265f)) * 0.5f;
    return eased * (to - from) + from;
}

// 0x8015D264 (568 bytes)
void CLetterBoxBars::Render() {
    if (m_state == kHidden) return;
    if (m_size.x == 0.0f) return;

    float shown;
    if (m_state == kSlidingIn)
        shown = m_time / m_slideTime;
    else if (m_state == kSlidingOut)
        shown = 1.0f - m_time / m_slideTime;
    else
        shown = 1.0f;
    SetAlpha(shown);

    float screenWidth = _g_Game->ScreenWidth();
    float screenHeight = _g_Game->ScreenHeight();

    float top = Ease(0.0f, 0.21f, shown);
    SetScale((screenWidth + 1.0f) / m_size.x, screenHeight * 0.21f / m_size.y);
    SetPosition(0.0f, top - 0.21f);
    CScreenSprite::Render();

    float bottom = Ease(0.0f, 0.26f, shown);
    SetScale((screenWidth + 1.0f) / m_size.x, screenHeight * 0.26f / m_size.y);
    SetPosition(0.0f, 1.01f - bottom);
    CScreenSprite::Render();
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_802755A4[] = "Blocking on an async load for CRC=%x.\n";

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8015D49C, and 0x8015D644 at the end of the file

// 0x8015D4C4 - 0x8015D644: small functions. Retail has them behind the static initializer, as inline functions.
inline CLetterBoxBars::~CLetterBoxBars() {}

inline void CLetterBoxBars::Update(float time) {
    m_time += time;
    switch (m_state) {
    case kSlidingIn:
        if (m_time >= m_slideTime) ChangeState(kShown);
        break;
    case kSlidingOut:
        if (m_time >= m_slideTime) ChangeState(kHidden);
        break;
    case kShown:
    case kHidden:
        break;
    }
}

inline void CLetterBoxBars::Show() {
    switch (m_state) {
    case kSlidingIn:
    case kShown:
        break;
    case kSlidingOut:
    case kHidden:
        ChangeState(m_slideTime > 0.0f ? kSlidingIn : kHidden);
        break;
    }
}

inline void CLetterBoxBars::Hide() {
    switch (m_state) {
    case kSlidingOut:
    case kHidden:
        break;
    case kSlidingIn:
    case kShown:
        ChangeState(m_slideTime > 0.0f ? kSlidingOut : kHidden);
        break;
    }
}

inline void CLetterBoxBars::ChangeState(StateType state) {
    if (m_state != state) {
        m_state = state;
        m_time = 0.0f;
    }
}
