// Vexx (GJXP51) - MiniGame::CMiniGameReferee: the rules that all mini games share
// Range: 0x8019CDCC - 0x8019EF88 (8636 bytes, 45 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x8027D6B8-0x8027D948 and .data 0x802A7B40-0x802A7B68, so the constants must stay literals.
#include "game/player.hpp"
#include "game/minigame_referee.hpp"
#include "game/state.hpp"

struct CProperty {
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

// All actors of a level
class CActorTree {
public:
    CActor* m_first;
    int unknown4;
    int m_count;

    class CIterator {
    public:
        CIterator(const CActorTree* tree) : m_actor(tree->m_count != 0 ? tree->m_first : 0) {}
        CActor* operator*() const { return m_actor; }
        bool IsValid() const { return m_actor != 0; }

        CActor* m_actor;
    };
};

class CFont;
struct FontHolder {
    int unknown0;
    CFont* m_font;  // 4
};
struct TextResources {
    int unknown0;
    FontHolder* m_large;  // 4
};
struct CHistories;
struct RefereeGame {
    char unknown0[164];
    TextResources* m_text;    // 164
    int unknown168[2];
    CHistories* m_histories;  // 176
};

// CFont::CPrintParameters
struct PrintParameters {
    int m_flags;             // 0
    float m_x, m_y;          // 4
    int unknown12[2];
    float m_scaleX, m_scaleY;  // 20
    int unknown28[4];
    const CCameraView* m_view;  // 44
    CLevel* m_level;         // 48
    int unknown52[3];
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027D6B8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D6E4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D700[] = "Filename not saved in release builds.";
extern const char lbl_8027D728[] = "";

// Constants that other files read, or that only functions removed by the linker used
extern const float lbl_8027D72C = 6.0f;
extern const float lbl_8027D730 = 3.0f;  // seconds until a player comes back (RingsGameReferee)
extern const char lbl_8027D734[] = "MinigameShadowVexx";

extern RefereeGame* _g_Game;
extern RefereeGame* _g_JinxedGame;
extern const char* m_EmptyData__Q25x_std6string;
extern const char MinigameHistory__13ResourceNames[];  // the file of the history items of the mini games
extern const char GameHistory__13ResourceNames[];  // the file of the history items of the game
extern int m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;

void LogWarning__5CGameFPCce(RefereeGame*, const char* format, ...);
void* FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char* file, unsigned short number);
int HistoryItemValue__5CGameFUi(RefereeGame*, void* item);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(RefereeGame*, void* item, int value, int, int, int, CLevel*);
void RestartLevel__11CJinxedGameFPCcPCc(RefereeGame*, const char*, const char*);
void getWorldLimits(const CLevel*, vector3*, vector3*) __asm__("safe_get_world_limits");
struct FoundActor { CActor* m_actor; };
void FirstActorByName__10CActorTreeCFPCc(FoundActor* found, const CActorTree*, const char* name, ...);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const CProperty* properties);
void fn_802256C0(CActorTree::CIterator*);  // the next actor
CJoystick* Joystick__6CActorFv(CActor*);
void SetPlayerNumber__13CPlayerObjectFi(CPlayerObject*, int number);
void SetMiniGameAI__13CPlayerObjectFP6CActor(CPlayerObject*, CActor* ai);  // sets m_miniGameAI
int x_strcmp__FPCcT0(const char*, const char*);
float x_1oversqrt__Ff(float);
void x_format__Q25x_std6stringFPCce(void*, const char* format, ...);
void Delete__Q25x_std6stringFv(void*);
void PointToScreen__4viewQ24view6systemRC7vector3R7vector3(const CCameraView*, int system, const vector3& point, vector3& screen);
void GetSize__5CFontCFPCcRfRf(const CFont*, const char* text, float& width, float& height);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(const CFont*, const char* text, const PrintParameters&);
void __sinit_Referee_cpp(int construct, int priority);
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031E774).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace MiniGame {

// The states of the referee. Class names from the PS2 build. Method tables: 0x802B6888, 0x802B6858 and 0x802B6828
class CStatePlayRound : public CState {
public:
    virtual ~CStatePlayRound();
    virtual void Setup(CStateMachine* machine);
    virtual CState* Update(float time, CStateMachine* machine);
    virtual void Exit(CStateMachine* machine);
};
class CStateEndRound : public CState {
public:
    virtual ~CStateEndRound();
    virtual void Setup(CStateMachine* machine);
    virtual CState* Update(float time, CStateMachine* machine);
    virtual void Exit(CStateMachine* machine);
};
class CStateEndGame : public CState {
public:
    virtual ~CStateEndGame();
    virtual void Setup(CStateMachine* machine);
    virtual CState* Update(float time, CStateMachine* machine);
    virtual void Exit(CStateMachine* machine);
};

// The opponents that take over a player. Two empty policy classes say what the player does and what happens after it: they are copies of the
// template CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy> of the PS2 build, of the one of CFallAwayGameReferee
// <NoControlWhileFallingBehavior, RestorePlayerControl>, and of a third one that only this version has (INFERRED: WaitForRespawnBehavior).
// The compiler copies the empty policy as one byte.
struct Behavior {};
struct ReleasePolicy {};
#define TAKE_AWAY_CONTROL(name) \
    class name : public CJinxedMiniGameAI { \
    public: \
        name(CPlayerObject* player, ReleasePolicy policy = ReleasePolicy()) : CJinxedMiniGameAI(1), m_behavior(), m_policy(policy) { m_body = player; } \
        virtual void Setup(); \
        virtual ~name(); \
        virtual int ShouldUpdate() const; \
        virtual void StartAI(); \
        Behavior m_behavior;     /* 744 */ \
        ReleasePolicy m_policy;  /* 745 */ \
    };
TAKE_AWAY_CONTROL(CWaitForRespawnAI)
TAKE_AWAY_CONTROL(CWaitForRoundStartAI)
TAKE_AWAY_CONTROL(CNoControlWhileFallingAI)
#undef TAKE_AWAY_CONTROL

static inline CMiniGameReferee* RefereeOf(CLevel* level) { return static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(level)->m_referee); }
static inline int HasOpponent(const CPlayerObject* player) {
    int has = 1;
    if (!player->m_miniGameAI) has = 0;
    return has;
}
static inline CJinxedMiniGameAI* OpponentOf(const CPlayerObject* player) { return static_cast<CJinxedMiniGameAI*>(player->GetMiniGameAI()); }
static inline CPlayerObject* PlayerOf(const CLevel* level, int i) { return static_cast<CPlayerObject*>(level->Player(i)); }
static inline int IsDead(const CActor* actor) {
    const CActorHealth* health = actor->m_health.Get();
    return health == 0 || health->m_health <= 0.0f;
}
static inline int IsRoundOver(const CMiniGameReferee* referee) {
    int isOver = 0;
    if (referee->m_roundTime > 30.0f || IsDead(referee->m_vexx)) isOver = 1;
    return isOver;
}
static inline void SetHistory(const char* file, unsigned short number, int value) {
    RefereeGame* game = _g_JinxedGame;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, file, number), value, 0, 0, 1, 0);
}
static inline int History(const char* file, unsigned short number) {
    RefereeGame* game = _g_JinxedGame;
    return HistoryItemValue__5CGameFUi(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, file, number));
}
static inline void SetOpponent(CMiniGameReferee* referee, int number, CActor* opponent) { referee->m_opponents[number] = opponent; }
static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

