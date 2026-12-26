// Vexx (GJXP51) - CCountdownDisplay: a clock on the screen that counts down or up
// Range: 0x801E6E58 - 0x801E86D4 (6268 bytes, 19 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80287298-0x802874B8, so the strings and constants must stay literals.
#pragma implementation "countdown.hpp"
#include "game/countdown.hpp"
#include "game/level.hpp"
#include "game/text_params.hpp"
#include "game/sound_info.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287298[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802872C4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802872E0[] = "Filename not saved in release builds.";
}

struct CFontMetrics {
    char unknown0[524];
    float m_lineHeight;      // 524
};
struct CFont {
    char unknown0[16];
    CFontMetrics* m_metrics; // 16
};
struct CFonts {
    int unknown0;
    CFont** m_fonts;         // 4
};
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CCountdownList* CCountdownDisplay::m_AllCountdowns __attribute__((aligned(8))) = 0;

class CGame {
public:
    int ScreenWidth() const;
    int ScreenHeight() const;

    char unknown0[164];
    CFonts* m_fonts;         // 164
};
struct Allocator {
    Allocator() {}
};
// An x_std::vector<CCountdownDisplay*>. The library has its functions.
struct CCountdownList {
    CCountdownList(const Allocator& allocator);
    ~CCountdownList();
    void push_back(CCountdownDisplay* const& display);
    CCountdownDisplay** erase(CCountdownDisplay** place);
    bool empty() const { return m_last <= m_first; }

    int m_allocator;
    CCountdownDisplay** m_first;
    CCountdownDisplay** m_last;
    CCountdownDisplay** m_end;
};

extern "C" {
extern CGame* _g_Game;

void* __nw__FUi(unsigned int size);
float x_sin__Ff(float);
float x_cos__Ff(float);
int x_strlen__FPCc(const char*);
int x_stricmp__FPCcT0(const char*, const char*);
const char* x_strstr__FPCcT0(const char*, const char*);
const char* x_strchr__FPCcc(const char*, char);
int x_sprintf__FPcPCce(char*, const char* format, ...);
float Width__5CFontCFPCc(const CFont*, const char*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(CFont*, const char*, const CTextParams&);
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char* format, ...);
int SetSoundDistance__7CSoundsFRC10CSoundInfoii(void* sounds, const CSoundInfo&, int, int);
int PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(void* sounds, const CSoundInfo&, CLevel*);
CCountdownDisplay** FindDisplay(CCountdownDisplay** first, CCountdownDisplay** last, CCountdownDisplay* const& display) __asm__("find_PP17CCountdownDisplay_P17CCountdownDisplay___5x_stdFPP17CCountdownDisplayPP17CCountdownDisplayRCP17CCountdownDisplay");
}

// 0x801E6E58 (216 bytes)
void CCountdownDisplay::CSlideInBehaviour::Update(float time) {
    m_stateTime += time;
    switch (m_state) {
    case kHidden: {
        // INFERRED: nothing reads this. The constant 0 comes before 1 in retail, so something here used it first and left no code.
        float slide = 0.0f;
        break;
    }
    case kSlidingIn:
        if (m_stateTime >= m_slideInTime) {
            m_state = kShown;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        } else {
            m_slide = m_stateTime / m_slideInTime;
        }
        break;
    case kShown:
        if (m_stateTime >= m_showTime) {
            m_state = kSlidingOut;
            m_slide = 1.0f;
            m_stateTime = 0.0f;
        }
        break;
    case kSlidingOut:
        if (m_stateTime >= m_slideOutTime) {
            m_state = kHidden;
            m_slide = 0.0f;
            m_stateTime = 0.0f;
        } else {
            m_slide = 1.0f - m_stateTime / m_slideOutTime;
        }
        break;
    }
}

