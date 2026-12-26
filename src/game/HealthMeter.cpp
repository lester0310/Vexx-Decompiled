// Vexx (GJXP51) - CHealthMeter: the health of Vexx as up to six wedges, the number of lives and a marker that shows a time
// Range: 0x8015AB70 - 0x8015C578 (6664 bytes, 15 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80275180-0x802753C0, so the strings and float constants must stay literals.
#pragma implementation "health_meter.hpp"
#include "game/health_meter.hpp"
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

    char unknown0[164];
    CTextResources* m_text;  // 164
};

struct CActorHealth {
    int unknown0;
    float m_health;         // 4
    float m_maximumHealth;  // 8
};
class CPlayerObject {
public:
    int LivesLeft();
    float Health() const { return m_health ? m_health->m_health : 0.0f; }
    float MaximumHealth() const { return m_health ? m_health->m_maximumHealth : 0.0f; }

    char unknown0[512];
    CActorHealth* m_health;     // 512
    char unknown516[1572];
    float m_markerTime;         // 2088: the whole time of the marker. player.hpp calls it m_drowningTimer
    int unknown2092;
    float m_markerTimeLeft;     // 2096
};
class CJinxedGame {
public:
    CPlayerObject* Player() const;
    int AnyTextMessagesPending();  // AnyTextMessagesPending__11CJinxedGameFv