extern "C" const CProperty MemberProperties__Q28MiniGame16CMiniGameReferee[] = {
    {"KnockupStrong", 13, 648, 0},
    {"KnockupWeak", 13, 652, 0},
    {"UppercutKnockAway", 13, 656, 0},
    {"Punch3KnockAway", 13, 660, 0},
    {0, 0, 0, 0},
};

static inline void Clear(vector3& v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

// 0x8019CDCC (244 bytes)
CMiniGameReferee::CMiniGameReferee(unsigned int states) : CStateMachine(states) {
    m_roundTime = -1.0f;
    m_best = 0;
    m_worst = 0;
    m_playerCount = 4;
    m_activeCount = 4;
    m_lastPlayer = 0;
    unknown688 = 0;
    m_isPlaying = 0;
    m_resetsHistory = 1;
    m_isNextRound = 0;
    Clear(m_low);
    Clear(m_high);
    m_arena = 0;
    m_vexx = 0;
    m_shadow = 0;
    m_knockUpStrong = 0.0f;
    m_knockUpWeak = 0.0f;
    m_uppercutKnockAway = 0.0f;
    m_punch3KnockAway = 0.0f;
    for (int i = 0; i < 4; i++) {
        m_players[i] = 0;
        m_activePlayers[i] = 0;
        m_outTime[i] = -1.0f;
        m_joysticks[i] = -1;
        unknown820[i] = 0;
        m_scores[i] = 0;
        m_opponents[i] = 0;
    }
}

extern "C" const char lbl_8027D7E0[] = "Level %s has multiple mini-game referees.";
static const char* POINT_1_NAME __attribute__((aligned(8))) = "VexxPoint1";
static const char* POINT_2_NAME = "VexxPoint2";
static const char* POINT_3_NAME = "VexxPoint3";
static const char* ARENA_NAME = "ArenaRegion";
static const char* SHADOW_NAME = "VEXXCURSOR";

// 0x8019CEC0 (1424 bytes): finds the arena, makes the shadows of Vexx that are still in the game, and gives each an opponent.
void CMiniGameReferee::Setup() {
    m_isPlaying = 0;
    CJinxedLevel* level = static_cast<CJinxedLevel*>(m_level);
    if (level->m_referee)
        LogWarning__5CGameFPCce(_g_Game, lbl_8027D7E0, level->m_properties.unknown28);
    level->m_referee = this;
    getWorldLimits(level, &m_high, &m_low);
    m_center = m_high + m_low;
    m_center *= 0.5f;
    CActor::Setup();
    AddState(0, new CStatePlayRound);
    AddState(1, new CStateEndRound);
    AddState(2, new CStateEndGame);

    CActor* points[3];
    for (CActorTree::CIterator it(m_level->m_actors); it.IsValid(); fn_802256C0(&it)) {
        if (x_strcmp__FPCcT0((*it)->m_name, POINT_1_NAME) == 0)
            points[0] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_2_NAME) == 0)
            points[1] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_3_NAME) == 0)
            points[2] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, ARENA_NAME) == 0)
            m_arena = reinterpret_cast<CRegion*>(*it);
        else if (x_strcmp__FPCcT0((*it)->m_name, SHADOW_NAME) == 0)
            m_shadow = *it;
    }
    if (!m_arena)
        LogWarning__5CGameFPCce(_g_Game, "Arena did not have bounding region.");

    int shadows = 3 - History(MinigameHistory__13ResourceNames, 21);
    int i;
    for (i = 0; i < shadows; i++) {
        HandleCause(6, this, "SpawnShadowVexx");
        CActor* shadow = m_associates.Get() ? m_associates->m_fingered.Get() : 0;
        CActor* point = points[i];
        shadow->AddAssociatesIntermediate()->m_fingered.Link(point);
        vector3 position = points[i]->m_position;
        position.y += 0.6f;
        shadow->SetPosition(position);
        CJinxedMiniGameAI* ai = static_cast<CJinxedMiniGameAI*>(SpawnAI());
        ai->SetPosition(points[i]->m_position);
        ai->m_body = shadow;
        SetMiniGameAI__13CPlayerObjectFP6CActor(static_cast<CPlayerObject*>(shadow), ai);
        ai->MoveTo(m_position);
        m_level->SpawnActor(ai, 0);
    }
    m_lastPlayer = shadows;
    m_playerCount = shadows + 1;
    for (i = 0; i < m_playerCount; i++) {
        CPlayerObject* player = PlayerOf(m_level, i);
        if (!HasOpponent(player))
            m_vexx = player;
        else
            player->m_ignores |= 8;
        m_players[i] = player;
        m_activePlayers[i] = player;
        player->m_playerIndex = i;
    }
    int number = 0;
    for (i = 0; i < m_lastPlayer + 1; i++) {
        CPlayerObject* player = PlayerOf(m_level, i);
        if (!HasOpponent(player)) {
            SetPlayerNumber__13CPlayerObjectFi(player, number);
            CWaitForRoundStartAI* ai = new CWaitForRoundStartAI(player);
            m_level->SpawnActor(ai, 0);
            ai->StartAI();
            SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
            ai->MoveTo(m_position);
            player->m_oldParts |= 2;
            player->m_rotation.EditAngles().y += player->YawTo(m_position);
            number++;
        }
    }
}

