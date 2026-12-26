// Vexx (GJXP51) - the link events that start and stop an effect on the whole screen
// Range: 0x8005A3BC - 0x8005B6F0. Owns .rodata 0x8025C3E8-0x8025C6C8. INFERRED: the file name, from the classes.
// The order of the functions, the property tables and their texts must stay: the compiler writes the texts in the order of the file.
#pragma implementation "post_effect_link_events.hpp"
#include "game/predefined_link_events_parts.hpp"
#include "game/post_effect_link_events.hpp"

typedef CActor EffectCamera;
struct EffectCameras {
    int m_words[4];
};
class EffectFilter;
class EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

// Strings of the inline functions in the shared headers, not used in this build
extern "C" {
extern const char lbl_8025C3E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025C414[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025C430[] = "Filename not saved in release builds.";
extern const char lbl_8025C458[] = "";
}

// The effects of a level
class CPostEffects {
public:
    void AddEffect(CPostProcessing::CFullscreenEffect* effect);
    void DeleteEffect(CPostProcessing::CFullscreenEffect* effect);
    void DeleteAllEffectsExcept(CPostProcessing::CFullscreenEffect* effect);
};

// The parts of these two that this file uses. water_warp.cpp and suck_hole_effect.hpp have the whole classes.
class CWaterWarpFullscreenEffect : public CPostProcessing::CFullscreenEffect {
public:
    CWaterWarpFullscreenEffect();
    static CWaterWarpFullscreenEffect* Alloc();
    static const char* s_pClassname;
    void SetColor(unsigned char red, unsigned char green, unsigned char blue) {
        m_red = red;
        m_green = green;
        m_blue = blue;
    }

    int unknown36[16];
    unsigned char m_red, m_green, m_blue;  // 100
    float unknown104, unknown108;
};
class CSuckHoleFullscreenEffect : public CPostProcessing::CFullscreenEffect {
public:
    CSuckHoleFullscreenEffect(float time, float);
    static CSuckHoleFullscreenEffect* Alloc(float time, float);
    static const char* s_pClassname;
    void SetCoordinateTarget(float x, float y, int isInward);

    int unknown36[25];
    int unknown136;
};

vector3 color_to_rgb(CEffectColor color) __asm__("ColorToVector__FRC5color");
const float& maxFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");

static inline CPostProcessing::CFullscreenEffect* ExistingFullScreenEffect(const char* name) {
    return CPostProcessing::_s_pPostProcessing->GetFullscreenEffect(name, -1);
}
static inline void ShowEffect(CLevel& level, CPostProcessing::CFullscreenEffect* effect, int keepsOthers) {
    if (keepsOthers)
        level.m_postEffects->AddEffect(effect);
    else
        level.m_postEffects->DeleteAllEffectsExcept(effect);
}
static inline void Fill(CEffectColor& color, unsigned char value) {
    color.m_alpha = value;
    color.m_blue = value;
    color.m_green = value;
    color.m_red = value;
}
static inline void Unpack(CEffectColor& color, unsigned int packed) {
    unsigned int alpha = packed >> 24;
    unsigned int blue = (packed >> 16) & 0xFF;
    unsigned int green = (packed >> 8) & 0xFF;
    color.m_alpha = alpha;
    color.m_blue = blue;
    color.m_green = green;
    color.m_red = packed;
}

const CProperty CFullScreenPostEffectLinkEvent::MemberProperties[] = {
    {"A", 4, 44, 0},
    {"gF", 5, 48, 0},
    {0, 0, 0, 0},
};

inline void CFullScreenPostEffectLinkEvent::Apply(CActor*, CActor*, CActor* target) const { Apply(*target->m_level); }
inline void CFullScreenPostEffectLinkEvent::Apply(CParticle* particle) const {
    CLevel* level = particle->Level();
    Apply(*level);
}
inline int CFullScreenPostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else
        result = CLinkEvent::ParseProperty(parser);
    return result;
}
inline void CFullScreenPostEffectLinkEvent::Apply(CLevel& level) const {
    if (m_actions & kStart)
        Start(level);
    else if (m_actions & kStop)
        Stop(level);
    else if (m_actions & kPause)
        Pause(level);
    else if (m_actions & kUnpause)
        Unpause(level);
}
inline void CFullScreenPostEffectLinkEvent::Stop(CLevel& level) const {
    CPostProcessing* processing = CPostProcessing::_s_pPostProcessing;
    CPostProcessing::CFullscreenEffect* effect = processing->GetFullscreenEffect(EffectClassName(), -1);
    if (effect) {
        effect->Set(CPostProcessing::CEffect::kOff);
        level.m_postEffects->DeleteEffect(effect);
    }
}
inline void CFullScreenPostEffectLinkEvent::Pause(CLevel&) const {
    CPostProcessing* processing = CPostProcessing::_s_pPostProcessing;
    CPostProcessing::CEffect* effect = processing->GetEffect(EffectClassName(), -1);
    if (effect) effect->Set(CPostProcessing::CEffect::kHeld);
}
inline void CFullScreenPostEffectLinkEvent::Unpause(CLevel&) const {
    CPostProcessing* processing = CPostProcessing::_s_pPostProcessing;
    CPostProcessing::CEffect* effect = processing->GetEffect(EffectClassName(), -1);
    if (effect) effect->Set(CPostProcessing::CEffect::kOn);
}

