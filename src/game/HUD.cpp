// Vexx (GJXP51) - CHUD: an actor that draws a list of pictures over the scene
// Range: 0x80208C54 - 0x80209018 (964 bytes, 7 functions). Owns .rodata 0x80289CD4-0x80289D80, so the constants must stay literals.
#include "game/hud.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80289CD4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289D00[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80289D1C[] = "Filename not saved in release builds.";
extern const char lbl_80289D44[] = "[Hud]";  // nothing reads it; the constructor has a copy

struct DebugOptions {
    int unknown0[4];
    int m_showsHud;  // 16
};
extern DebugOptions Show__13DebugSettings;

inline bool IsShown(const CHUD& hud) {
    bool shown = true;
    if (!(hud.m_settings & CActor::kIsRendered))
        shown = false;
    return shown;
}
inline bool IsVisible(const CHUD& hud) { return IsShown(hud) && hud.m_isActive; }
inline bool Differs(const CSpriteList::link* a, const CSpriteList::link* b) { return a != b; }

// 0x80208C54
void CHUD::Render() {
    if (IsVisible(*this) && Show__13DebugSettings.m_showsHud && (!m_camera || m_level->m_renderCamera == m_camera)) {
        CSpriteList::iterator it;
        for (it = m_sprites.begin(); it != m_sprites.end(); ++it)
            (*it)->Render();
    }
}

// 0x80208D58
int CHUD::RemoveSprite(const CScreenSprite* sprite) {
    CScreenSprite* found = 0;
    CSpriteList::iterator position;
    if (sprite) {
        for (CSpriteList::link* it = m_sprites.begin().m_link; Differs(it, m_sprites.end().m_link) && !found; it = it->m_next) {
            if (static_cast<CSpriteList::node*>(it)->m_value == sprite) {
                position.m_link = it;
                m_sprites.erase(position);
                found = static_cast<CSpriteList::node*>(it)->m_value;
            }
        }
    }
    return found != 0;
}

// 0x80208E2C
CHUD::CHUD(const CCamera* camera) : CActor("[Hud]", 0, 0) {
    Initialize();
    m_camera = camera;
    SetRenderOrder(113);
}

// 0x80208EA0
CHUD::~CHUD() { Initialize(); }

// 0x80208EF4
void CHUD::Initialize() {
    m_camera = 0;
    unknown115 = 2;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

// 0x80208F28
void CHUD::Update(float time) {
    if (m_isActive) {
        CSpriteList::iterator it;
        for (it = m_sprites.begin(); it != m_sprites.end(); ++it)
            (*it)->Update(time);
    }
}

// 0x80208FE4
void CHUD::AddSprite(CScreenSprite* sprite) {
    if (sprite)
        m_sprites.push_back(sprite);
}

// 44 bytes: the constants of the next original source file start on an 8-byte boundary.
extern const char lbl_80289D54[44] = "Blocking on an async load for CRC=%x.\n";
