// Vexx (GJXP51) - the link events of this game: attacks, texts, timers, countdowns, the heart menu, new creatures, the bars on the screen, commands
// Range: 0x8016043C - 0x80163ED4 (15000 bytes, 61 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80275EE8-0x80276BB0, .data 0x802A79F8-0x802A7A00 and .bss 0x8031D094-0x8031D0BC.
// Class and function names are from the PS2 build. Member names are descriptive.
//
// The order is the order of the original: the classes one after the other. GCC writes the inline functions behind the static initializer (0x80162F40).
#pragma implementation "game_events.hpp"
#include "game/x_std_string.hpp"
#include "game/creature_respawner.hpp"
#include "game/player.hpp"
#include "game/game_events.hpp"
#include "game/countdown.hpp"
#include "game/game_hud.hpp"
#include "game/jinxed_game.hpp"
#include "game/widget_class.hpp"

typedef CActor::dynamic_cast_info_type TypeInfo;

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80275EE8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275F14[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80275F30[] = "Filename not saved in release builds.";
extern const char lbl_80275F58[] = "";
}

struct CDebugFlags {
    int m_isOn;
    int unknown4;
    int m_isEnabled;
};

// An actor of the tree with a name. The next one with the same name follows it.
struct CNamedActor {
    CActor* m_actor;
};

class CActorTree {
public:
    CActor* m_root;
    int unknown4;
    int m_count;
};

class CTextGroup {
public:
    short m_id;  // 0
};
class CTextGroups {
public:
    CTextGroup* Find(const char* name) const;
};

// Shows the texts of the level files
class CTextMessageHandler : public CActor {
public:
    void Spawn(const char* text, color textColor, CActor* actor, int, int, int, int, float time, const color* background);
};

// Moves the player in a scene
class CVexxCinemaAI {
public:
    static CVexxCinemaAI* MakeAI(CPlayerObject* player, CActor* target);
    static CVexxCinemaAI* MakeAI(CPlayerObject* player, const vector3& place);
};

class CParticle {
public:
    vector3 Position() const { return m_position; }

    char unknown0[16];
    vector3 m_position;   // 16
    char unknown28[424];
    // 452: the virtual functions. The names are in particle_types.hpp.
#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16)
#undef SLOT
    virtual CActor* GetActorFromRoot() const;  // 17
};

// What CSpawnOnLevelReloadLinkEvent leaves for the next start of the level
struct CLevelEntryTask {
    CLevelEntryTask();
    ~CLevelEntryTask();

    int m_level;             // 0: the number of the file name
    OwnedString m_typeName;  // 4
    CHistoryItem m_history;  // 8
    vector3 m_position;      // 16
    radian3 m_angles;        // 28
};

// The values that the events of a level share. The memory counts from 1.
class CCalculator {
public:
    void SetMemory(int slot, float value) { m_values[slot] = value; }

    float m_values[11];
};

extern "C" {
extern CDebugFlags Show__13DebugSettings;
extern const TypeInfo m_dynamic_cast_info__9CCreature;
extern const TypeInfo m_dynamic_cast_info__13CPlayerObject;
extern const TypeInfo m_dynamic_cast_info__7CWidget;
extern const TypeInfo m_dynamic_cast_info__8CGameHUD;
extern const char HeartHintsText__13ResourceNames[];  // "$\Data\Text\Addendum.txm"
extern const char AddendumText__13ResourceNames[];  // "$\Data\Text\HeartHints.txm"
extern const char DefaultTimerBackground__13ResourceNames[];  // "$\Data\Textures\OnscreenGraphics\TimerBar"
extern const char lbl_80289D44[];  // "[Hud]"
extern const char DefaultTimerSound__13ResourceNames[];

int x_sprintf__FPcPCce(char* text, const char* format, ...);
void OSResetSystem(int reset, unsigned long code, int forcesMenu);

void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char* format, ...);
void LogWarning__5CGameFPCce(CGame*, const char* format, ...);
const char* DataFileName__5CGameCFPCc(const CGame*, const char* name);
void SimplifyPath__5CGameFRQ25x_std6string(OwnedString& name);
CLevel* FindLevelByFileName__5CGameCFPCc(const CGame*, const char* name);
void RemoveLevel__5CGameFP6CLevel(CGame*, CLevel*);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, unsigned int item, int value, int, int, int, CLevel*);
void NextFrameResetAllGameLevelsExceptHub__11CJinxedGameFv(CJinxedGame*);  // reloads the world levels before the next update
void RemoveAllGameLevelsExceptHub__11CJinxedGameFv(CJinxedGame*);  // removes the world levels
void SetAutomaticPortalsEnabled__7CPortalFi(int);           // a setting of the portals
CGameHUD* WorldActor_MoveToLevel__FPvP6CLevel(CWorldActor*, CLevel*);
void Add__15CLevelEntryTasksFP15CLevelEntryTask(CLevelEntryTasks*, CLevelEntryTask*);

void SetStandby__6CLevelFi(CLevel*, int);
void SetFingeredActor__6CLevelFiP6CActor(CLevel*, int number, CActor*);
CActor* CreateActor__6CLevelCFPCcPCc(const CLevel*, const char* name, const char* type);
CLevel* Level__9CParticle(const CParticle*);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int number, matrix4&);
void SetCounter__6CActorFii(CActor*, int counter, int value);
void SetHideTime__6CActorFf(CActor*, float time);
void TakeLinksFrom__6CActorFR6CActor(CActor*, CActor&);
void GetLeashAndPatrolPropertiesFrom__9CCreatureFRC9CCreature(CCreature*, const CCreature*);
CGenerator* Generator__9CCreatureCFv(const CCreature*);
void CommandCreatureToPosition__9CCreatureFRC7vector3(CCreature*, const vector3& place);
void TwitchIdleAnimsOn__13CPlayerObjectFv(CPlayerObject*);  // TwitchIdleAnimsOn. INFERRED: the name

CNamedActor FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char* format, ...);
void __pp__Q210CActorTree18CConstDeepIteratorFv(void* iterator);
const char* Text__10CTextGroupCFUs(const CTextGroups*, unsigned int id);
CTextMessageHandler* get__17safe_ptrCFv(const ActorRef*);
void Reduce__22CActorList_9CCreature_Fv(ActorList*);  // removes the actors that do not exist any more
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const ActorList*);
}
// The library has these two under other names.
const float& minFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->dynamic_cast_info();
    const TypeInfo* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent))) result = true;
    return result;
}
template <class T, const TypeInfo* Type>
static inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? (T*)actor : 0;
}
static inline CPlayerObject* PlayerCast(CActor* actor) { return ActorCast<CPlayerObject, &m_dynamic_cast_info__13CPlayerObject>(actor); }
static inline CCreature* CreatureCast(CActor* actor) { return ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(actor); }
static inline CWidget* WidgetCast(CActor* actor) { return ActorCast<CWidget, &m_dynamic_cast_info__7CWidget>(actor); }