// 0x8019D450 (396 bytes)
void CMiniGameReferee::Begin() {
    static int IdLookupTbl[] = {0, 1, 2, 3};
    SetHistory(GameHistory__13ResourceNames, 128, 1);
    CActor::Begin();
    SetState(m_states.m_first[0]);
    int i;
    for (i = 0; i < m_playerCount; i++) {
        CPlayerObject* player = m_players[i];
        int isActive = 0;
        if (player->m_joystick && player->JoystickIsActive())
            isActive = 1;
        if (isActive) {
            int number = Joystick__6CActorFv(player)->m_number;
            m_joysticks[player->m_playerIndex] = IdLookupTbl[number];
        }
        if (HasOpponent(player))
            OpponentOf(player)->StartAI();
    }
    for (i = 0; i < m_lastPlayer + 1; i++) {
        if (m_joysticks[i] == -1)
            m_joysticks[i] = IdLookupTbl[i];
    }
}

// 0x8019D5DC (536 bytes): lists the players, and those who are still in the arena. A player who fell out gets an opponent that waits.
void CMiniGameReferee::Update(float time) {
    if (m_isPlaying)
        m_roundTime += time;
    m_playerCount = 0;
    m_activeCount = 0;
    int count = m_lastPlayer + 1;
    for (int i = 0; i < count; i++) {
        CPlayerObject* player = PlayerOf(m_level, i);
        m_players[m_playerCount++] = player;
        player->AddHealthInfoIntermediate()->m_hitStunLeft = 0.0f;
        int number = player->m_playerIndex;
        if (!HasActorFallenOutOfArena(player)) {
            m_activePlayers[m_activeCount++] = player;
            m_outTime[number] = -1.0f;
        } else if (GameIsOver()) {
            if (m_outTime[number] < 0.0f)
                m_outTime[number] = 0.0f;
            m_outTime[number] += time;
            if (m_outTime[number] >= 1.0f) {
                m_outTime[number] = -1.0f;
                CActor* previous = player->GetMiniGameAI();
                CWaitForRespawnAI* ai = new CWaitForRespawnAI(player);
                m_level->SpawnActor(ai, 0);
                ai->StartAI();
                SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
                if (previous) {
                    int number = player->m_playerIndex;
                    previous->End();
                    SetOpponent(this, number, 0);
                }
            }
        }
    }
    CStateMachine::Update(time);
}