const CProperty CRadialBlurPostEffectLinkEvent::MemberProperties[] = {
    {0, 0, 0, 0},
};
inline const char* CRadialBlurPostEffectLinkEvent::EffectClassName() const { return CRadialBlurFullscreenEffect::s_pClassname; }
inline CRadialBlurPostEffectLinkEvent::CRadialBlurPostEffectLinkEvent() {
    Fill(m_color, 0);
}
void CRadialBlurPostEffectLinkEvent::Start(CLevel& level) const {
    _g_Game->NarrateLink(0, "Post effect: start radial blur");
    CRadialBlurFullscreenEffect* effect = static_cast<CRadialBlurFullscreenEffect*>(ExistingFullScreenEffect(EffectClassName()));
    if (!effect) {
        effect = CRadialBlurFullscreenEffect::Alloc();
        CPostProcessing::_s_pPostProcessing->AddFullscreenEffect(effect);
    }
    vector3 tint = color_to_rgb(m_color);
    effect->SetTint(tint.x, tint.y, tint.z);
    ShowEffect(level, effect, m_flags & kKeepsOthers);
}
inline void CRadialBlurPostEffectLinkEvent::Apply(CLevel& level) const { CFullScreenPostEffectLinkEvent::Apply(level); }
inline int CRadialBlurPostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int color = result;
    if (parser.GetProperty(this, MemberProperties)) {
        result = 1;
    } else if (parser.Get("C", &color)) {
        Unpack(m_color, color);
        result = 1;
    } else {
        result = CFullScreenPostEffectLinkEvent::ParseProperty(parser);
    }
    return result;
}

const CProperty CPrismEdgedBlurPostEffectLinkEvent::MemberProperties[] = {
    {0, 0, 0, 0},
};
inline const char* CPrismEdgedBlurPostEffectLinkEvent::EffectClassName() const { return CPrismEdgedBlurFullscreenEffect::s_pClassname; }
inline CPrismEdgedBlurPostEffectLinkEvent::CPrismEdgedBlurPostEffectLinkEvent() {
    Fill(m_color, 0);
}
void CPrismEdgedBlurPostEffectLinkEvent::Start(CLevel& level) const {
    _g_Game->NarrateLink(0, "Post effect: start prism edged blur");
    CPrismEdgedBlurFullscreenEffect* effect = static_cast<CPrismEdgedBlurFullscreenEffect*>(ExistingFullScreenEffect(EffectClassName()));
    if (!effect) {
        effect = CPrismEdgedBlurFullscreenEffect::Alloc();
        CPostProcessing::_s_pPostProcessing->AddFullscreenEffect(effect);
    }
    vector3 tint = color_to_rgb(m_color);
    effect->SetTint(tint.x, tint.y, tint.z);
    ShowEffect(level, effect, m_flags & kKeepsOthers);
}
inline void CPrismEdgedBlurPostEffectLinkEvent::Apply(CLevel& level) const { CFullScreenPostEffectLinkEvent::Apply(level); }
inline int CPrismEdgedBlurPostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int color = result;
    if (parser.GetProperty(this, MemberProperties)) {
        result = 1;
    } else if (parser.Get("C", &color)) {
        Unpack(m_color, color);
        result = 1;
    } else {
        result = CFullScreenPostEffectLinkEvent::ParseProperty(parser);
    }
    return result;
}

const CProperty CMotionBlurPostEffectLinkEvent::MemberProperties[] = {
    {"al", 13, 52, 0},
    {0, 0, 0, 0},
};
inline const char* CMotionBlurPostEffectLinkEvent::EffectClassName() const { return CMotionBlurFullscreenEffect::s_pClassname; }
inline CMotionBlurPostEffectLinkEvent::CMotionBlurPostEffectLinkEvent() {
    m_amount = 1.0f;
}
inline void CMotionBlurPostEffectLinkEvent::Start(CLevel& level) const {
    _g_Game->NarrateLink(0, "Post effect: start motion blur");
    CMotionBlurFullscreenEffect* effect = static_cast<CMotionBlurFullscreenEffect*>(ExistingFullScreenEffect(EffectClassName()));
    if (!effect) {
        effect = CMotionBlurFullscreenEffect::Alloc();
        CPostProcessing::_s_pPostProcessing->AddFullscreenEffect(effect);
    }
    effect->m_amount = m_amount;
    ShowEffect(level, effect, m_flags & kKeepsOthers);
}
inline void CMotionBlurPostEffectLinkEvent::Apply(CLevel& level) const { CFullScreenPostEffectLinkEvent::Apply(level); }
inline int CMotionBlurPostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else
        result = CFullScreenPostEffectLinkEvent::ParseProperty(parser);
    return result;
}