static inline int LengthOf(const char* text) { return reinterpret_cast<const int*>(text)[-2]; }  // of an x_std::string
static inline bool IsEmpty(const char* text) { return LengthOf(text) == 0; }
static inline bool IsDebugOn() { return Show__13DebugSettings.m_isEnabled && Show__13DebugSettings.m_isOn; }
static inline int IsFromCreature(const CPlayerAttack& attack) {
    int isFromCreature = 1;
    if (attack.m_creatureType == 0) isFromCreature = 0;
    return isFromCreature;
}
static inline CPlayerAttack::PlayerAttackType PlayerTypeOf(const CPlayerAttack& attack) {
    return attack.m_creatureType == 0 ? attack.m_type : CPlayerAttack::kDefaultAttack;
}
static inline bool InRange(int value, int low, int high) { return value >= low && value <= high; }
static inline bool InRange(float value, float low, float high) { return value >= low && value <= high; }
static inline CActor* FingeredActor(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }
// The shared class keeps the angles of the start as a plain vector.
static inline const radian3& StartAngles(const CActor* actor) { return actor->m_startAngles; }

// The counters of an actor, or 0 without any
struct CCountersOf {
    CCountersOf(const CActorSpecialties* specialties) : m_counters(specialties ? specialties->m_counters : 0) {}

    CCounters* m_counters;
};

class CConstDeepIterator {
public:
    CConstDeepIterator(const CActorTree* tree) { m_actor = tree->m_count != 0 ? tree->m_root : 0; }
    bool HasMore() const { return m_actor != 0; }
    CActor* operator*() const { return m_actor; }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }

private:
    CActor* m_actor;
};

// CLinkEventToApplyJinxAttackDamage

CPlayerAttack::PlayerAttackType CLinkEventToApplyJinxAttackDamage::m_LatestPlayerAttack = CPlayerAttack::kDefaultAttack;

const CProperty CLinkEventToApplyJinxAttackDamage::m_MemberProperties[] = {
    {0, 0, 0, 0},
};

inline CLinkEventToApplyJinxAttackDamage::CLinkEventToApplyJinxAttackDamage() {}

inline int CLinkEventToApplyJinxAttackDamage::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties) || m_attack.ParseProperty(parser)) return 1;
    return CLinkEvent::ParseProperty(parser);
}

// 0x8016043C (496 bytes)
void CLinkEventToApplyJinxAttackDamage::Apply(CActor*, CActor* source, CActor*) const {
    if (source == 0) return;
    CLevel* level = source->m_level;
    vector3 position = source->m_position;
    if (hotPoint >= 0) {
        if (hotPoint != -1) {  // always true here; probably the check of an inline function
            matrix4 matrix;
            GetHotPoint__6CActorCFiR7matrix4(source, hotPoint, matrix);
            vector3 hotPoint;
            hotPoint.x = matrix.M[3][0];
            hotPoint.y = matrix.M[3][1];
            hotPoint.z = matrix.M[3][2];
            position = hotPoint;
        }
    }

    CPlayerObject* player = PlayerCast(source);
    if (player) {
        CPlayerAttack::PlayerAttackType previous = m_LatestPlayerAttack;
        m_LatestPlayerAttack = PlayerTypeOf(m_attack);
        m_attack.ApplyPlayerAttack(position, *player, hotPoint);
        m_LatestPlayerAttack = previous;
    } else if (IsFromCreature(m_attack)) {
        CPlayerObject* victim = PlayerCast(level->Player(0));
        m_attack.ApplyCreatureAttack(position, source, *victim);
    }
}

// 0x8016062C (464 bytes)
void CLinkEventToApplyJinxAttackDamage::Apply(CParticle* particle) const {
    vector3 position = particle->Position();
    CActor* actor = particle->GetActorFromRoot();
    if (actor == 0) {
        if (m_attack.m_creatureType == 0) actor = Level__9CParticle(particle)->Player(0);
        if (actor == 0) return;
    }

    CPlayerObject* player = PlayerCast(actor);
    CLevel* level = actor->m_level;
    if (player) {
        CPlayerAttack::PlayerAttackType previous = m_LatestPlayerAttack;
        m_LatestPlayerAttack = PlayerTypeOf(m_attack);
        m_attack.ApplyPlayerAttack(position, *player, -1);
        m_LatestPlayerAttack = previous;
    } else if (IsFromCreature(m_attack)) {
        CPlayerObject* victim = PlayerCast(level->Player(0));
        m_attack.ApplyCreatureAttack(position, actor, *victim);
    }
}

// CLinkEventToApplyJinxImpulse

const CProperty CLinkEventToApplyJinxImpulse::m_MemberProperties[] = {
    {"I", 13, 44, 0},
    {0, 0, 0, 0},
};

inline CLinkEventToApplyJinxImpulse::CLinkEventToApplyJinxImpulse() {}

inline int CLinkEventToApplyJinxImpulse::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// 0x801607FC (260 bytes)
void CLinkEventToApplyJinxImpulse::Apply(CActor*, CActor* source, CActor*) const {
    if (source == 0) return;
    if (IsDebugOn()) {
        color white(255, 255, 255, 255);
    }
    CBasicPhysics* physics = source->m_physics;
    const float strength = 10.0f;
    physics->AddForce(source->ForwardInWorld() * strength * m_impulse);
}

// CLinkEventToDisplayJinxMessage

// 0x80160900 (220 bytes)
void CLinkEventToDisplayJinxMessage::Apply(CActor*, CActor*, CActor* target) const {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Vexx message '%s'", static_cast<const char*>(m_message));
    CPlayerObject* player = static_cast<CPlayerObject*>(_g_JinxedGame->Player());
    if (player == 0) return;
    const char* message = m_message;
    const char* text;
    if (LengthOf(message) == 0) {
        text = m_textId.m_id == 0 ? 0 : Text__10CTextGroupCFUs(_g_Game->textGroups, m_textId.m_id);
    } else {
        text = message;
    }
    get__17safe_ptrCFv(&player->m_message)
        ->Spawn(text, m_color, target, unknown68, unknown72, unknown76, unknown80, m_time, m_hasBackground ? &m_backgroundColor : 0);
}