// An x_std::string that this file makes
struct ScoreText {
    ScoreText() : m_text(m_EmptyData__Q25x_std6string) {}
    ~ScoreText() {
        if (m_text != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this);
    }
    const char* m_text;
};

// 0x8019D7F4 (228 bytes): the score above each player
void CMiniGameReferee::Render() {
    CActor::Render();
    if (m_isPlaying && !GameIsOver()) {
        for (int i = 0; i < m_lastPlayer + 1; ++i) {
            CActor* player = m_level->Player(i);
            if (player->m_isActive) {
                ScoreText text;
                x_format__Q25x_std6stringFPCce(&text, "%d", GetScore(player));
                RenderTextOverActor(player, text.m_text);
            }
        }
    }
}

extern "C" {
extern const char lbl_8027D894[] = "RoundStart";
extern const char lbl_8027D8A0[] = "nextround";
}

// 0x8019D8D8 (316 bytes)
void CMiniGameReferee::AssignRanks() {
    CPlayerObject* best = 0;
    int highest = 0;
    int count = m_playerCount;
    int own = GetScore(m_vexx);
    int i;
    CPlayerObject* player;
    int score;
    for (i = 0; i < count; i++) {
        player = m_players[i];
        if (HasOpponent(player)) {
            score = GetScore(player);
            if (best == 0 || score > highest) {
                highest = score;
                best = player;
            }
        }
    }
    CPlayerObject* worst = 0;
    int lowest = 0;
    for (i = 0; i < count; i++) {
        player = m_players[i];
        if (HasOpponent(player)) {
            score = GetScore(player);
            if (worst == 0 || score < lowest) {
                lowest = score;
                worst = player;
            }
        }
    }
    if (own >= highest)
        best = static_cast<CPlayerObject*>(m_vexx);
    else if (own < lowest)
        worst = static_cast<CPlayerObject*>(m_vexx);
    m_worst = worst;
    m_best = best;
}

