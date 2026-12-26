// Vexx (GJXP51) - MiniGame::CFallAwayGameReferee: the rules of the game with the platforms that fall away
// Range: 0x8019C024 - 0x8019CDCC (3496 bytes, 24 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x8027D59C-0x8027D6B8 and .data 0x802A7B38-0x802A7B40, so the constants must stay literals.
#include "game/fall_away_game.hpp"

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
        int IsValid() const { return m_actor != 0; }

        CActor* m_actor;
    };
};

namespace MiniGame {

}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027D59C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D5C8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D5E4[] = "Filename not saved in release builds.";
extern const char lbl_8027D60C[] = "";

extern const float lbl_8027D730;  // 3 seconds, until a player comes back. It belongs to Referee.cpp.

int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const CProperty* properties);
int x_strcmp__FPCcT0(const char*, const char*);
void __pp__Q210CActorTree14CConstIteratorFv(CActorTree::CIterator*);          // the next actor
void clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(VectorOf<CBaseVexxAI::CStep>*);   // clear
void ForgetPlatforms__Q28MiniGame15CFallAwayGameAIFv(CActor* ai);                      // a function of CFallAwayGameAI: starts again
void* __ct__Q28MiniGame15CFallAwayGameAIFv(void*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CActor*, int kinds,
                                                                                                  const vector3& start, const vector3& movement, float radius);
void __sinit_FallAwayGameReferee_cpp(int construct, int priority);
}

static const char* PLATFORM_NAME __attribute__((aligned(8))) = "Game2_Fallaways";
static const char* TRIGGER_NAME = "TriggeredPlatform";

extern "C" {
// A constant that only a function removed by the linker used. INFERRED: its type.
extern const float lbl_8027D634 = 4.0f;
extern const CProperty MemberProperties__Q28MiniGame20CFallAwayGameReferee[] = {{0, 0, 0, 0}};
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031E76C).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace MiniGame {

static inline int HasOpponent(const CPlayerObject* player) { return player->m_miniGameAI != 0; }
static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }

// 0x8019C024 (648 bytes)
void CFallAwayGameReferee::Update(float time) {
    CMiniGameReferee::Update(time);
    if (!m_isPlaying)
        return;
    int isOver = RoundOver();
    if (isOver) {
        if (!m_isReset) {
            m_isReset = 1;
            CActorTree::CIterator it(m_level->m_actors);
            while (it.IsValid()) {
                if (x_strcmp__FPCcT0((*it)->m_name, "region") != 0) {
                    __pp__Q210CActorTree14CConstIteratorFv(&it);
                } else {
                    (*it)->End();
                    break;
                }
            }
            m_platformArena->ResetPlatforms();
        }
        return;
    }
    m_platformArena->Update(time);
    int count = m_playerCount;
    for (int i = 0; i < count; i++) {
        CPlayerObject* player = m_players[i];
        if (!isOver && !IsDead(player) && HasActorFallenOutOfArena(player)) {
            int number = player->m_playerIndex;
            if (m_timeOut[number] < 0.0f) {
                m_timeOut[number] = 0.0f;
                if (HasOpponent(player)) {
                    VectorOf<CBaseVexxAI::CStep>* steps = &static_cast<CJinxedMiniGameAI*>(player->GetMiniGameAI())->m_steps;
                    if (steps->HasItems())
                        clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(steps);
                    ForgetPlatforms__Q28MiniGame15CFallAwayGameAIFv(player->m_miniGameAI);
                }
                if (player == m_vexx)
                    m_shadow->SetRendered(0);
            }
            m_timeOut[number] += time;
            if (m_timeOut[number] >= lbl_8027D730 && RespawnPlayer(player)) {
                if (player == m_vexx)
                    m_shadow->SetRendered(1);
                TakeAwayControlWhileFalling(player);
            }
        }
    }
}

// 0x8019C2AC (284 bytes): puts the player above a free platform.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CFallAwayGameReferee::RespawnPlayer(CPlayerObject* player) {
    int count = m_platformArena->m_platforms.size();
    for (int i = 0; i < count; i++) {
        ArenaPlatform& place = m_platformArena->m_platforms[i];
        vector3 position = place.m_platform->m_position;
        if (!place.m_platform->m_isActive)
            continue;
        if (place.m_player)
            continue;
        if (place.m_platform->m_guest)
            continue;
        m_timeOut[player->m_playerIndex] = -1.0f;
        position.y += 5.0f;
        player->SetPosition(position);
        player->SetCollides(1);
        place.m_player = player;
        place.m_platform->m_guest = player;
        return 1;
    }
    return 0;
}

static inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    float z = a->m_position.z - b->m_position.z;
    float x = a->m_position.x - b->m_position.x;
    return x * x + z * z;
}

// 0x8019C3C8 (460 bytes): finds the platforms, and the neighbors of each.
CFallAwayArena::CFallAwayArena(CLevel* level) : m_level(level) {
    for (CActorTree::CIterator it(level->m_actors); it.IsValid(); __pp__Q210CActorTree14CConstIteratorFv(&it)) {
        CFallAwayPlatform* platform = static_cast<CFallAwayPlatform*>(*it);
        if (x_strcmp__FPCcT0(platform->m_name, PLATFORM_NAME) == 0) {
            platform->m_number = m_platforms.size();
            platform->m_arena = this;
            m_platforms.push_back(ArenaPlatform(platform, 0));
        }
    }
    int count = m_platforms.size();
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            if (i != j) {
                if (FlatDistanceSquared(m_platforms[i].m_platform, m_platforms[j].m_platform) <= 4.01f)
                    m_platforms[i].m_neighbors.push_back(j);
            }
        }
    }
}

// Holds the referee of the level and converts to a plain pointer. INFERRED: the level returns it by value, so the compiler does not know that
// the copied word is a pointer, and that decides four registers.
struct RefereePointer {
    CFallAwayGameReferee* m_referee;
    operator CFallAwayGameReferee*() const { return m_referee; }
};
static inline RefereePointer RefereeOf(const CLevel* level) {
    return *reinterpret_cast<const RefereePointer*>(&static_cast<const CJinxedLevel*>(level)->m_referee);
}

// 0x8019C594 (480 bytes): finds the platform under each player.
void CFallAwayArena::Update(float) {
    CFallAwayGameReferee* referee = RefereeOf(m_level);
    ArenaPlatform* platform = m_platforms.begin();
    ArenaPlatform* end = m_platforms.end();
    for (; platform != end; ++platform)
        platform->m_player = 0;
    int count = referee->m_activeCount;
    for (int i = 0; i < count; ++i) {
        const CLevel* level = m_level;
        CPlayerObject* player = referee->m_activePlayers[i];
        CCollision collision;
        vector3 movement;
        CCollision* hit = &collision;
        vector3* down = &movement;
        down->x = 0.0f;
        down->y = -20.0f;
        down->z = 0.0f;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(level, *hit, player, 256, player->m_position,
                                                                                                          *down, 0.25f)) {
            if (x_strcmp__FPCcT0(hit->m_target->m_name, PLATFORM_NAME) == 0) {
                int number = referee->m_platformOf[player->m_playerIndex] = static_cast<CFallAwayPlatform*>(hit->m_target)->m_number;
                m_platforms[number].m_player = player;
            } else if (x_strcmp__FPCcT0(hit->m_target->m_name, TRIGGER_NAME) == 0) {
                referee->m_platformOf[player->m_playerIndex] =
                    static_cast<CFallAwayPlatform*>(GetNearestPlatform(hit->m_target->m_position))->m_number;
            } else {
                referee->m_platformOf[player->m_playerIndex] = -1;
            }
        } else {
            referee->m_platformOf[player->m_playerIndex] = -1;
        }
    }
}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_8027D670[] = "Blocking on an async load for CRC=%x.\n";

// 0x8019C774 (40 bytes)
void __sinit_FallAwayGameReferee_cpp(int construct, int priority) {
    if (priority == 65535 && construct)
        staticObject.m_value = 0;
}

// 0x8019C79C (40 bytes)
CActor* Make__Q28MiniGame20CFallAwayGameRefereeFPCcPCcPCc() { return new CFallAwayGameReferee; }

// 0x8019C7C4 (72 bytes)
CActor* Make__Q38MiniGame20CFallAwayGameReferee17CFallAwayPlatformFPCcPCcPCc(const char* name, const char* className, const char* geometry) {
    return new CFallAwayPlatform(name, className, geometry);
}

// 0x8019C80C (72 bytes)
// Name INFERRED (not recovered): describes what the code does.
CActor* Make__Q28MiniGame18CTriggeredPlatformFPCcPCcPCc(const char* name, const char* className, const char* geometry) { return new CTriggeredPlatform(name, className, geometry); }
}

// 0x8019C854 (128 bytes)
CFallAwayGameReferee::CFallAwayGameReferee() : CMiniGameReferee(3), m_height(0.0f), m_platformArena(0), m_isReset(0) {
    for (int i = 0; i < 4; i++) {
        m_platformOf[i] = -1;
        m_timeOut[i] = -1.0f;
    }
}