const CProperty CLinkEventToDisplayJinxMessage::m_MemberProperties[] = {
    {"vm_t", 15, 44, 0},
    {"dctl", 8, 68, 0},
    {"fast", 8, 72, 0},
    {"intr", 8, 76, 0},
    {"autp", 8, 80, 0},
    {"T", 13, 84, 0},
    {"vm_b", 8, 64, 0},
    {0, 0, 0, 0},
};

inline CLinkEventToDisplayJinxMessage::CLinkEventToDisplayJinxMessage() {
    unknown68 = 1;
    unknown72 = 0;
    unknown76 = 0;
    unknown80 = 0;
    m_time = 0.0f;
    m_hasBackground = 0;
}

// 0x801609DC (396 bytes)
int CLinkEventToDisplayJinxMessage::ParseProperty(CTextFileParser& parser) {
    int isParsed = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        isParsed = 1;
    } else if (parser == "vm_fc") {
        int number;
        isParsed = 1;
        parser.Get(&number);
        m_color = color::FromNumber(number);
        m_color.a = 255;
    } else if (parser == "vm_bc") {
        int number;
        isParsed = 1;
        parser.Get(&number);
        m_backgroundColor = color::FromNumber(number);
        m_backgroundColor.a = 255;
    } else if (CLinkEvent::ParseProperty(parser)) {
        isParsed = 1;
    } else if (m_textId.ParseProperty(parser, "w_tmf", "w_tmn")) {
        isParsed = 1;
    }
    return isParsed;
}

// CLinkEventToLockoutJinxAirControl

inline CLinkEventToLockoutJinxAirControl::CLinkEventToLockoutJinxAirControl() { m_time = 0.0f; }

inline void CLinkEventToLockoutJinxAirControl::Apply(CActor*, CActor*, CActor* target) const {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Air control lockout: %f", m_time);
    static_cast<CPlayerObject*>(_g_JinxedGame->Player())->LockoutAirControl(m_time);
}

const CProperty CLinkEventToLockoutJinxAirControl::m_MemberProperties[] = {
    {"Time", 13, 44, 0},
    {0, 0, 0, 0},
};

inline int CLinkEventToLockoutJinxAirControl::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// CJinxNotificationLinkEvent

const CProperty CJinxNotificationLinkEvent::m_MemberProperties[] = {
    {"N", 4, 44, 0},
    {0, 0, 0, 0},
};

inline CJinxNotificationLinkEvent::CJinxNotificationLinkEvent() : m_flags(0) {}

inline void CJinxNotificationLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CPlayerObject* player = static_cast<CPlayerObject*>(target->m_level->Player(0));
    if (player) {
        if (m_flags & 1) {
            player->m_movingHand = 0;
        } else if (m_flags & 2) {
            player->m_movingHand = 1;
        } else if (m_flags & 4) {
            player->unknown14328[0] = 1;
        } else if (m_flags & 8) {
            player->unknown14328[1] = 1;
        }
    }
}

inline int CJinxNotificationLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// CSpecialCaseLinkEvent

const CProperty CSpecialCaseLinkEvent::m_MemberProperties[] = {
    {"sc", 14, 44, 0},
    {"a", 13, 48, 0},
    {"b", 13, 52, 0},
    {"c", 13, 56, 0},
    {"d", 13, 60, 0},
    {0, 0, 0, 0},
};

inline CSpecialCaseLinkEvent::CSpecialCaseLinkEvent() {
    m_type = 0;
    m_values[0] = 0.0f;
    m_values[1] = 0.0f;
    m_values[2] = 0.0f;
    m_values[3] = 0.0f;
}

inline int CSpecialCaseLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// 0x80160B68 (1256 bytes)
void CSpecialCaseLinkEvent::Apply(CActor*, CActor* source, CActor* target) const {
    CJinxedGame* game = _g_JinxedGame;
    CLevel* level = target->m_level;
    NarrateLink__5CGameFP6CActorPCce(game, target, "Vexx special case link");

    switch (m_type) {
    case 0:
        DeterminePauseMenuHintText(source, target);
        break;
    case 1: {
        CPlayerObject* player = PlayerCast(source);
        if (player) player->MovedByLinkEvent();
        break;
    }
    case 2: {
        int slot = static_cast<int>(m_values[0]);
        CCreature* creature = CreatureCast(target);
        bool isValid = InRange(slot, 1, 10);
        if (!isValid) {
            LogWarning__5CGameFPCce(game, "Special case event juggle count - calculator memory must be in 1..10");
        } else if (creature == 0) {
            LogWarning__5CGameFPCce(game, "Special case event juggle count - target should be creature");
        } else {
            level->m_calculator->SetMemory(slot, static_cast<float>(creature->m_stunCount));
        }
        break;
    }
    case 3:
    case 4:
        DetermineNextOrPreviousAvailableWorld(*source, m_type == 3);
        break;
    case 5:
        AdjustCreditTextTimer(*source, *target);
        break;
    case 6:
        break;
    case 7:
        FindHeart(*source, kNextHeart);
        break;
    case 8:
        FindHeart(*source, kPreviousHeart);
        break;
    case 9:
        FindHeart(*source, kFirstMissingHeart);
        break;
    case 10: {  // hides the actors between two places
        for (CConstDeepIterator it(target->m_level->m_actors); it.HasMore(); ++it) {
            CActor* actor = *it;
            bool isInside = InRange(actor->m_position.z, m_values[0], m_values[1]);
            if (isInside) SetHideTime__6CActorFf(actor, -1.0f);
        }
        break;
    }
    case 11: {  // shows them again
        for (CConstDeepIterator it(target->m_level->m_actors); it.HasMore(); ++it) {
            CActor* actor = *it;
            bool isInside = InRange(actor->m_position.z, m_values[0], m_values[1]);
            if (isInside) SetHideTime__6CActorFf(actor, 0.0f);
        }
        break;
    }
    case 12: {
        int slot = static_cast<int>(m_values[0]);
        ActorList* targets = &static_cast<CJinxedLevel*>(level)->m_targets;
        Reduce__22CActorList_9CCreature_Fv(targets);
        int count = size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(targets);
        bool isValid = InRange(slot, 1, 10);
        if (!isValid) {
            LogWarning__5CGameFPCce(game, "Special case event creature stunned count - calculator memory must be in 1..10");
        } else {
            level->m_calculator->SetMemory(slot, static_cast<float>(count));
        }
        break;
    }
    case 13:
        PutLevelsOnStandby();
        break;
    case 14: {
        OwnedString name(DataFileName__5CGameCFPCc(game, "$\\data\\levels\\world4\\gate_beta\\gate_beta.atr"));
        CLevel* gate = FindLevelByFileName__5CGameCFPCc(game, name);
        if (gate) {
            gate->m_properties.m_flags &= ~0x300;
            RemoveLevel__5CGameFP6CLevel(game, gate);
        }
        break;
    }
    }
}