static inline bool HasSprite(const CCountdownDisplay* display) {
    bool has = true;
    if (!display->m_sprite) has = false;
    return has;
}
static inline bool IsSet(const safe_ptr<CActor>& pointer) {
    bool isSet = true;
    if (!pointer.target_8) isSet = false;
    return isSet;
}

// 0x801E6F30 (1056 bytes)
CCountdownDisplay::CCountdownDisplay(float startTime, const char* name, CActor* owner, float rate, const char* fileName, const CSoundInfo* sound)
    : m_sprite(0) {
    bool countsDown = rate > 0.0f;
    m_countdownName = name;
    m_startTime = startTime;
    if (countsDown)
        m_time = startTime;
    else
        m_time = 0.0f;
    m_owner.link(owner);
    m_rate = rate;
    m_sound = sound;
    m_isPaused = 0;
    m_state = kAppearing;
    m_isInGhostShip = 0;
    m_shownNumber = -1;
    m_pulse = m_alpha = 0.0f;
    AddToGlobalList(this);
    unknown115 = 2;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
    if (fileName && *fileName) {
        CScreenSprite* sprite = new CScreenSprite(1);
        delete m_sprite;
        m_sprite = sprite;
        if (sprite->Load(0, fileName)) {
            m_sprite->m_index = 0;
            m_sprite->m_alignment = 0;
            m_sprite->m_isInCamera = 0;
            m_sprite->SetScale(1.25f, 1.2f);
            int width, height;
            m_sprite->GetCurrentSize(width, height);
            float partX = (float)width * 1.25f / 640.0f;
            float partY = (float)height * 1.2f / 480.0f;
            m_slideIn.m_hiddenPlace.Set(partX + 1.0f + 0.02f, 0.92f - partY);
            m_slideIn.m_shownPlace.x = 1.0f - partX;
            m_slideIn.m_shownPlace.y = m_slideIn.m_hiddenPlace.y;
        }
        m_slideIn.Show();
    }
    CFont* font = _g_Game->m_fonts->m_fonts[1];
    m_digitWidth = Width__5CFontCFPCc(font, "3");
    m_pointWidth = Width__5CFontCFPCc(font, ".");
    SetRenderOrder(112);
}

// In a struct, because GCC would keep a second copy of a plain array.
struct LevelName {
    char m_text[20];
};
extern "C" const LevelName lbl_80287354 = {"inside_ghost_ship"};

// 0x801E7350 (516 bytes)
void CCountdownDisplay::UpdateState(float time) {
    switch (m_state) {
    case kAppearing:
        if (HasSprite(this) && m_slideIn.m_state <= 0)
            m_slideIn.Show();
        if (!m_sprite || m_slideIn.m_state == 2) {
            m_alpha += time / 0.3f;
            if (m_alpha >= 1.0f) {
                m_alpha = 1.0f;
                m_state = kRunning;
            }
        }
        break;
    case kRunning:
        m_pulse -= time;
        break;
    case kDisappearing:
        if (m_alpha > 0.0f) {
            m_alpha -= time / 0.3f;
            if (m_alpha <= 0.0f)
                m_alpha = 0.0f;
        } else if (!m_sprite || m_slideIn.m_state == 0) {
            End();
        } else if (m_slideIn.m_state != 3) {
            m_slideIn.Hide();
        }
        break;
    }
}