// 0x8019C8D4 (100 bytes)
CFallAwayGameReferee::~CFallAwayGameReferee() { delete m_platformArena; }

// 0x8019C938 (104 bytes): it has no properties of its own.
int CFallAwayGameReferee::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__Q28MiniGame20CFallAwayGameReferee))
        found = 1;
    else if (CMiniGameReferee::ParseProperty(parser))
        found = 1;
    return found;
}

// 0x8019C9A0 (88 bytes)
void CFallAwayGameReferee::Begin() {
    m_platformArena = new CFallAwayArena(m_level);
    m_height = m_platformArena->m_platforms[0].m_platform->m_position.y;
    CMiniGameReferee::Begin();
}

// 0x8019C9F8 (36 bytes): has the actor fallen?
int CFallAwayGameReferee::HasActorFallenOutOfArena(CActor* actor) const { return actor->m_position.y < m_height - 2.0f; }

// 0x8019CA1C (40 bytes)
void* CFallAwayGameReferee::SpawnAI() const { return __ct__Q28MiniGame15CFallAwayGameAIFv(operator new(784)); }

// 0x8019CA44 (80 bytes)
void CFallAwayArena::ResetPlatforms() {
    ArenaPlatform* platform = m_platforms.begin();
    ArenaPlatform* end = m_platforms.end();
    for (; platform != end; ++platform)
        platform->m_platform->SetActive(1);
}

// A constant that only a function removed by the linker used. INFERRED: its type.
extern "C" const float lbl_8027D6A4 = 100000.0f;

// 0x8019CA94 (76 bytes)
CFallAwayPlatform::CFallAwayPlatform(const char* name, const char* className, const char* geometry) : CActor(name, className, geometry) {
    m_guest = 0;
    m_givesPoint = 1;
}

// 0x8019CAE0 (48 bytes)
CFallAwayPlatform::~CFallAwayPlatform() {}

static inline float Absolute(float value) {
    if (value < 0.0f) value = -value;
    return value;
}

// 0x8019CB10 (184 bytes): a player who touches the platform from the side makes it fall, but gets no point.
int CFallAwayPlatform::HandleCollisionFromActor(CActor& other, const CCollision& collision) {
    if (other.HasKind(kCanPickUp)) {
        if (Absolute(m_position.y - other.m_position.y) < 0.3f) {
            m_givesPoint = 0;
            HandlePassengerDisembarks(&other);
            m_givesPoint = 1;
        }
    }
    return CActor::HandleCollisionFromActor(other, collision);
}

// 0x8019CBC8 (184 bytes): the platform falls when a player leaves it, and the player gets a point.
// Name INFERRED (not recovered): describes what the code does.
void CFallAwayPlatform::HandlePassengerDisembarks(CActor* passenger) {
    CMiniGameReferee* referee = static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee);
    if (referee->RoundOver()) {
        if (!m_givesPoint)
            CActor::HandlePassengerDisembarks(passenger);
        return;
    }
    if (m_guest)
        return;
    CActor::HandlePassengerDisembarks(passenger);
    if (passenger && passenger->HasKind(kCanPickUp) && m_givesPoint)
        referee->AddToScore(static_cast<CPlayerObject*>(passenger), 1);
}

// 0x8019CC80 (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CFallAwayPlatform::HandlePassengerEmbarks(CActor* passenger) {
    if (passenger && passenger == m_guest)
        m_guest = 0;
    CActor::HandlePassengerEmbarks(passenger);
}

// 0x8019CCBC (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
CTriggeredPlatform::CTriggeredPlatform(const char* name, const char* className, const char* geometry) : CActor(name, className, geometry) {}

// 0x8019CCF8 (48 bytes)
// Name INFERRED (not recovered): describes what the code does.
CTriggeredPlatform::~CTriggeredPlatform() {}

// 0x8019CD28 (120 bytes): after a player has touched it, players pass through it.
// Name INFERRED (not recovered): describes what the code does.
int CTriggeredPlatform::HandleCollisionFromActor(CActor& other, const CCollision& collision) {
    if (other.HasKind(kCanPickUp)) {
        if (Absolute(m_position.y - other.m_position.y) < 0.3f)
            m_collidesWith &= ~8;
    }
    return CActor::HandleCollisionFromActor(other, collision);
}

}

// 0x8019CDA0 (44 bytes): the static initializer
extern "C" void _GLOBAL__I_FallAwayGameReferee_cpp() { __sinit_FallAwayGameReferee_cpp(1, 65535); }