// 0x80161050 (404 bytes): tells the two actors of a heart in the pause menu, the heart and its black shape, what to show, and moves them
void NotifyHeartActors(CLevel& level, const char* heartName, const char* blackName, int exists, int isPickedUp, float x) {
    CJinxedGame* game = _g_JinxedGame;
    CActor* heart = FirstActorByName__10CActorTreeCFPCc(level.m_actors, heartName).m_actor;
    CActor* black = FirstActorByName__10CActorTreeCFPCc(level.m_actors, blackName).m_actor;
    if (heart == 0) {
        LogWarning__5CGameFPCce(game, "Could not find actor named '%s'", heartName);
        return;
    }
    if (black == 0) {
        LogWarning__5CGameFPCce(game, "Could not find actor named '%s'", blackName);
        return;
    }
    vector3 position = heart->m_position;
    position.x = x;
    heart->SetPosition(position);
    position = black->m_position;
    position.x = x;
    black->SetPosition(position);
    if (!exists) {
        heart->HandleCause(6, 0, "does not exist");
    } else if (isPickedUp) {
        heart->HandleCause(6, 0, "show as picked up");
    } else {
        heart->HandleCause(6, 0, "show as not picked up");
    }
}

// Brings the world into 0 to 8, then the heart into the hearts of that world
static inline void DetermineNextOrPreviousAvailableWorld__21CSpecialCaseLinkEventCFR6CActori(int& world, int& heart) {
    while (world < 0) world += 9;
    while (world > 8) world -= 9;
    int hearts = CJinxedGame::HeartsInWorld(world + 1);
    while (heart < 0) heart += hearts;
    while (heart >= hearts) heart -= hearts;
}

struct CHeartName {
    CHeartName(int number) { x_sprintf__FPcPCce(m_text, "Heart%i", number); }
    const char* Text() const { return m_text; }

    char m_text[24];
};

static inline bool FindHeart__21CSpecialCaseLinkEventCFR6CActorQ221CSpecialCaseLinkEvent13FindHeartType(CLevel& level, int number) {
    bool isFound = false;
    if (number > 0) {
        CHeartName name(number);
        CNamedActor found = FirstActorByName__10CActorTreeCFPCc(level.m_actors, name.Text());
        CActor* actor = found.m_actor;
        if (actor == 0) {
            LogWarning__5CGameFPCce(_g_JinxedGame, "Could not find actor named '%s'", name.Text());
        } else {
            isFound = true;
            SetFingeredActor__6CLevelFiP6CActor(&level, 1, actor);
        }
    }
    return isFound;
}

static inline void SetTextNumber(CWidget* widget, int number) { widget->m_textId.SetNumber(number); }

// The hint for a heart in the pause menu: a text of one of two groups. The first entry is not used.
struct CHeartHint {
    unsigned char m_isAddendum;  // 0
    unsigned short m_number;     // 2
};
static const CHeartHint HeartHints[] = {
    {0, 0}, {1, 1}, {1, 4}, {1, 3}, {0, 53}, {1, 81}, {1, 19}, {1, 21}, {0, 54}, {1, 5}, {0, 55}, {1, 28},
    {1, 25}, {0, 56}, {0, 57}, {1, 27}, {0, 58}, {1, 92}, {1, 29}, {0, 55}, {1, 13}, {0, 60}, {1, 31}, {1, 32},
    {0, 61}, {0, 62}, {0, 63}, {1, 17}, {0, 55}, {1, 57}, {1, 55}, {1, 56}, {1, 68}, {0, 64}, {0, 65}, {1, 69},
    {1, 59}, {0, 55}, {1, 88}, {1, 86}, {1, 85}, {1, 87}, {0, 66}, {1, 99}, {1, 117}, {0, 67}, {1, 89}, {0, 55},
    {1, 37}, {1, 40}, {0, 68}, {0, 69}, {1, 75}, {1, 45}, {1, 38}, {1, 41}, {0, 55}, {1, 50}, {1, 49}, {0, 70},
    {1, 109}, {1, 117}, {0, 71}, {1, 113}, {0, 55}, {1, 121}, {1, 122}, {1, 123}, {0, 72}, {0, 73}, {1, 124}, {1, 140},
    {1, 125}, {0, 55}, {1, 133}, {1, 134}, {1, 135}, {1, 136}, {1, 100}, {1, 141}, {1, 137}, {0, 55}, {0, 0},
};

// 0x801611E4 (1208 bytes): shows the hint for the heart that is chosen in the pause menu, spreads the hearts of its world between the first and the last one,
// and points the finger at the chosen heart
void CSpecialCaseLinkEvent::DeterminePauseMenuHintText(CActor* source, CActor* target) const {
    CJinxedGame* game = _g_JinxedGame;
    CWidget* widget = WidgetCast(target);
    CCountersOf owner(source->m_specialties.Get());
    CCounters* counters = owner.m_counters;
    if (widget == 0) {
        LogWarning__5CGameFPCce(game, "Event to figure out pause menu hint text: target is not a widget.");
        return;
    }
    if (counters == 0 || counters->m_counters.Size() <= 2) {
        LogWarning__5CGameFPCce(game, "Event to figure out pause menu hint text: Source should have 3 counters (world#,zone#,heart#).");
        return;
    }
    int& world = counters->m_counters[0].m_value;
    int& heart = counters->m_counters[2].m_value;
    DetermineNextOrPreviousAvailableWorld__21CSpecialCaseLinkEventCFR6CActori(world, heart);
    int index = CJinxedGame::AbsoluteHeartNumber(world + 1, heart + 1);
    unsigned short number = HeartHints[index].m_number;
    const CTextGroup* group = game->textGroups->Find(HeartHints[index].m_isAddendum ? HeartHintsText__13ResourceNames : AddendumText__13ResourceNames);
    if (group) {
        widget->m_textId.SetNumber(number);
        widget->m_textId.SetGroupId(group->m_id);
    }
    CWidget* title = WidgetCast(FingeredActor(widget));
    if (title) SetTextNumber(title, world + 25);

    CLevel* level = target->m_level;
    int worldNumber = world + 1;
    int hearts = CJinxedGame::HeartsInWorld(worldNumber);
    CNamedActor firstFound = FirstActorByName__10CActorTreeCFPCc(level->m_actors, "Heart1");
    CActor* first = firstFound.m_actor;
    CNamedActor lastFound = FirstActorByName__10CActorTreeCFPCc(level->m_actors, "Heart10");
    CActor* last = lastFound.m_actor;
    float step = 1.0f;
    float x = 0.0f;
    if (first && last) {
        if (hearts > 1) {
            float width = last->m_startPosition.x - first->m_startPosition.x;
            step = width / 9.0f;
            x = first->m_startPosition.x + (width - step * (hearts - 1)) * 0.5f;
        }
    } else {
        LogWarning__5CGameFPCce(game, "Could not find Heart1 or Heart10 to space hearts correctly.");
    }
    for (int i = 1; i <= 10; i++) {
        char name[24];
        x_sprintf__FPcPCce(name, "Heart%i", i);
        char black[24];
        x_sprintf__FPcPCce(black, "Black%i", i);
        bool exists = i <= CJinxedGame::HeartsInWorld(worldNumber);
        bool isPickedUp = exists && game->HeartWasPickedUp(worldNumber, i);
        NotifyHeartActors(*level, name, black, exists, isPickedUp, x);
        x += step;
    }
    FindHeart__21CSpecialCaseLinkEventCFR6CActorQ221CSpecialCaseLinkEvent13FindHeartType(*level, heart + 1);
}

