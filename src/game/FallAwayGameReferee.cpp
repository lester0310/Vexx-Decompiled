// Vexx (GJXP51) - MiniGame::CFallAwayGameReferee: the rules of the game with the platforms that fall away
// Range: 0x8019C024 - 0x8019CDCC (3496 bytes, 24 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x8027D59C-0x8027D6B8 and .data 0x802A7B38-0x802A7B40, so the constants must stay literals.
#include "game/player.hpp"
#include "game/minigame_referee.hpp"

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

// An allocator of x_std, without data
struct Allocator {
    Allocator() {}
};
// An x_std::vector<int>
struct IntVector {
    IntVector(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_");
    ~IntVector();
    void push_back(const int& value) __asm__("push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi");

    int m_allocator;
    int* m_first;
    int* m_last;
    int* m_end;
};

namespace MiniGame {

class CFallAwayArena;

// A platform that falls away. INFERRED: the names of the fields. Method table: 0x802B5B48
class CFallAwayPlatform : public CActor {
public:
    CFallAwayPlatform(const char* name, const char* className, const char* geometry);
    virtual void HandlePassengerEmbarks(CActor* passenger);     // 23
    virtual void HandlePassengerDisembarks(CActor* passenger);  // 24
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);  // 34
    virtual ~CFallAwayPlatform();                               // 91

    int m_number;            // 616: in the arena
    CPlayerObject* m_guest;  // 620: the player who comes back on it. It does not fall for this player.
    CFallAwayArena* m_arena; // 624
    int unknown628;
    int m_givesPoint;        // 632
};

// The platform that starts a player. INFERRED: the name. Method table: 0x802B5830
class CTriggeredPlatform : public CActor {
public:
    CTriggeredPlatform(const char* name, const char* className, const char* geometry);
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);  // 34
    virtual ~CTriggeredPlatform();                              // 91
};

// CFallAwayGameReferee::CFallAwayArena::ArenaPlatform
struct ArenaPlatform {
    ArenaPlatform(CFallAwayPlatform* platform, CPlayerObject* player) : m_platform(platform), m_player(player) {}

    CFallAwayPlatform* m_platform;
    CPlayerObject* m_player;  // 4: who stands on it
    IntVector m_neighbors;    // 8: the platforms beside it
};
struct ArenaPlatforms {
    ArenaPlatforms(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_");
    ~ArenaPlatforms();
    void push_back(const ArenaPlatform& platform) __asm__("push_back__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform");
    int size() const { return m_last - m_first; }
    ArenaPlatform* begin() { return m_first; }
    ArenaPlatform* end() { return m_last; }
    ArenaPlatform& operator[](int i) { return m_first[i]; }

    int m_allocator;
    ArenaPlatform* m_first;
    ArenaPlatform* m_last;
    ArenaPlatform* m_end;
};

class CFallAwayArena {
public:
    CFallAwayArena(CLevel* level);
    void fn_8019C594(float time);
    void ResetPlatforms();
    CActor* GetNearestPlatform(const vector3& position) {
        CActor* nearest = 0;
        float nearestDistance = 100000.0f;
        ArenaPlatform* platform = m_platforms.begin();
        ArenaPlatform* end = m_platforms.end();
        for (; platform != end; ++platform) {
            CActor* actor = platform->m_platform;
            float x = actor->m_position.x - position.x;
            float z = actor->m_position.z - position.z;
            float distance = x * x + z * z;
            if (distance < nearestDistance) {
                nearest = actor;
                nearestDistance = distance;
            }
        }
        return nearest;
    }

    CLevel* m_level;
    ArenaPlatforms m_platforms;  // 4
};

// Method table: 0x802B5E60
class CFallAwayGameReferee : public CMiniGameReferee {
public:
    CFallAwayGameReferee();
    virtual void Update(float time);                     // 2
    virtual int ParseProperty(CTextFileParser& parser);  // 46
    virtual void Begin();                                // 50
    virtual ~CFallAwayGameReferee();                     // 91
    virtual int fn_8019E950(CActor* actor);              // 99: fn_8019C9F8
    virtual int fn_8019EAC8(CPlayerObject* player);      // 106: fn_8019C2AC
    virtual void* SpawnAI() const;                       // 109

    int m_platformOf[4];      // 864: the number of the platform under each player, or -1
    float m_timeOut[4];       // 880: for each player; below 0 for a player who is out of the game
    float m_height;           // 896: of the platforms
    CFallAwayArena* m_platformArena;  // 900
    int m_isReset;            // 904: the platforms are back after the round
};

}

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027D59C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D5C8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D5E4[] = "Filename not saved in release builds.";
extern const char lbl_8027D60C[] = "";

extern const float lbl_8027D730;  // 3 seconds, until a player comes back. It belongs to Referee.cpp.
extern int lbl_8031E76C;

int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const CProperty* properties);
int x_strcmp__FPCcT0(const char*, const char*);
void fn_802256C0(CActorTree::CIterator*);          // the next actor
void fn_8024EC04(VectorOf<CBaseVexxAI::CStep>*);   // clear
void fn_801F039C(CActor* ai);                      // a function of CFallAwayGameAI: starts again
void* __ct__Q28MiniGame15CFallAwayGameAIFv(void*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CActor*, int kinds,
                                                                                                  const vector3& start, const vector3& movement, float radius);