static inline bool IsOfKind(const CActor* actor, unsigned int kind) { return (actor->m_kinds & kind) != 0; }
static inline bool IsControlled(const CPlayerObject* player) { return player->m_miniGameAI != 0; }
static inline float Absolute(float value) { return value < 0.0f ? -value : value; }
static inline float ModeTimeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_time : 0.0f; }
static inline int AttackBit(int attack) { return 1 << (attack - 1); }
static inline bool IsPlayerDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }
static inline CPlayerObject* PlayerCast(CActor* actor) { return actor ? (IsOfKind(actor, CActor::kCanPickUp) ? static_cast<CPlayerObject*>(actor) : 0) : 0; }

// 0x8019DA14 (1144 bytes): one player hits another. The result is not 0 when nothing more should happen.
int CMiniGameReferee::NotifyOfPlayerDamage(CPlayerObject* player, float damage, int kind, CActor* source) {
    const float sameTime = 0.5f;
    int handled = 0;
    if ((source && IsOfKind(source, CActor::kCanPickUp) && IsControlled(player) && IsControlled(static_cast<CPlayerObject*>(source))) || kind == 8
        || kind == 1)
        return 1;
    CPlayerObject* attacker = PlayerCast(source);
    if (attacker != player && attacker) {
        int hit = attacker->unknown1984;
        int isSame = player->unknown652 == hit;
        handled = handled || isSame || IsPlayerKnockedBack(player);
        player->unknown652 = hit;
        int attack = attacker->unknown1980;
        if (attack == 0)
            attack = m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
        if (attack == 0) {
            handled = 1;
        } else {
            if (!isSame) {
                switch (DetermineAttackResult(player, attacker)) {
                case 0:
                    if (Absolute(ModeTimeOf(attacker) - ModeTimeOf(player)) < sameTime) {
                        handled = 1;
                        if (AttackBit(attack) && AttackBit(player->unknown1980)) {
                            int mode = ModeOf(player);
                            KnockPlayerBack(player, attacker, ModeOf(attacker));
                            KnockPlayerBack(attacker, player, mode);
                        }
                    }
                    break;
                case 1:
                    handled = 1;
                    attacker->HandleFlinch(player->m_position);
                    break;
                case 2:
                    handled = 0;
                    break;
                }
                if (!handled) {
                    switch (ModeOf(attacker)) {
                    case 57:
                        player->HandleFlinch(attacker->m_position);
                        break;
                    case 58:
                        player->HandleFlinch(attacker->m_position);
                        break;
                    case 59:
                        if (AttackBit(attack) && !IsPlayerDead(player))
                            KnockPlayerBack(player, attacker, ModeOf(attacker));
                        break;
                    case 61:
                    case 91:
                    case 191:
                        if (AttackBit(attack) && !IsPlayerDead(player))
                            KnockPlayerBack(player, attacker, ModeOf(attacker));
                        break;
                    }
                }
            }
            if (!handled)
                NotifyOfAttackToOtherPlayer(attacker, damage, kind, player);
        }
    }
    if (IsControlled(player) && !handled)
        OpponentOf(player)->HandleDamage(source);
    return handled;
}

static inline bool Normalize(vector3& v) {
    float squared = v.LengthSquared();
    bool isLong = squared >= 1e-25f;
    if (isLong)
        v *= x_1oversqrt__Ff(squared);
    return isLong;
}