// 0x8016169C (492 bytes): turns the first counter of the actor to the next or the previous world that the player has seen
void CSpecialCaseLinkEvent::DetermineNextOrPreviousAvailableWorld(CActor& actor, int isNext) const {
    CJinxedGame* game = _g_JinxedGame;
    CCountersOf owner(actor.m_specialties.Get());
    CCounters* counters = owner.m_counters;
    CHistory* history = game->InventoryHistory();
    if (counters == 0 || counters->m_counters.Size() <= 2) {
        LogWarning__5CGameFPCce(game, "Event to figure out next/previous world in inventory menu: Source should have 3 counters (world#,zone#,heart#).");
        return;
    }
    if (history == 0) return;
    int& world = counters->m_counters[0].m_value;
    int& heart = counters->m_counters[2].m_value;
    DetermineNextOrPreviousAvailableWorld__21CSpecialCaseLinkEventCFR6CActori(world, heart);
    int number = world + 1;
    int step = isNext ? 1 : -1;
    int start = number;
    int isFound;
    do {
        number += step;
        if (number <= 0) {
            number = 9;
        } else if (number > 9) {
            number = 1;
        }
        isFound = 1;
        if (history->values[number - 1].value == 0) isFound = 0;
        if (!isFound && number == start) {
            isFound = 1;
            number = 1;
        }
    } while (!isFound);
    SetCounter__6CActorFii(&actor, 3, 0);
    SetCounter__6CActorFii(&actor, 1, number - 1);
    actor.HandleCause(6, 0, "ZoneChanged");
}

// 0x80161888 (936 bytes): turns the counters of the actor to the next or the previous heart, or to the first one that the player does not have, and points the
// finger at it
void CSpecialCaseLinkEvent::FindHeart(CActor& actor, FindHeartType type) const {
    CJinxedGame* game = _g_JinxedGame;
    CCountersOf owner(actor.m_specialties.Get());
    CCounters* counters = owner.m_counters;
    CHistory* history = game->HeartHistory();
    if (counters == 0 || counters->m_counters.Size() <= 2) {
        LogWarning__5CGameFPCce(game, "Event to figure out next/previous heart in inventory menu: Source should have 3 counters (world#,obsolete,heart#).");
        return;
    }
    if (history == 0) return;
    int& world = counters->m_counters[0].m_value;
    int& heart = counters->m_counters[2].m_value;
    int worldNumber = world + 1;
    DetermineNextOrPreviousAvailableWorld__21CSpecialCaseLinkEventCFR6CActori(world, heart);
    switch (type) {
    case kNextHeart:
        heart++;
        DetermineNextOrPreviousAvailableWorld__21CSpecialCaseLinkEventCFR6CActori(world, heart);
        break;
    case kPreviousHeart:
        heart--;
        DetermineNextOrPreviousAvailableWorld__21CSpecialCaseLinkEventCFR6CActori(world, heart);
        break;
    case kFirstMissingHeart: {
        int hearts = CJinxedGame::HeartsInWorld(worldNumber);
        bool isFound = false;
        for (int i = 1; !isFound && i <= hearts; i++) {
            int index = CJinxedGame::AbsoluteHeartNumber(worldNumber, i) - 1;
            if (history->values[index].value == 0) {
                heart = i - 1;
                isFound = true;
            }
        }
        break;
    }
    default:
        heart = 0;
        break;
    }
    if (FindHeart__21CSpecialCaseLinkEventCFR6CActorQ221CSpecialCaseLinkEvent13FindHeartType(*actor.m_level, heart + 1)) actor.HandleCause(6, 0, "HeartChosen");
}

static inline bool IsWorldInPlay(const CLevel* level) {
    int flags = level->m_properties.m_flags;
    int state = level->m_properties.m_state;
    int isWorld = flags & 1;
    if (!isWorld || (flags & 0x100)) return false;
    return !(state & 0x31);
}

// 0x80161C30 (320 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CSpecialCaseLinkEvent::PutLevelsOnStandby() const {
    CJinxedGame* game = _g_JinxedGame;
    for (int i = 0; i < static_cast<int>(game->activeLevels.size()); i++) {
        CLevel* level = game->activeLevels[i];
        if (IsWorldInPlay(level)) SetStandby__6CLevelFi(level, 1);
    }
    for (int i = 0; i < static_cast<int>(game->standbyLevels.size()); i++) {
        CLevel* level = game->standbyLevels[i];
        if (IsWorldInPlay(level)) SetStandby__6CLevelFi(level, 1);
    }
}

static inline float TimerOf(const CActor& actor) { return actor.m_timers.Get() ? actor.m_timers->m_time : 0.0f; }

// 0x80161D70 (280 bytes): gives a text of the credits more time, 1 second for 20 letters
void CSpecialCaseLinkEvent::AdjustCreditTextTimer(CActor& timer, CActor& text) const {
    CWidget* widget = WidgetCast(&text);
    if (widget == 0) {
        LogWarning__5CGameFPCce(_g_Game, "Event to delay credit text: target is not a widget.");
        return;
    }
    float time = TimerOf(timer);
    int length = x_strlen(widget->FinalText());
    const float charactersPerSecond = 20.0f;
    time += length / charactersPerSecond;
    timer.SetTimer(time);
}

// CVexxTimerLinkEvent