    CLevel* m_level;  // 0
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275180[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802751AC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802751C8[] = "Filename not saved in release builds.";
}

// How the last wedge flashes when Vexx has little health
struct FlashStep {
    float m_time;
    float m_alpha;
    int m_isLit;  // INFERRED: nothing reads it
};
extern "C" const FlashStep m_stages__12CHealthMeter[4] = {{0.0f, 0.0f, 0}, {0.25f, 1.0f, 1}, {0.15f, 0.6f, 1}, {0.3f, 0.0f, 0}};
extern "C" const float lbl_80275220[] = {3.0f};  // INFERRED: a named constant; the functions have their own copies

extern "C" {
extern CGame* _g_Game;
extern CJinxedGame* _g_JinxedGame;
extern const char HealthMeterFrame__13ResourceNames[];  // the names of the pictures
extern const char HealthMeterGem__13ResourceNames[];
extern const char lbl_80274420[];

void* __nw__FUi(unsigned int size);
float x_cos__Ff(float);
float x_sin__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_frand__Fff(float low, float high);
int x_sprintf__FPcPCce(char*, const char*, ...);
int x_strlen__FPCc(const char*);
float Width__5CFontCFPCc(const CFont*, const char*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(CFont*, const char*, const CTextParams&);

// Functions of the standard templates
const int& Smallest(const int& a, const int& b) __asm__("min_i___5x_stdFRCiRCi");
const float& SmallestFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
const float& LargestFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
}

// 0x8015AB70 (120 bytes)
CHealthMeter::CHealthMeter() : CScreenSprite(1), m_wedge(0), m_marker(0) {
    Initialize();
    LoadTextures();
}

// 0x8015ABE8 (576 bytes)
void CHealthMeter::Initialize() {
    m_flashStep = 0;
    m_flashTime = 0.0f;
    m_flashAlpha = 0.0f;
    m_changeTime = 0.0f;
    m_health = 0.0f;
    m_lives = 0;
    m_livesTime = 1.0f;
    m_markerTime = 1.0f;
    m_markerIsActive = 0;
    m_livesAlpha = 0.0f;
    m_alignment = 4;
    m_hiddenPlace.x = -0.142f;
    m_hiddenPlace.y = 0.842f;
    m_shownPlace.Set(0.142f, 0.842f);
    m_slideInTime = 0.2f;
    m_slideOutTime = 1.0f;
    m_showTime = 3.0f;
    m_stateTime = 0.0f;
    m_state = kSlidingIn;
    m_slide = 0.0f;
    m_livesOffset.x = 0.01501f;
    m_livesOffset.y = -0.062410004f;
    m_trailCount = 0;
    m_markerIsDrawn = 0;
    m_timeToTrail = 0.0f;
    m_timeToHide = 0.0f;
    m_isShown = 0;
    m_markerPlace = 0.0f;
    m_timeLeft = 0.0f;
    m_shake.x = 0.0f;
    m_isAlsoShown = 0;
    m_shake.y = 0.0f;
    m_wedges[5].m_offset.Set(-0.037920002f, -0.04424f);
    m_wedges[4].m_offset.Set(-0.04977f, -0.01185f);
    m_wedges[3].m_offset.Set(-0.04345f, 0.02765f);
    m_wedges[2].m_offset.Set(-0.018170001f, 0.05767f);
    m_wedges[1].m_offset.Set(0.0158f, 0.056090005f);
    m_wedges[0].m_offset.Set(0.04187f, 0.02291f);
    m_wedges[5].m_scale = 0.55f;
    m_wedges[4].m_scale = 0.61f;
    m_wedges[3].m_scale = 0.71f;
    m_wedges[2].m_scale = 0.8f;
    m_wedges[1].m_scale = 0.92f;
    m_wedges[0].m_scale = 1.0f;
    SetPosition(m_shownPlace.x, m_shownPlace.y);
    m_digitWidth = Width__5CFontCFPCc(_g_Game->m_text->m_large->m_font, "3");
    SetScale(0.79f, 0.79f);
}

static inline void Replace(CScreenSprite*& sprite, CScreenSprite* other) {
    delete sprite;
    sprite = other;
}

// 0x8015AE28 (320 bytes)
void CHealthMeter::LoadTextures() {
    Load(0, HealthMeterFrame__13ResourceNames);
    m_index = 0;

    Replace(m_wedge, new CScreenSprite(1));
    m_wedge->m_alignment = 4;
    m_wedge->Load(0, HealthMeterGem__13ResourceNames);
    m_wedge->m_index = 0;

    Replace(m_marker, new CScreenSprite(1));
    m_marker->m_alignment = 4;
    m_marker->Load(0, lbl_80274420);
    m_marker->m_index = 0;
}

static inline float Clamp(float value, float low, float high) {
    return value <= low ? low : value >= high ? high : value;
}

static inline void SetFlashStep(CHealthMeter& meter, int step) {
    meter.m_flashStep = step;
    meter.m_flashTime = m_stages__12CHealthMeter[step].m_time;
}

// 0x8015AF68 (1740 bytes)
void CHealthMeter::Update(float time) {
    CPlayerObject* player = _g_JinxedGame->Player();
    m_isVisible = 0;
    float health = player ? Clamp(player->Health(), 0.0f, player->MaximumHealth()) : 0.0f;
    int lives = player ? player->LivesLeft() : 0;
    int markerIsActive = 0;
    if (player && player->m_markerTimeLeft > 0.0f) markerIsActive = 1;
    int healthChanges = health != m_health;
    int livesChange = lives != m_lives;

    if (m_livesTime < 1.0f) m_livesTime = SmallestFloat(1.0f, m_livesTime + time / 0.3f);
    if (time > 0.0f) m_livesAlpha = Clamp(m_livesAlpha + time, 0.0f, 1.0f);

    m_markerPlace = 0.0f;
    vector2& shake = m_shake;
    shake.x = shake.y = 0.0f;
    if (markerIsActive) {
        if (m_markerIsActive) {
            if (m_markerTime < 1.0f) m_markerTime = SmallestFloat(1.0f, m_markerTime + (time + time));
        } else {
            m_markerTime = 0.0f;
        }
        float total = 0.0f;
        if (GetDrowningInfo(m_timeLeft, total)) {
            m_markerPlace = m_timeLeft / total;
            if (m_timeLeft <= 2.0f) m_shake.Set(x_frand__Fff(-0.005f, 0.005f), x_frand__Fff(-0.005f, 0.005f));
        }
    }

    if (player && player->Health() > 0.0f) {
        if (health > 1.0f) {
            if (m_flashStep != 0) {
                SetFlashStep(*this, 0);
            }
        } else {
            if (m_flashStep == 0) {
                SetFlashStep(*this, 1);
            }
            m_flashTime -= time;
            if (m_flashTime <= 0.0f) {
                int next = 0;
                switch (m_flashStep) {
                case 1:
                    next = 2;
                    break;
                case 2:
                    next = 3;
                    break;
                case 3:
                    next = 1;
                    break;
                }
                SetFlashStep(*this, next);
            }
            m_flashAlpha = m_stages__12CHealthMeter[m_flashStep].m_alpha * x_sin__Ff(m_flashTime * 3.1415927f / m_stages__12CHealthMeter[m_flashStep].m_time);
        }
        if (lives != m_lives) m_livesTime = 0.0f;
        if (health != m_health || lives != m_lives) {
            m_health = health;
            m_lives = lives;
            m_changeTime = 3.0f;
            m_isVisible = 1;
        } else if (m_changeTime > 0.0f) {
            m_isVisible = 1;
            m_changeTime -= time;
            if (m_changeTime < 0.0f) m_changeTime = 0.0f;
        }
        m_isVisible = m_isVisible || m_health == 1.0f;
    } else {
        m_isVisible = 1;
        m_health = 0.0f;
        SetFlashStep(*this, 0);
    }

    m_stateTime += time;
    int shows = healthChanges || livesChange || m_isShown || markerIsActive || m_isAlsoShown;
    int hides = m_timeToHide > 0.0f;
    m_timeToHide -= time;
    switch (m_state) {
    case kHidden:
        if (shows && !hides) {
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
        if (shows && !hides) {
            m_stateTime = 0.0f;
        } else if (m_stateTime >= m_showTime || hides) {
            m_state = kSlidingOut;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        }
        break;
    case kSlidingOut:
        if (shows && !hides) {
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

    if (!shows) {
        m_trailCount = 0;
        m_markerIsDrawn = 0;
    } else {
        UpdateBubbles(time);
    }
    m_markerIsActive = markerIsActive;
}

static inline bool HasMarker(const CScreenSprite* marker) {
    bool has = true;
    if (!marker) has = false;
    return has;
}

// Turns 0-1 into an eased 0-1.
static inline float Smooth(float t) {
    return (1.0f - x_cos__Ff(t * 3.1415927f)) * 0.5f;
}

static inline float Ease(float from, float to, float t) {
    return Smooth(t) * (to - from) + from;
}

// 0x8015B634 (1544 bytes)
void CHealthMeter::Render() {
    if (m_state == kHidden)
        return;

    float x = Ease(m_hiddenPlace.x, m_shownPlace.x, m_slide) + m_shake.x;
    float y = Ease(m_hiddenPlace.y, m_shownPlace.y, m_slide) + m_shake.y;
    SetPosition(x, y);
    DrawTexture(1.0f);

    int count = Smallest((int)m_health, 6);
    for (int i = 0; i < count; i++) {
        const CWedge& wedge = m_wedges[i];
        m_wedge->SetPosition(x + wedge.m_offset.x, y + wedge.m_offset.y);
        float scale = wedge.m_scale * 0.79f;
        m_wedge->SetScale(scale, scale);
        Color tint(255, (i + 1) * 255 / 6, 0, 255);
        m_wedge->SetColor(tint);
        bool flash = m_health == 1.0f && i == 0;
        m_wedge->DrawTexture(flash ? m_flashAlpha : 1.0f);
    }

    if (m_livesAlpha > 0.0f && !_g_JinxedGame->AnyTextMessagesPending()) {
        CJinxedGame* game = _g_JinxedGame;
        CPlayerObject* player = game->Player();
        int lives = player ? player->LivesLeft() : 0;

        const float fromX = 0.25f;
        const float fromY = 0.45f;
        float targetX = m_livesOffset.x + x;
        float targetY = m_livesOffset.y + y;
        float livesX = Ease(fromX, targetX, m_livesTime);
        float livesY = Ease(fromY, targetY, m_livesTime);
        float scale = Ease(8.0f, 0.9f, m_livesTime);
        float alpha = Ease(0.0f, 1.0f, m_livesTime) * m_livesAlpha;
        if (alpha > 0.0f) {
            char text[16];
            x_sprintf__FPcPCce(text, "%i", lives);
            RenderNumber(text, game->m_level, scale, scale, livesX, livesY, alpha);
        }
    } else {
        m_livesAlpha = 0.0f;
    }

    if (HasMarker(m_marker) && m_markerIsActive) {
        // 0.09 by 0.12 at the 0.79 scale of the meter (0.0711f alone is one bit below the retail constant).
        const float radiusX = 0.79f * 0.09f;
        const float radiusY = 0.79f * 0.12f;
        float angle = m_markerPlace * -6.2831855f;
        float offsetX = x_cos__Ff(angle) * radiusX;
        float offsetY = x_sin__Ff(angle) * radiusY;
        float markerX = x + offsetX;
        float markerY = y + offsetY;
        float scale = 1.0f;
        float alpha = 0.98f;
        if (m_markerTime < 1.0f) {
            markerX += Ease(0.0f, 0.0f, m_markerTime);
            markerY += Ease(0.0f, 0.0f, m_markerTime);
            scale = Ease(8.0f, 1.0f, m_markerTime);
            alpha = Ease(0.0f, 0.98f, m_markerTime);
        }
        m_markerOffset.x = offsetX;
        m_markerOffset.y = offsetY;
        m_marker->SetPosition(markerX, markerY);
        m_marker->SetScale(scale * 0.96f, scale * 1.2f);
        m_marker->DrawTexture(alpha);

        for (int i = 0; i < m_trailCount; i++) {
            CTrailItem& item = m_trail[i];
            m_marker->SetPosition(x + item.m_offset.x, y + item.m_offset.y);
            m_marker->SetScale(item.m_scale * 0.6f, item.m_scale * 0.75f * 0.8f);
            m_marker->DrawTexture(item.m_alpha * 0.98f);
        }
        m_markerIsDrawn = 1;
    }
}

// 0x8015BC3C (504 bytes)
void CHealthMeter::UpdateBubbles(float time) {
    CTrailItem* item = m_trail;
    CTrailItem* end = m_trail + m_trailCount;
    while (item != end) {
        item->m_age += time;
        if (item->m_age > 2.0f) {
            for (CTrailItem* next = item + 1; next != end; ++next) next[-1] = *next;
            m_trailCount--;
            end--;
        } else {
            item->m_offset.y -= time * item->m_speed;
            item->m_alpha = LargestFloat(item->m_alpha - item->m_fade * time, 0.001f);
            item->m_scale = LargestFloat(item->m_growth * time + item->m_scale, 0.001f);
            item++;
        }
    }

    int limit = m_timeLeft <= 2.0f ? 15 : 10;
    if (m_markerIsDrawn && m_trailCount < limit) {
        if (m_timeToTrail <= 0.0f || m_timeLeft <= 1.0f)
            StartNewBubble();
        else
            m_timeToTrail -= time;
    }
}

// 0x8015BE34 (724 bytes)
void CHealthMeter::StartNewBubble() {
    float total = 0.0f;
    if (!HasMarker(m_marker)) return;
    if (!GetDrowningInfo(m_timeLeft, total)) return;

    CTrailItem& item = m_trail[m_trailCount];
    ++m_trailCount;
    float age = x_frand__Fff(0.2f, 0.4f);
    age += age;
    age *= 2.0f - m_markerPlace;
    item.m_age = age;
    if (m_timeLeft < 0.5f) item.m_age += age;

    if (m_timeLeft >= 2.0f) {
        item.m_offset = m_markerOffset;
    } else {
        float angle = x_frand__Fff(4.712389f, 6.2831855f);
        float distance = x_frand__Fff(0.05f, 0.07f);
        float sine, cosine;
        x_sincos__FfRfRf(angle, sine, cosine);
        item.m_offset.Set(distance * cosine, distance * sine);
    }
    item.m_offset.y += x_frand__Fff(-0.015f, 0.015f);
    item.m_offset.x += x_frand__Fff(-0.015f, 0.015f);

    if (m_timeLeft <= 2.0f)
        item.m_scale = x_frand__Fff(0.8f, 1.1f);
    else
        item.m_scale = (1.0f - m_markerPlace) * 0.5f + x_frand__Fff(0.1f, 0.4f);
    item.m_alpha = 0.9f;
    item.m_fade = item.m_alpha / ((2.0f - item.m_age) * 1.5f);
    item.m_growth = x_frand__Fff(0.2f, 0.5f);
    item.m_speed = x_frand__Fff(0.05f, 0.16f) * (2.0f - m_markerPlace);

    float rate = 60.0f / total;
    if (m_timeLeft <= 2.0f)
        m_timeToTrail = 0.001f;
    else
        m_timeToTrail = LargestFloat(1.0f / rate * (m_markerPlace + 0.2f), 0.01f);
}

// 0x8015C108 (636 bytes): draws the text from right to left, first its shadow
void CHealthMeter::RenderNumber(const char* text, const CLevel* level, float scaleX, float scaleY, float x, float y, float alpha) const {
    CFont* font = _g_Game->m_text->m_large->m_font;
    int length = x_strlen__FPCc(text);
    const char* end = text + length;
    float width = _g_Game->ScreenWidth();
    float height = _g_Game->ScreenHeight();
    float sx = scaleX * width / 640.0f;
    float sy = scaleY * height / 480.0f;
    float advance = m_digitWidth * sx * 0.7f;
    float right = x * width + (length - 2.0f) * advance * 0.5f;
    float top = y * height;
    CTextParams params;
    params.m_flags = 37;
    params.m_camera = reinterpret_cast<const CCamera*>(level);
    params.m_scaleX = sx;
    params.m_scaleY = sy;
    Color color;
    float shadowX = sx + sx;
    float shadowY = sy + sy;
    char letter[2];
    letter[1] = 0;
    for (int pass = 1; pass <= 2; pass++) {
        float penX = right;
        if (pass == 1)
            color.Set(0, 0, 0);
        else
            color.Set(255, 255, 255);
        params.m_color = color;
        params.m_color.a = (unsigned char)(alpha * 255.99f);
        for (const char* p = end - 1; p >= text; p--) {
            unsigned char c = *p;
            if (c != ' ') {
                letter[0] = c;
                params.m_x = penX;
                params.m_y = top;
                if (pass == 1) {
                    params.m_x += shadowX;
                    params.m_y += shadowY;
                }
                PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, letter, params);
            }
            penX -= advance;
        }
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80275388[] = "Blocking on an async load for CRC=%x.\n";

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8015C384, and 0x8015C54C at the end of the file

// 0x8015C3AC - 0x8015C54C: small functions. Retail has them behind the static initializer, as inline functions.
inline CHealthMeter::~CHealthMeter() {
    delete m_marker;
    delete m_wedge;
}

inline int CHealthMeter::GetDrowningInfo(float& left, float& total) const {
    CPlayerObject* player = _g_JinxedGame->Player();
    left = player ? player->m_markerTimeLeft : 0.0f;
    total = player ? player->m_markerTime : 0.0f;
    return left > 0.0f && total > 0.0f;
}

inline void CHealthMeter::Dismiss() {
    m_isShown = 0;
    m_isAlsoShown = 0;
    m_timeToHide = 0.1f;
}

inline void CHealthMeter::Show(int isForced) {
    if (isForced || m_timeToHide <= 0.0f) {
        m_isShown = 1;
        m_timeToHide = 0.0f;
        m_isAlsoShown = 0;
    }
}

inline void CHealthMeter::LockOn() {
    m_isAlsoShown = 1;
    m_timeToHide = 0.0f;
}