// 0x8019DE8C (356 bytes): the modes are those of the attacks
void CMiniGameReferee::KnockPlayerBack(CPlayerObject* player, const CActor* source, int mode) const {
    vector3 away = source->ForwardInWorld();
    Normalize(away);
    if (mode == 61 || mode == 191) {
        away.x *= m_uppercutKnockAway;
        away.y = m_knockUpStrong;
        away.z *= m_uppercutKnockAway;
    } else if (mode == 57 || mode == 58) {
        away.y = m_knockUpWeak;
    } else if (mode <= 59) {
        // As in retail: x twice, and z not at all. A port should scale z.
        away.x *= m_punch3KnockAway;
        away.x *= m_punch3KnockAway;
        away.y = m_knockUpStrong;
    } else if (mode == 91) {
        away.y = m_knockUpStrong;
    }
    if (!player->m_physics) player->AddPhysics();
    player->m_physics->m_velocity = away;
    player->HandleKnocked();
}

// 0x8019DFF0 (524 bytes)
void CMiniGameReferee::RenderTextOverActor(CActor* actor, const char* text) {
    CCamera* camera = m_level->m_renderCamera;
    if (HasActorFallenOutOfArena(actor)) return;
    if (text == 0 || *text == 0) return;
    if (camera == 0) return;
    CFont* font = _g_Game->m_text->m_large->m_font;
    PrintParameters parameters;
    CCameraView view = *camera->View();
    const vector3& place = actor->m_position;
    vector3 position = place;
    position.y += 1.25f;
    vector3 screen;
    PointToScreen__4viewQ24view6systemRC7vector3R7vector3(&view, 0, position, screen);
    float width, height;
    GetSize__5CFontCFPCcRfRf(font, text, width, height);
    float halfWidth = width * 0.5f;
    float halfHeight = height * 0.5f;
    parameters.m_flags = 52;
    parameters.m_x = screen.x - halfWidth;
    parameters.m_y = screen.y - halfHeight;
    parameters.m_scaleX = 1.0f;
    parameters.m_scaleY = 1.0f;
    parameters.m_view = &view;
    parameters.m_level = m_level;
    PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(font, text, parameters);
}

// 0x8019E1FC (256 bytes): counts the rounds.
CState* CStatePlayRound::Update(float, CStateMachine* machine) {
    if (IsRoundOver(RefereeOf(machine->m_level))) {
        int rounds = History(MinigameHistory__13ResourceNames, 21) + 1;
        SetHistory(MinigameHistory__13ResourceNames, 21, rounds);
        return machine->m_states.m_first[1];
    }
    return 0;
}

static const char* PLAYER_LOST_CAUSE_NAME = "PlayerLost";

// 0x8019E2FC (704 bytes): writes the result, and stops all players.
void CStateEndRound::Setup(CStateMachine* machine) {
    CMiniGameReferee* referee = static_cast<CMiniGameReferee*>(machine);
    referee->AssignRanks();
    CActor* worst = referee->m_worst;
    CActor* best = referee->m_best;
    referee->m_shadow->SetRendered(0);
    if (worst == referee->m_vexx) {
        SetHistory(MinigameHistory__13ResourceNames, 21, 0);
        referee->HandleCause(6, referee, PLAYER_LOST_CAUSE_NAME);
    }
    if (best == referee->m_vexx) {
        int isLastRound = 0;
        if (IsRoundOver(referee) && referee->m_playerCount <= 2)
            isLastRound = 1;
        if (isLastRound)
            SetHistory(MinigameHistory__13ResourceNames, 28, 1);
        else
            SetHistory(MinigameHistory__13ResourceNames, 29, 1);
    } else {
        if (!IsDead(referee->m_vexx))
            SetHistory(MinigameHistory__13ResourceNames, 29, 1);
    }
    int count = referee->m_playerCount;
    for (int i = 0; i < count; i++) {
        CPlayerObject* player = referee->m_players[i];
        CActor* previous = player->GetMiniGameAI();
        CWaitForRespawnAI* ai = new CWaitForRespawnAI(player);
        referee->m_level->SpawnActor(ai, 0);
        ai->StartAI();
        SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
        if (previous) {
            int number = player->m_playerIndex;
            previous->End();
            SetOpponent(referee, number, 0);
        }
    }
}