const CProperty CVexxTimerLinkEvent::m_MemberProperties[] = {
    {"K", 14, 44, 0},
    {"A", 14, 48, 0},
    {"T", 13, 52, 0},
    {0, 0, 0, 0},
};

inline CVexxTimerLinkEvent::CVexxTimerLinkEvent() {
    m_timer = 0;
    m_action = 0;
    m_time = 0.0f;
}

inline int CVexxTimerLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// 0x80161E88 (512 bytes)
void CVexxTimerLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CJinxedGame* game = _g_JinxedGame;
    CPlayerObject* player = static_cast<CPlayerObject*>(target->m_level->Player(0));
    NarrateLink__5CGameFP6CActorPCce(game, player, "Vexx timer");
    if (player == 0 || !player->HasKind(8)) return;

    const float shortest = 0.0001f;
    float time;
    switch (m_timer) {
    case kSecondTimer:
        time = player->unknown2100;
        break;
    case kDrowning:
        time = player->unknown2096;
        break;
    default:
        time = 0.0f;
        break;
    }

    float newTime = time;
    switch (m_action) {
    case kSet:
        newTime = m_time;
        break;
    case kClear:
        newTime = 0.0f;
        break;
    case kAdd:
        newTime += m_time;
        break;
    case kSubtract:
        newTime = maxFloat(newTime - m_time, float(shortest));
        break;
    case kAtLeast:
        newTime = maxFloat(time, m_time);
        break;
    case kAtMost:
        newTime = minFloat(time, m_time);
        break;
    case kPause:
        if (m_timer == kDrowning) {
            player->PauseDrowningTimer(1);
        } else {
            LogWarning__5CGameFPCce(game, "Vexx timer: Pause only works for drowning");
        }
        break;
    case kUnpause:
        if (m_timer == kDrowning) {
            player->PauseDrowningTimer(0);
        } else {
            LogWarning__5CGameFPCce(game, "Vexx timer: Unpause only works for drowning");
        }
        break;
    }

    switch (m_timer) {
    case kSecondTimer:
        player->unknown2100 = newTime;
        break;
    case kDrowning:
        player->SetDrowningTimer(newTime);
        break;
    }
}

// CVexxCountdownLinkEvent

const CProperty CVexxCountdownLinkEvent::m_MemberProperties[] = {
    {"K", 14, 44, 0},
    {"A", 4, 48, 0},
    {"F", 4, 52, 0},
    {"N", 15, 60, 0},
    {"T", 13, 56, 0},
    {"D", 4, 64, 0},
    {"DP", 4, 68, 0},
    {"BM", 15, 80, 0},
    {0, 0, 0, 0},
};

inline CVexxCountdownLinkEvent::CVexxCountdownLinkEvent() {
    m_countsUp = 0;
    m_actions = kStart;
    m_formatFlags = 0;
    m_time = 0.0f;
    m_decimals = 0;
    m_digits = 1;
}

// The history that the level file gives to an actor, or 0
static inline unsigned int DefaultHistoryOf(const CActor* actor) { return actor->m_specialties.Get() ? actor->m_specialties->m_defaultHistory[0] : 0; }

static inline bool CountsDown(const CCountdownDisplay* display) { return display->m_rate > 0.0f; }

// 0x80162088 (784 bytes)
void CVexxCountdownLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CJinxedGame* game = _g_JinxedGame;
    CLevel* level = target->m_level;

    NarrateLink__5CGameFP6CActorPCce(game, target, "Countdown");
    if (m_actions & kCancelAll) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Vexx countdown: cancel all");
        CCountdownDisplay::Kill(0, level);
    } else if (m_actions & kCancel) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Vexx countdown: cancel '%s'", static_cast<const char*>(m_name));
        CCountdownDisplay::Kill(IsEmpty(m_name) ? 0 : static_cast<const char*>(m_name), level);
    }
    if (m_actions & kStart) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Vexx countdown: start '%s' %fs", static_cast<const char*>(m_name), m_time);
        CCountdownDisplay::Kill(m_name, level);
        StartTimer(*level, target);
    }
    if (m_actions & kRestart) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Vexx countdown: restart '%s' %fs", static_cast<const char*>(m_name), m_time);
        CCountdownDisplay* display = CCountdownDisplay::Find(m_name, level);
        if (display == 0) {
            StartTimer(*level, target);
        } else {
            float time = m_time == 0.0f ? display->m_startTime : m_time;
            display->SetStartTime(time);
            if (CountsDown(display)) {
                display->SetTimer(time);
            } else {
                display->SetTimer(0.0f);
            }
        }
    }
    if (m_actions & kAdd) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Vexx countdown: add '%s' %fs", static_cast<const char*>(m_name), m_time);
        CCountdownDisplay* display = CCountdownDisplay::Find(m_name, level);
        if (display) {
            float time = display->m_time + m_time;
            if (display->m_startTime != 0.0f && time > display->m_startTime) time = display->m_startTime;
            display->SetTimer(time);
        }
    }
    if (m_actions & kPause) {
        CCountdownDisplay* display = CCountdownDisplay::Find(m_name, level);
        if (display) display->Pause(1);
    }
    if (m_actions & kUnpause) {
        CCountdownDisplay* display = CCountdownDisplay::Find(m_name, level);
        if (display) display->Pause(0);
    }
    if (m_actions & kStoreTime) {
        CCountdownDisplay* display = CCountdownDisplay::Find(m_name, level);
        if (display) {
            unsigned int item = m_result.m_id;
            if (item == 0) item = DefaultHistoryOf(target);
            int time = static_cast<int>(display->m_time * 100.0f);
            if (item) SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, time, 0, 0, 1, 0);
        }
    }
}

// 0x80162398 (352 bytes)
CActor* CVexxCountdownLinkEvent::StartTimer(CLevel& level, CActor* actor) const {
    float rate = m_countsUp == 0 ? 1.0f : -1.0f;
    const char* picture = m_picture;
    static CSoundInfo defaultSound;
    if (*picture == 0) picture = DefaultTimerBackground__13ResourceNames;
    const CSoundInfo* sound = &m_sound;
    if (sound->m_number < 0) {
        defaultSound.Parse(DefaultTimerSound__13ResourceNames);
        sound = &defaultSound;
    }
    CCountdownDisplay* display = new CCountdownDisplay(m_time, m_name, actor, rate, picture, sound);
    CCountdownFormat& format = display->m_format;
    format.m_digits = m_digits;
    format.m_decimals = m_decimals;
    format.m_hasMinutes = m_formatFlags & 1;
    format.m_hasZeros = (static_cast<unsigned int>(m_formatFlags) >> 1) & 1;
    while (format.m_digits + format.m_decimals > 3 && format.m_decimals > 0) --format.m_decimals;
    SpawnActor__6CLevelFP6CActorP6CActor(&level, display, 0);
    return display;
}