// 0x801E7554 (976 bytes)
int CCountdownDisplay::BuildText(char* text) {
    char* out = text;
    int number;
    switch (m_format.m_decimals) {
    case 0:
        number = (int)(m_time + 0.99f);
        break;
    case 1:
        number = (int)(m_time * 10.0f + 0.5f) / 10;
        break;
    case 2:
        number = (int)(m_time * 100.0f + 0.5f) / 100;
        break;
    default:
        number = (int)(m_time * 1000.0f + 0.5f) / 1000;
        break;
    }
    if (m_format.m_hasMinutes) {
        int minutes = number / 60;
        number -= minutes * 60;
        if (m_format.m_hasZeros) {
            switch (m_format.m_digits) {
            case 0:
            case 1:
            case 2:
            case 3:
                out += x_sprintf__FPcPCce(out, "%i:%02i", minutes, number);
                break;
            default:
                out += x_sprintf__FPcPCce(out, "%02i:%02i", minutes, number);
                break;
            }
        } else {
            switch (m_format.m_digits) {
            case 0:
            case 1:
            case 2:
            case 3:
                out += x_sprintf__FPcPCce(out, "%i:%02i", minutes, number);
                break;
            default:
                out += x_sprintf__FPcPCce(out, "%2i:%02i", minutes, number);
                break;
            }
        }
    } else if (m_format.m_hasZeros) {
        switch (m_format.m_digits) {
        case 0:
        case 1:
            out += x_sprintf__FPcPCce(out, "%i", number);
            break;
        case 2:
            out += x_sprintf__FPcPCce(out, "%02i", number);
            break;
        case 3:
            out += x_sprintf__FPcPCce(out, "%03i", number);
            break;
        default:
            out += x_sprintf__FPcPCce(out, "%04i", number);
            break;
        }
    } else {
        switch (m_format.m_digits) {
        case 0:
        case 1:
            out += x_sprintf__FPcPCce(out, "%i", number);
            break;
        case 2:
            out += x_sprintf__FPcPCce(out, "%2i", number);
            break;
        case 3:
            out += x_sprintf__FPcPCce(out, "%3i", number);
            break;
        default:
            out += x_sprintf__FPcPCce(out, "%4i", number);
            break;
        }
    }
    *out = 0;
    if (m_format.m_decimals > 0 && x_strlen__FPCc(text) <= 2) {
        *out++ = '.';
        float rest = m_time - (float)number;
        for (int i = m_format.m_decimals; i > 0; i--) {
            rest *= 10.0f;
            int digit = (int)rest;
            rest -= (float)digit;
            out += x_sprintf__FPcPCce(out, "%i", digit);
        }
    }
    *out = 0;
    return number;
}

static inline bool IsFound(const char* place) {
    bool isFound = true;
    if (!place) isFound = false;
    return isFound;
}

// 0x801E7924 (1092 bytes)
void CCountdownDisplay::RenderText(const char* string) {
    CFont* font = _g_Game->m_fonts->m_fonts[1];
    const char* point = x_strchr__FPCcc(string, '.');
    bool hasPoint = IsFound(point);
    const char* end = string + x_strlen__FPCc(string);
    const char* split = hasPoint ? point : end;
    float scale;
    if (m_pulse <= 0.0f)
        scale = 1.0f;
    else
        scale = x_sin__Ff(m_pulse / 0.1f * 3.1415927f) * 0.05f + 1.0f;
    float width = _g_Game->ScreenWidth();
    float height = _g_Game->ScreenHeight();
    float scaleX = width * 1.8f / 640.0f * scale;
    float scaleY = height * 2.2f / 480.0f * scale;
    float shadowX = scaleX + scaleX;
    float shadowY = scaleY + scaleY;
    float digitStep = m_digitWidth * scaleX * 0.7f;
    float pointStep;
    if (hasPoint)
        pointStep = m_pointWidth * scaleX * 0.5f;
    else
        pointStep = 0.0f;
    float colonStep = m_pointWidth * 0.7f * scaleX;
    float top = height * 0.9f - font->m_metrics->m_lineHeight * scaleY;
    CTextParams params;
    params.m_camera = reinterpret_cast<const CCamera*>(m_level);
    params.m_scaleX = scaleX;
    params.m_scaleY = scaleY;
    for (int pass = 1; pass <= 2; pass++) {
        char text[2];
        text[1] = 0;
        float x = width * 0.9f;
        params.m_color = pass == 1 ? ::Color(0, 0, 0) : ::Color(255, 255, 255);
        params.m_color.a = (unsigned char)(m_alpha * 255.99f);
        const char* p;
        for (p = end - 1; p > split; p--) {
            char c = *p;
            text[0] = c;
            x -= c != ':' ? digitStep : colonStep;
            params.m_x = x;
            params.m_y = top;
            if (pass == 1) {
                params.m_x = x + shadowX;
                params.m_y = top + shadowY;
            }
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            x -= c == ':' ? colonStep * 0.5f : 0.0f;
        }
        if (hasPoint) {
            text[0] = '.';
            x -= pointStep;
            params.m_x = x;
            params.m_y = top;
            if (pass == 1) {
                params.m_x = x + shadowX;
                params.m_y = top + shadowY;
            }
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            x -= pointStep * 0.2f;
        }
        for (p = split - 1; p >= string; p--) {
            char c = *p;
            text[0] = c;
            x -= c != ':' ? digitStep : colonStep;
            params.m_x = x;
            params.m_y = top;
            if (pass == 1) {
                params.m_x = x + shadowX;
                params.m_y = top + shadowY;
            }
            PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, params);
            x -= c == ':' ? colonStep * 0.5f : 0.0f;
        }
    }
}