// 0x8019E5BC (340 bytes): after three rounds that Vexx has won, the heart appears.
CState* CStateEndRound::Update(float, CStateMachine* machine) {
    CMiniGameReferee* referee = static_cast<CMiniGameReferee*>(machine);
    CActor* best = referee->m_best;
    if (!referee->m_isNextRound)
        return 0;
    if (best && best == referee->m_vexx) {
        if (History(MinigameHistory__13ResourceNames, 21) == 3) {
            FoundActor heart;
            FirstActorByName__10CActorTreeCFPCc(&heart, referee->m_level->m_actors, "wraithheart");
            heart.m_actor->SetActive(1);
            SetHistory(MinigameHistory__13ResourceNames, 21, 0);
            return referee->m_states.m_first[2];
        }
        referee->m_resetsHistory = 0;
        RestartLevel__11CJinxedGameFPCcPCc(_g_JinxedGame, 0, 0);
        return 0;
    }
    if (!IsDead(referee->m_vexx)) {
        referee->m_resetsHistory = 0;
        RestartLevel__11CJinxedGameFPCcPCc(_g_JinxedGame, 0, 0);
    }
    return 0;
}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_8027D8F0[] = "Blocking on an async load for CRC=%x.\n";

// 0x8019E710 (40 bytes)
void __sinit_Referee_cpp(int construct, int priority) {
    if (priority == 65535 && construct)
        staticObject.m_value = 0;
}
}

// 0x8019E738 (48 bytes)
CStateEndGame::~CStateEndGame() {}

// 0x8019E768 (156 bytes)
CMiniGameReferee::~CMiniGameReferee() {
    SetHistory(GameHistory__13ResourceNames, 128, 0);
    if (m_resetsHistory) {
        m_resetsHistory = 0;
        CMiniGameReferee::ResetHistoryToStartOfGame();
    }
}

// 0x8019E804 (104 bytes)
int CMiniGameReferee::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__Q28MiniGame16CMiniGameReferee))
        found = 1;
    else if (CActor::ParseProperty(parser))
        found = 1;
    return found;
}

// 0x8019E86C (196 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CMiniGameReferee::HandleBeingRemovedFromLevel() {
    for (int i = 0; i < m_lastPlayer + 1; i++) {
        CPlayerObject* player = PlayerOf(m_level, i);
        if (HasOpponent(player))
            player->GetMiniGameAI()->End();
    }
    if (m_resetsHistory) {
        m_resetsHistory = 0;
        ResetHistoryToStartOfGame();
    }
    CActor::HandleBeingRemovedFromLevel();
}

// 0x8019E930 (32 bytes)
void CMiniGameReferee::End() { CStateMachine::End(); }

// 0x8019E950 (36 bytes): is the actor below the level?
int CMiniGameReferee::HasActorFallenOutOfArena(CActor* actor) const { return actor->m_position.y < m_low.y - 2.0f; }

// 0x8019E974 (128 bytes)
void CMiniGameReferee::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    CActor::HandleHey(caller, other, message, range);
    if (x_strcmp__FPCcT0(message, lbl_8027D894) == 0) {
        m_isPlaying = 1;
        m_roundTime = 0.0f;
    } else if (x_strcmp__FPCcT0(message, lbl_8027D8A0) == 0) {
        m_isNextRound = 1;
    }
}

// 0x8019E9F4 (92 bytes)
int CMiniGameReferee::RoundOver() { return IsRoundOver(this); }

// 0x8019EA50 (120 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CMiniGameReferee::GameIsOver() {
    int isLast = 0;
    if (IsRoundOver(this) && m_playerCount <= 2)
        isLast = 1;
    return isLast;
}

// 0x8019EAC8 (128 bytes): back into the arena, from above
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CMiniGameReferee::RespawnPlayer(CPlayerObject* player) {
    vector3 position = HasOpponent(player) ? player->m_miniGameAI->m_position : player->m_startPosition;
    position.y += 5.0f;
    player->SetPosition(position);
    return 1;
}

// 0x8019EB48 (84 bytes)
void CMiniGameReferee::NotifyOfPlayerCollision(CPlayerObject* player, CActor* other) {
    if (HasOpponent(player))
        OpponentOf(player)->HandleCollision(other);
}

// 0x8019EB9C (8 bytes)
int CMiniGameReferee::NotifyOfActionButtonPress(CPlayerObject*) { return 0; }