inline int CVexxCountdownLinkEvent::ParseProperty(CTextFileParser& parser) {
    int isParsed = 0;
    if (parser.GetProperty(this, m_MemberProperties)) {
        isParsed = 1;
        if (m_actions == 0) m_actions = kStart;
    } else if (m_result.ParseProperty(parser, "hf", "hi")) {
        isParsed = 1;
    } else if (parser == "S") {
        if (m_sound.Parse(parser.Value())) isParsed = 1;
    } else {
        isParsed = CLinkEvent::ParseProperty(parser);
    }
    return isParsed;
}

// CVexxConstraintLinkEvent

const CProperty CVexxConstraintLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {"D", 4, 48, 0},
    {0, 0, 0, 0},
};

inline CVexxConstraintLinkEvent::CVexxConstraintLinkEvent() {
    m_allowed = 0;
    m_forbidden = 0;
}

inline void CVexxConstraintLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CPlayerObject* player = static_cast<CPlayerObject*>(_g_JinxedGame->Player());
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Vexx constraint");
    if (player) {
        unsigned int actions = player->m_allowedActions;
        if (m_allowed & 1) {
            actions = ~(m_forbidden >> 1) & 0x7FFFFFFF;
        } else if (m_forbidden & 1) {
            actions = m_allowed >> 1;
        } else {
            actions = (actions | (m_allowed >> 1)) & ~(m_forbidden >> 1);
        }
        player->m_allowedActions = actions;
    }
}

inline int CVexxConstraintLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// CVexxFeaturesLinkEvent

const CProperty CVexxFeaturesLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {0, 0, 0, 0},
};

inline CVexxFeaturesLinkEvent::CVexxFeaturesLinkEvent() : m_flags(0) {}

inline void CVexxFeaturesLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CPlayerObject* player = static_cast<CPlayerObject*>(_g_JinxedGame->Player());
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Vexx Features");
    if (player) {
        if (m_flags & 1) {
            player->BattleCamOn();
        } else if (m_flags & 2) {
            player->BattleCamOff();
        }
        if (m_flags & 4) {
            TwitchIdleAnimsOn__13CPlayerObjectFv(player);
        } else if (m_flags & 8) {
            player->TwitchIdleAnimsOff();
        }
    }
}

inline int CVexxFeaturesLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// CRespawnGameLinkEvent

inline CRespawnGameLinkEvent::CRespawnGameLinkEvent() { m_flags = 0; }

inline int CRespawnGameLinkEvent::ParseProperty(CTextFileParser& parser) {
    int isParsed;
    if (parser.GetProperty(this, m_MemberProperties)) {
        isParsed = 1;
        if (parser == "R") {
            m_fileName = DataFileName__5CGameCFPCc(_g_Game, m_typeName);
            SimplifyPath__5CGameFRQ25x_std6string(m_fileName);
        }
    } else {
        isParsed = CLinkEvent::ParseProperty(parser);
    }
    return isParsed;
}

const CProperty CRespawnGameLinkEvent::m_MemberProperties[] = {
    {"F", 4, 44, 0},
    {"R", 15, 48, 0},
    {0, 0, 0, 0},
};

// CActorTypeInfo has no field for it yet: 16
static inline const char* TypeNameOf(const CActorTypeInfo* info) { return info->m_fileName; }
static inline bool IsWithoutHealth(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }
static inline void GetTypeName(const CActor* actor, const char*& name) {
    if (actor->m_typeInfo) {
        name = TypeNameOf(actor->m_typeInfo);
    } else {
        name = 0;
    }
}

// 0x801624F8 (1140 bytes)
void CRespawnGameLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    CCreature* creature = CreatureCast(target);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Respawn");
    if (creature == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, "Respawn event target was not a creature");
        return;
    }
    const char* type;
    if (static_cast<unsigned int>(LengthOf(m_typeName)) != 0) {
        type = m_typeName;
    } else {
        GetTypeName(creature, type);
    }
    if (type == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, "Cannot determine type of actor to respawn as");
        return;
    }
    if ((m_flags & kOnlyOtherType) && target->m_typeInfo != 0 && x_stricmp(TypeNameOf(target->m_typeInfo), m_fileName) == 0) return;

    CActor* actor = CreateActor__6CLevelCFPCcPCc(level, lbl_80275F58, type);
    if (actor) {
        bool isAtStart = m_flags & kAtStart;
        CCreature* respawned = CreatureCast(actor);
        int lives = creature ? creature->NumberOfReincarnationsLeft() : -1;
        bool isDead = IsWithoutHealth(creature);
        if (!isDead || lives != 0) {
            if (respawned) {
                respawned->m_copyNumber = creature->m_copyNumber + (isDead != 0);
                GetLeashAndPatrolPropertiesFrom__9CCreatureFRC9CCreature(respawned, creature);
                respawned->SetPosition(creature->m_startPosition);
                respawned->SetRotations(StartAngles(creature));
                CGenerator* generator = Generator__9CCreatureCFv(creature);
                if (generator) generator->ReplaceRecords(creature, respawned);
            } else if (isAtStart) {
                actor->SetPosition(creature->m_startPosition);
            } else {
                actor->SetPosition(creature->Position());
            }
            if (respawned) {
                int left = lives;
                if (isDead && left > 0) left--;
                respawned->SetNumberOfReincarnationsLeft(left);
                CActor* spawned;
                if (m_flags & kWhenOutOfView) {
                    spawned = new CCreatureRespawner(respawned, creature->m_respawnTime);
                } else {
                    spawned = respawned;
                }
                SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
            } else {
                SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
            }
            if (!isAtStart) {
                vector3 position = creature->Position();
                if (creature->m_movesOnlyAhead) position.y += 0.7f;
                actor->SetPosition(position);
                actor->SetRotations(creature->m_rotation.Angles());
            } else {
                actor->m_oldParts |= CActor::kRotated;
                actor->m_rotation.EditAngles() = StartAngles(creature);
            }
            if (respawned) {
                TakeLinksFrom__6CActorFR6CActor(respawned, *creature);
                respawned->CopyStateFrom(*creature);
            }
        }
    }
    target->End();
}

// CHudLinkEvent

const CProperty CHudLinkEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {"BM", 15, 48, 0},
    {0, 0, 0, 0},
};

inline CHudLinkEvent::CHudLinkEvent() { m_flags = 0; }