static inline float Ease(float from, float to, float t) {
    float eased = (1.0f - x_cos__Ff(t * 3.1415927f)) * 0.5f;
    return eased * (to - from) + from;
}

// 0x801E7D68 (276 bytes)
void CCountdownDisplay::RenderSprite() {
    if (HasSprite(this)) {
        const CSlideInBehaviour& slide = m_slideIn;
        float x = Ease(slide.m_hiddenPlace.x, slide.m_shownPlace.x, slide.m_slide);
        float y = Ease(slide.m_hiddenPlace.y, slide.m_shownPlace.y, slide.m_slide);
        m_sprite->SetPosition(x, y);
        m_sprite->DrawTexture(1.0f);
    }
}

extern "C" {
extern const char lbl_80287428[] = "Countdown '%s' expired";
extern const char lbl_80287440[] = "Countup '%s' expired";
}

// Tells the level script and the owner that the time is over. The owner may change the time; then the clock goes on.
static inline void Expire(CCountdownDisplay* display, const char* message) {
    float time = display->m_time;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, message, static_cast<const char*>(display->m_countdownName));
    if (IsSet(display->m_owner)) display->m_owner.operator CActor*()->HandleCause(49, 0, static_cast<const char*>(display->m_countdownName));
    if (display->m_time == time) display->m_state = CCountdownDisplay::kDisappearing;
}