// 0x8019EBA4 (92 bytes): nobody collides with a dead player.
int CMiniGameReferee::NoCollisionWith(const CPlayerObject* player, const CActor* other) const {
    int none = 0;
    if (other->HasKind(CActor::kCanPickUp) && IsDead(player))
        none = 1;
    return none;
}

// 0x8019EC00 (84 bytes)
void CMiniGameReferee::NotifyOfAttackToOtherPlayer(CPlayerObject* player, float, int, CPlayerObject* other) {
    if (HasOpponent(player))
        OpponentOf(player)->HandleSuccessfulAttack(other);
}

// 0x8019EC54 (12 bytes): nobody loses health.
float CMiniGameReferee::DamageMultiplier(const CActor*) const { return 0.0f; }

// 0x8019EC60 (144 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void* CMiniGameReferee::TakeAwayControlWhileFalling(CPlayerObject* player) {
    CNoControlWhileFallingAI* ai = new CNoControlWhileFallingAI(player);
    m_level->SpawnActor(ai, 0);
    ai->StartAI();
    SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
    return ai;
}

// 0x8019ECF0 (20 bytes) and 0x8019ED04 (28 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CMiniGameReferee::GetScore(CActor* player) { return m_scores[static_cast<CPlayerObject*>(player)->m_playerIndex]; }
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CMiniGameReferee::AddToScore(CPlayerObject* player, int points) { m_scores[player->m_playerIndex] += points; }

static inline int ModeIn(const CActor* actor) {
    return actor->m_mode.IsNull() ? 0 : actor->m_mode->m_current;
}

// 0x8019ED20 (148 bytes)
int CMiniGameReferee::IsPlayerStunned(CActor* actor) const {
    int isStunned = 0;
    if (static_cast<CPlayerObject*>(actor)->IsFlinching() || ModeIn(actor) == 102 || ModeIn(actor) == 103 || ModeIn(actor) == 104)
        isStunned = 1;
    return isStunned;
}

// 0x8019EDB4 (36 bytes)
int CMiniGameReferee::IsPlayerKnockedBack(CActor* actor) const { return ModeOf(actor) == 102; }

// 0x8019EDD8 (108 bytes): 0 for equal attacks, 1 when the player who is hit has the stronger one, 2 when the attack works.
int CMiniGameReferee::DetermineAttackResult(CPlayerObject* player, CPlayerObject* attacker) const {
    int own = AttackModeToAttackStrLevel(player);
    int other = AttackModeToAttackStrLevel(attacker);
    if (own == 0 || other == 0)
        return 2;
    if (own == other)
        return 0;
    if (own > other)
        return 1;
    return 2;
}

// 0x8019EE44 (60 bytes)
int CMiniGameReferee::AttackModeToAttackStrLevel(const CPlayerObject* player) const {
    int mode = ModeOf(player);
    int level = 0;
    if (mode >= 57 && mode <= 59)
        level = 1;
    else if (mode == 61)
        level = 2;
    return level;
}

// 0x8019EE80 (96 bytes)
void CMiniGameReferee::ResetHistoryToStartOfGame() const { SetHistory(MinigameHistory__13ResourceNames, 21, 0); }

// Constants that other files read, or that only functions removed by the linker used. INFERRED: the type of the last two.
extern "C" {
extern const float lbl_8027D93C = 0.0f;
extern const float lbl_8027D940 = 0.0f;
extern const float lbl_8027D944 = 0.0f;
}

// 0x8019EEE0 - 0x8019EF5C
CStatePlayRound::~CStatePlayRound() {}
void CStatePlayRound::Setup(CStateMachine*) {}
void CStatePlayRound::Exit(CStateMachine*) {}
CStateEndRound::~CStateEndRound() {}
void CStateEndRound::Exit(CStateMachine*) {}
void CStateEndGame::Setup(CStateMachine*) {}
CState* CStateEndGame::Update(float, CStateMachine*) { return 0; }
void CStateEndGame::Exit(CStateMachine*) {}

}

// 0x8019EF5C (44 bytes): the static initializer
extern "C" void _GLOBAL__I_Referee_cpp() { __sinit_Referee_cpp(1, 65535); }