inline const char* CGaussianFilterPostEffectLinkEvent::EffectClassName() const { return "Fred"; }
const CProperty CGaussianFilterPostEffectLinkEvent::MemberProperties[] = {
    {"al", 13, 52, 0},
    {"wd", 1, 56, 0},
    {"ht", 1, 60, 0},
    {0, 0, 0, 0},
};
inline CGaussianFilterPostEffectLinkEvent::CGaussianFilterPostEffectLinkEvent() {
    m_amount = 1.0f;
    m_width = 64;
    m_height = 64;
}
inline void CGaussianFilterPostEffectLinkEvent::Start(CLevel&) const {}
inline void CGaussianFilterPostEffectLinkEvent::Apply(CLevel& level) const { CFullScreenPostEffectLinkEvent::Apply(level); }
inline int CGaussianFilterPostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else
        result = CFullScreenPostEffectLinkEvent::ParseProperty(parser);
    return result;
}

const CProperty CWaterWarpPostEffectLinkEvent::MemberProperties[] = {
    {"rs", 13, 56, 0},
    {"ws", 13, 60, 0},
    {0, 0, 0, 0},
};
inline const char* CWaterWarpPostEffectLinkEvent::EffectClassName() const { return CWaterWarpFullscreenEffect::s_pClassname; }
inline CWaterWarpPostEffectLinkEvent::CWaterWarpPostEffectLinkEvent() {
    Fill(m_color, 0);
    unknown56 = 0.0f;
    unknown60 = 0.0f;
}
void CWaterWarpPostEffectLinkEvent::Start(CLevel& level) const {
    _g_Game->NarrateLink(0, "Post effect: start water warp");
    CWaterWarpFullscreenEffect* effect = static_cast<CWaterWarpFullscreenEffect*>(ExistingFullScreenEffect(EffectClassName()));
    if (!effect) {
        effect = CWaterWarpFullscreenEffect::Alloc();
        CPostProcessing::_s_pPostProcessing->AddFullscreenEffect(effect);
    }
    vector3 tint = color_to_rgb(m_color);
    effect->SetColor(static_cast<unsigned char>(tint.x * 255.0f), static_cast<unsigned char>(tint.y * 255.0f),
                     static_cast<unsigned char>(tint.z * 255.0f));
    effect->unknown104 = unknown56;
    effect->unknown108 = unknown60;
    ShowEffect(level, effect, m_flags & kKeepsOthers);
}
inline void CWaterWarpPostEffectLinkEvent::Apply(CLevel& level) const { CFullScreenPostEffectLinkEvent::Apply(level); }
inline int CWaterWarpPostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int color = result;
    if (parser.GetProperty(this, MemberProperties)) {
        result = 1;
    } else if (parser.Get("C", &color)) {
        Unpack(m_color, color);
        result = 1;
    } else {
        result = CFullScreenPostEffectLinkEvent::ParseProperty(parser);
    }
    return result;
}

static inline CSuckHoleFullscreenEffect* MakeSuckHole(const float& time) {
    float least = 0.01f;
    return CSuckHoleFullscreenEffect::Alloc(maxFloat(time, least), 5.0f);
}
const CProperty CSuckHolePostEffectLinkEvent::MemberProperties[] = {
    {"hx", 13, 52, 0},
    {"hy", 13, 56, 0},
    {"di", 14, 60, 0},
    {"T", 13, 64, 0},
    {0, 0, 0, 0},
};
inline const char* CSuckHolePostEffectLinkEvent::EffectClassName() const { return CSuckHoleFullscreenEffect::s_pClassname; }
inline CSuckHolePostEffectLinkEvent::CSuckHolePostEffectLinkEvent() {
    m_direction = 0;
    m_time = 0.0f;
    m_x = 0.5f;
    m_y = 0.5f;
}
void CSuckHolePostEffectLinkEvent::Start(CLevel& level) const {
    _g_Game->NarrateLink(0, "Post effect: start suck-hole");
    CSuckHoleFullscreenEffect* effect = static_cast<CSuckHoleFullscreenEffect*>(ExistingFullScreenEffect(EffectClassName()));
    if (!effect) {
        effect = MakeSuckHole(m_time);
        CPostProcessing::_s_pPostProcessing->AddFullscreenEffect(effect);
    }
    float x = m_x * _g_Game->ScreenWidth();
    float y = m_y * _g_Game->ScreenHeight();
    effect->SetCoordinateTarget(x, y, m_direction == 0);
    effect->unknown136 = 1;
    ShowEffect(level, effect, m_flags & kKeepsOthers);
}
inline void CSuckHolePostEffectLinkEvent::Apply(CLevel& level) const { CFullScreenPostEffectLinkEvent::Apply(level); }
inline int CSuckHolePostEffectLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    if (parser.GetProperty(this, MemberProperties))
        result = 1;
    else
        result = CFullScreenPostEffectLinkEvent::ParseProperty(parser);
    return result;
}

// A string of a shared header, like those at the start
extern "C" const char lbl_8025C680[] = "Blocking on an async load for CRC=%x.\n";
// The constants of color_to_rgb. The separate copy of it stands in fn_8022b8e0.cpp.
extern "C" const double lbl_8025C6A8 = 4503599627370496.0;
extern "C" const float lbl_8025C6B0 = 255.0f;