inline int CHudLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// 0x8016296C (516 bytes)
void CHudLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->m_level;
    CNamedActor found = FirstActorByName__10CActorTreeCFPCc(level->m_actors, lbl_80289D44);
    CGameHUD* hud = ActorCast<CGameHUD, &m_dynamic_cast_info__8CGameHUD>(found.m_actor);
    CJinxedGame* game = _g_JinxedGame;
    if (hud == 0) hud = WorldActor_MoveToLevel__FPvP6CLevel(game->worldActor, level);
    if (hud == 0) return;

    CActor* administrator = static_cast<CJinxedLevel*>(level)->m_administrator.Get();
    if (m_flags & 1) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Hud: show bars");
        hud->ShowLetterBoxBars(m_picture);
        hud->DismissCounters(0);
        if (administrator) administrator->HandleCause(6, 0, "LetterBoxOn");
    }
    if (m_flags & 2) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Hud: hide bars");
        hud->HideLetterBoxBars();
        if (administrator) administrator->HandleCause(6, 0, "LetterBoxOff");
    }
    if (m_flags & 4) {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Hud: dismiss counters");
        hud->DismissCounters(0);
    }
}

// CLinkEventXBOXDashboard

const CProperty CLinkEventXBOXDashboard::m_MemberProperties[] = {
    {0, 0, 0, 0},
};

inline CLinkEventXBOXDashboard::CLinkEventXBOXDashboard() {}

inline void CLinkEventXBOXDashboard::Apply(CActor*, CActor*, CActor*) const { OSResetSystem(1, 0, 1); }

inline int CLinkEventXBOXDashboard::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// CSpawnOnLevelReloadLinkEvent

const CProperty CSpawnOnLevelReloadLinkEvent::m_MemberProperties[] = {
    {"N", 15, 44, 0},
    {0, 0, 0, 0},
};

inline CSpawnOnLevelReloadLinkEvent::CSpawnOnLevelReloadLinkEvent() {}

inline int CSpawnOnLevelReloadLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties) || m_history.ParseProperty(parser, "hf", "hi")) return 1;
    return CLinkEvent::ParseProperty(parser);
}

// 0x80162B70 (364 bytes)
void CSpawnOnLevelReloadLinkEvent::Apply(CActor*, CActor*, CActor* target) const {
    CJinxedGame* game = _g_JinxedGame;
    CLevel* level = target->m_level;
    CLevelEntryTask* task = new CLevelEntryTask;
    task->m_typeName = m_typeName;
    task->m_history = m_history;
    task->m_level = level->m_id;
    task->m_position = target->m_position;
    task->m_angles = target->m_rotation.Angles();
    if (task->m_history.m_id == 0) task->m_history.SetHistoryItem(DefaultHistoryOf(target));
    if (LengthOf(task->m_typeName) == 0 && target->m_typeInfo) task->m_typeName = reinterpret_cast<const OwnedString&>(target->m_typeInfo->m_fileName);
    if (LengthOf(task->m_typeName) == 0) {
        LogWarning__5CGameFPCce(game, "Spawn on level load event: no actor type specified.");
        delete task;
    } else {
        NarrateLink__5CGameFP6CActorPCce(game, target, "Spawn on level load: %s", static_cast<const char*>(task->m_typeName));
        Add__15CLevelEntryTasksFP15CLevelEntryTask(game->SetLevelEntryTasks(), task);
    }
}

// CLinkEventToCheckSavedHearts

const CProperty CLinkEventToCheckSavedHearts::m_MemberProperties[] = {
    {0, 0, 0, 0},
};

inline CLinkEventToCheckSavedHearts::CLinkEventToCheckSavedHearts() {}

inline void CLinkEventToCheckSavedHearts::Apply(CActor*, CActor*, CActor*) const { _g_JinxedGame->SetSaveGamesHeartsChecked(); }

inline int CLinkEventToCheckSavedHearts::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// CCommandLinkEvent

const CProperty CCommandLinkEvent::m_MemberProperties[] = {
    {"Co", 14, 44, 0},
    {"M", 15, 48, 0},
    {"X", 13, 52, 0},
    {"Y", 13, 56, 0},
    {"Z", 13, 60, 0},
    {0, 0, 0, 0},
};

inline CCommandLinkEvent::CCommandLinkEvent() {}

inline int CCommandLinkEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// 0x80162CDC (612 bytes)
void CCommandLinkEvent::Apply(CActor*, CActor* source, CActor* target) const {
    CPlayerObject* player;  // both cases use it
    switch (m_command) {
    case 0: {
        CActor* goal = FingeredActor(source);
        if (goal) {
            const vector3& place = PositionOf(goal);
            CCreature* creature = CreatureCast(target);
            if (creature) {
                CommandCreatureToPosition__9CCreatureFRC7vector3(creature, place);
            } else {
                player = PlayerCast(target);
                if (player) CVexxCinemaAI::MakeAI(player, source);
            }
        } else {
            LogWarning__5CGameFPCce(_g_Game, "Command event with empty source finger");
        }
        break;
    }
    case 1: {
        const vector3& place = m_place;
        CCreature* creature = CreatureCast(target);
        if (creature) {
            CommandCreatureToPosition__9CCreatureFRC7vector3(creature, place);
        } else {
            player = PlayerCast(target);
            if (player) CVexxCinemaAI::MakeAI(player, place);
        }
        break;
    }
    }
}

// CVexxLevelEvent

const CProperty CVexxLevelEvent::m_MemberProperties[] = {
    {"A", 4, 44, 0},
    {0, 0, 0, 0},
};

inline CVexxLevelEvent::CVexxLevelEvent() {}

inline void CVexxLevelEvent::Apply(CActor*, CActor*, CActor*) const {
    CJinxedGame* game = _g_JinxedGame;
    if (m_flags & 1) NextFrameResetAllGameLevelsExceptHub__11CJinxedGameFv(game);
    if (m_flags & 2) SetAutomaticPortalsEnabled__7CPortalFi(0);
    if (m_flags & 4) SetAutomaticPortalsEnabled__7CPortalFi(1);
    if (m_flags & 8) RemoveAllGameLevelsExceptHub__11CJinxedGameFv(game);
}

inline int CVexxLevelEvent::ParseProperty(CTextFileParser& parser) {
    if (parser.GetProperty(this, m_MemberProperties)) return 1;
    CLinkEvent::ParseProperty(parser);  // retail has no return here; on the GameCube the caller gets the result of this call
}

// Of an inline function whose separate copy the original linker removed
extern "C" const char lbl_80276A28[] = "Blocking on an async load for CRC=%x.\n";

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x80162F40, and 0x80163EA8 at the end of the file
