// Vexx (GJXP51) - CGameHUD and CHudProxy: the counters and meters of the game on the screen
// Range: 0x8015A148 - 0x8015AB70 (2600 bytes, 19 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x802750BC-0x80275180, so the strings and constants must stay literals.
#pragma implementation "game_hud.hpp"
#include "game/game_hud.hpp"
#include "game/level.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802750BC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802750E8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275104[] = "Filename not saved in release builds.";
}

struct FoundActor {
    CActor* m_actor;
    CActor* m_next;  // INFERRED
};
struct LevelList {
    int Size() const { return m_last - m_first; }
    CLevel*& operator[](int i) { return m_first[i]; }

    int m_allocator;
    CLevel** m_first;
    CLevel** m_last;
};
class CJinxedGame {
public:
    char unknown0[8];
    LevelList m_levels;  // 8
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
extern const char lbl_80289D44[];  // "[Hud]"
void* __nw__FUi(unsigned int size);
void LogWarning__5CGameFPCce(CJinxedGame*, const char* format, ...);
FoundActor FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char* name, ...);
}

// 0x8015A148 (244 bytes)
CGameHUD::CGameHUD(const CCamera* camera) : CHUD(camera) {
    Initialize();
    m_hearts = new CHeartCounter;
    m_fragments = new CFragmentCounter;
    m_shards = new CShardCounter;
    m_healthMeter = new CHealthMeter;
    m_powerBar = new CPowerBar(0, 0);
    m_letterBoxBars = 0;
    AddSprite(m_powerBar);
    AddSprite(m_hearts);
    AddSprite(m_fragments);
    AddSprite(m_shards);
    AddSprite(m_healthMeter);
    unknown115 = 2;
}

static inline int IsSet(const safe_ptr<CActor>& pointer) {
    int isSet = 1;
    if (pointer.target_8 == 0) isSet = 0;
    return isSet;
}

// 0x8015A23C (344 bytes): while there is a proxy, the counters stay on the screen
void CGameHUD::SetHudProxy(CActor* proxy) {
    m_proxy.link(proxy);
    if (IsSet(m_proxy)) {
        if (m_hearts) m_hearts->fn_8015CE28();
        if (m_fragments) m_fragments->fn_8015CE28();
        if (m_shards) m_shards->fn_8015CE28();
        if (m_healthMeter) m_healthMeter->LockOn();
    } else {
        if (m_hearts) m_hearts->fn_8015CDF4(0);
        if (m_fragments) m_fragments->fn_8015CDF4(0);
        if (m_shards) m_shards->fn_8015CDF4(0);
        if (m_healthMeter) m_healthMeter->Dismiss();
    }
}

// dynamic_cast<CGameHUD*>
static inline CGameHUD* HudCast(CActor* actor) {
    if (actor) {
        int isHud = 0;
        const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* hudType = &CGameHUD::m_dynamic_cast_info;
        if (hudType == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(hudType, type->m_parent) != 0)) isHud = 1;
        if (isHud) return static_cast<CGameHUD*>(actor);
    }
    return 0;
}

// 0x8015A394 (344 bytes): takes the HUD of the topmost level that is shown
void CHudProxy::TurnOn() {
    CGameHUD* hud = 0;
    m_hud.link(0);
    CJinxedGame* game = _g_JinxedGame;
    int count = game->m_levels.Size();
    for (int i = count - 1; hud == 0 && i >= 0; i--) {
        CLevel* level = game->m_levels[i];
        if (level != 0 && (level->Flags() & 1) != 0) {
            CGameHUD* found = HudCast(FirstActorByName__10CActorTreeCFPCc(level->m_actors, lbl_80289D44).m_actor);
            hud = found;
        }
    }
    if (hud == 0) {
        LogWarning__5CGameFPCce(game, "Hud proxy could not find hud to co-opt.");
    } else {
        hud->SetHudProxy(this);
        m_hud.link(hud);
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80275154[] = "Blocking on an async load for CRC=%x.\n";

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8015A4EC, and 0x8015AB44 at the end of the file

extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CGameHUD::m_dynamic_cast_info __attribute__((aligned(8))) = {&m_dynamic_cast_info__6CActor};

// 0x8015A514 - 0x8015AB44: small functions. Retail has them behind the static initializer, as inline functions.
// Name INFERRED (not recovered): describes what the code does.
inline const CActor::dynamic_cast_info_type* CGameHUD::dynamic_cast_info() const { return &m_dynamic_cast_info; }

inline CGameHUD::~CGameHUD() {
    while (!m_sprites.empty()) {
        delete m_sprites.front();
        m_sprites.pop_front();
    }
    m_letterBoxBars = 0;
    Initialize();
}

inline void CGameHUD::Initialize() {}

static inline bool AreShown(const CLetterBoxBars* bars) {
    bool shown = false;
    if (bars != 0) {
        bool isVisible = bars->m_state != CLetterBoxBars::kHidden;
        if (isVisible) shown = true;
    }
    return shown;
}

inline void CGameHUD::Update(float time) {
    CHUD::Update(time);
    if (AreShown(m_letterBoxBars)) {
        DismissCounters(0);
    } else {
        if (m_level->Player(0) != 0) m_healthMeter->Show(0);
    }
}

inline void CGameHUD::ShowLetterBoxBars(const char* fileName) {
    CLetterBoxBars* bars = new CLetterBoxBars(fileName);
    if (m_letterBoxBars) {
        RemoveSprite(m_letterBoxBars);
        delete m_letterBoxBars;
        m_letterBoxBars = 0;
    }
    m_letterBoxBars = bars;
    bars->Show();
    AddSprite(m_letterBoxBars);
}

inline void CGameHUD::HideLetterBoxBars() {
    if (m_letterBoxBars) m_letterBoxBars->Hide();
}

inline void CGameHUD::DismissCounters(int isNow) {
    if (m_hearts) m_hearts->fn_8015CDF4(isNow);
    if (m_fragments) m_fragments->fn_8015CDF4(isNow);
    if (m_shards) m_shards->fn_8015CDF4(isNow);
    if (m_healthMeter) m_healthMeter->Dismiss();
    if (m_powerBar) m_powerBar->fn_8015EE2C(0.1f);
}

inline void CHudProxy::Setup() {
    SetRenderOrder(113);
    CActor::Setup();
}

inline void CHudProxy::Update(float time) {
    CGameHUD* hud = HudCast(m_hud);
    if (hud) hud->Update(time);
}

inline void CHudProxy::Render() {
    CGameHUD* hud = HudCast(m_hud);
    if (hud) hud->Render();
}

inline CHudProxy::~CHudProxy() { ReleaseHud(); }

inline void CHudProxy::TurnOff() { ReleaseHud(); }

inline CActor* CHudProxy::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CHudProxy(name, className, geometryFileName);
}

inline void CHudProxy::ReleaseHud() {
    if (!IsSet(m_hud)) return;
    CGameHUD* hud = HudCast(m_hud);
    if (hud) hud->SetHudProxy(0);
    m_hud.link(0);
}