void fn_8019C774(int construct, int priority);
}

static const char* PLATFORM_NAME __attribute__((aligned(8))) = "Game2_Fallaways";
static const char* TRIGGER_NAME = "TriggeredPlatform";

extern "C" {
// A constant that only a function removed by the linker used. INFERRED: its type.
extern const float lbl_8027D634 = 4.0f;
extern const CProperty lbl_8027D638[] = {{0, 0, 0, 0}};
}

namespace MiniGame {

static inline int HasOpponent(const CPlayerObject* player) { return player->m_miniGameAI != 0; }
static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }

// 0x8019C024 (648 bytes)
void CFallAwayGameReferee::Update(float time) {
    CMiniGameReferee::Update(time);
    if (!m_isPlaying)
        return;
    int isOver = fn_8019E9F4();
    if (isOver) {
        if (!m_isReset) {
            m_isReset = 1;
            CActorTree::CIterator it(m_level->m_actors);
            while (it.IsValid()) {
                if (x_strcmp__FPCcT0((*it)->m_name, "region") != 0) {
                    fn_802256C0(&it);
                } else {
                    (*it)->End();
                    break;
                }
            }
            m_platformArena->ResetPlatforms();
        }
        return;
    }
    m_platformArena->fn_8019C594(time);
    int count = m_playerCount;
    for (int i = 0; i < count; i++) {
        CPlayerObject* player = m_players[i];
        if (!isOver && !IsDead(player) && fn_8019E950(player)) {
            int number = player->m_playerIndex;
            if (m_timeOut[number] < 0.0f) {
                m_timeOut[number] = 0.0f;
                if (HasOpponent(player)) {
                    VectorOf<CBaseVexxAI::CStep>* steps = &static_cast<CJinxedMiniGameAI*>(player->GetMiniGameAI())->m_steps;
                    if (steps->HasItems())
                        fn_8024EC04(steps);
                    fn_801F039C(player->m_miniGameAI);
                }
                if (player == m_vexx)
                    m_shadow->SetRendered(0);
            }
            m_timeOut[number] += time;
            if (m_timeOut[number] >= lbl_8027D730 && fn_8019EAC8(player)) {
                if (player == m_vexx)
                    m_shadow->SetRendered(1);
                fn_8019EC60(player);
            }
        }
    }
}

// 0x8019C2AC (284 bytes): puts the player above a free platform.
int CFallAwayGameReferee::fn_8019EAC8(CPlayerObject* player) {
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
    for (CActorTree::CIterator it(level->m_actors); it.IsValid(); fn_802256C0(&it)) {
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
void CFallAwayArena::fn_8019C594(float) {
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
void fn_8019C774(int construct, int priority) {
    if (priority == 65535 && construct)
        lbl_8031E76C = 0;
}

// 0x8019C79C (40 bytes)
CActor* Make__Q28MiniGame20CFallAwayGameRefereeFPCcPCcPCc() { return new CFallAwayGameReferee; }

// 0x8019C7C4 (72 bytes)
CActor* Make__Q38MiniGame20CFallAwayGameReferee17CFallAwayPlatformFPCcPCcPCc(const char* name, const char* className, const char* geometry) {
    return new CFallAwayPlatform(name, className, geometry);
}

// 0x8019C80C (72 bytes)
CActor* fn_8019C80C(const char* name, const char* className, const char* geometry) { return new CTriggeredPlatform(name, className, geometry); }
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
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, lbl_8027D638))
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
int CFallAwayGameReferee::fn_8019E950(CActor* actor) { return actor->m_position.y < m_height - 2.0f; }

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
void CFallAwayPlatform::HandlePassengerDisembarks(CActor* passenger) {
    CMiniGameReferee* referee = static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(m_level)->m_referee);
    if (referee->fn_8019E9F4()) {
        if (!m_givesPoint)
            CActor::HandlePassengerDisembarks(passenger);
        return;
    }
    if (m_guest)
        return;
    CActor::HandlePassengerDisembarks(passenger);
    if (passenger && passenger->HasKind(kCanPickUp) && m_givesPoint)
        referee->fn_8019ED04(static_cast<CPlayerObject*>(passenger), 1);
}

// 0x8019CC80 (60 bytes)
void CFallAwayPlatform::HandlePassengerEmbarks(CActor* passenger) {
    if (passenger && passenger == m_guest)
        m_guest = 0;
    CActor::HandlePassengerEmbarks(passenger);
}

// 0x8019CCBC (60 bytes)
CTriggeredPlatform::CTriggeredPlatform(const char* name, const char* className, const char* geometry) : CActor(name, className, geometry) {}

// 0x8019CCF8 (48 bytes)
CTriggeredPlatform::~CTriggeredPlatform() {}

// 0x8019CD28 (120 bytes): after a player has touched it, players pass through it.
int CTriggeredPlatform::HandleCollisionFromActor(CActor& other, const CCollision& collision) {
    if (other.HasKind(kCanPickUp)) {
        if (Absolute(m_position.y - other.m_position.y) < 0.3f)
            m_collidesWith &= ~8;
    }
    return CActor::HandleCollisionFromActor(other, collision);
}

}

// 0x8019CDA0 (44 bytes): the static initializer
extern "C" void fn_8019CDA0() { fn_8019C774(1, 65535); }