// 0x801E7E7C (376 bytes)
void CCountdownDisplay::SetTimer(float time) {
    bool countsDown = m_rate > 0.0f;
    m_time = time;
    if (countsDown) {
        if (m_time <= 0.0f) {
            m_time = 0.0f;
            Expire(this, lbl_80287428);
        }
    } else if (m_startTime > 0.0f && m_time >= m_startTime) {
        m_time = m_startTime;
        Expire(this, lbl_80287440);
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_8028745C[] = "Blocking on an async load for CRC=%x.\n";

static inline void Remove(CCountdownDisplay* display) {
    if (CCountdownDisplay::m_AllCountdowns) {
        CCountdownDisplay** found = FindDisplay(CCountdownDisplay::m_AllCountdowns->m_first, CCountdownDisplay::m_AllCountdowns->m_last, display);
        if (found != CCountdownDisplay::m_AllCountdowns->m_last) CCountdownDisplay::m_AllCountdowns->erase(found);
        if (CCountdownDisplay::m_AllCountdowns->empty()) {
            delete CCountdownDisplay::m_AllCountdowns;
            CCountdownDisplay::m_AllCountdowns = 0;
        }
    }
}

// 0x801E7FF4 (252 bytes)
CCountdownDisplay::~CCountdownDisplay() {
    Remove(this);
    delete m_sprite;
}

// 0x801E80F0 (80 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CCountdownDisplay::Setup() { m_isInGhostShip = x_strstr__FPCcT0(m_level->m_name, lbl_80287354.m_text) != 0; }

// Of separate copies of the inline functions of the slide, which the original linker removed
extern "C" const float lbl_80287484[] = {0.0f, 1.5f, 0.5f, 0.9f, 1e30f, 0.0f, 0.0f, 1.0f, 0.0f};

// 0x801E8140 (244 bytes)
void CCountdownDisplay::Update(float time) {
    if (!m_isPaused && m_state == kRunning) {
        bool countsDown = m_rate > 0.0f;
        m_time -= time * m_rate;
        if (countsDown && m_time < 0.0f) {
            m_time = 0.0f;
            HandleCountdownExpiration();
        } else if (!countsDown && m_startTime > 0.0f && m_time > m_startTime) {
            m_time = m_startTime;
            HandleCountupExpiration();
        }
    }
    if (HasSprite(this)) m_slideIn.Update(time);
    UpdateState(time);
}

// 0x801E8234 (212 bytes): each new number is larger for a moment, with a sound
void CCountdownDisplay::Render() {
    char text[24];
    RenderSprite();
    int number = BuildText(text);
    if (number != m_shownNumber) {
        m_shownNumber = number;
        m_pulse = 0.1f;
        if (!m_isInGhostShip && m_sound && m_sound->m_number >= 0 && m_state == kRunning) {
            LoadSound(*m_sound, 0);
            SetSoundDistance__7CSoundsFRC10CSoundInfoii(m_sounds.Get(), *m_sound, -1, 0);
            PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(m_sounds.Get(), *m_sound, 0);
        }
    }
    if (m_alpha > 0.0f) RenderText(text);
}

// 0x801E8308 (176 bytes)
void CCountdownDisplay::HandleCountdownExpiration() { Expire(this, lbl_80287428); }

// 0x801E83B8 (176 bytes)
void CCountdownDisplay::HandleCountupExpiration() { Expire(this, lbl_80287440); }

// 0x801E8468 (88 bytes)
void CCountdownDisplay::AddToGlobalList(CCountdownDisplay* display) {
    if (!m_AllCountdowns) m_AllCountdowns = new CCountdownList(Allocator());
    m_AllCountdowns->push_back(display);
}

// 0x801E84C0 (156 bytes)
CCountdownDisplay* CCountdownDisplay::Find(const char* name, const CLevel* level) {
    CCountdownDisplay* found = 0;
    if (m_AllCountdowns) {
        for (CCountdownDisplay** item = m_AllCountdowns->m_first; !found && item != m_AllCountdowns->m_last; ++item) {
            CCountdownDisplay* display = *item;
            if (display->m_level == level && x_stricmp__FPCcT0(name, display->m_countdownName) == 0) found = display;
        }
    }
    return found;
}

// 0x801E855C (220 bytes)
void CCountdownDisplay::Kill(const char* name, const CLevel* level) {
    if (m_AllCountdowns) {
        CCountdownDisplay** item = m_AllCountdowns->m_first;
        const bool all = name == 0;
        while (item != m_AllCountdowns->m_last) {
            CCountdownDisplay* display = *item;
            bool isWanted = false;
            if (display->m_level == level && (all || x_stricmp__FPCcT0(name, display->m_countdownName) == 0)) isWanted = true;
            if (isWanted) {
                display->m_state = kDisappearing;
                item = m_AllCountdowns->erase(item);
            } else {
                ++item;
            }
        }
        RemoveFromGlobalList(0);
    }
}

// 0x801E8638 (140 bytes)
void CCountdownDisplay::RemoveFromGlobalList(CCountdownDisplay* display) { Remove(display); }

// 0x801E86C4 (8 bytes)
void CCountdownDisplay::SetStartTime(float startTime) { m_startTime = startTime; }

// 0x801E86CC (8 bytes)
void CCountdownDisplay::Pause(int isPaused) { m_isPaused = isPaused; }
