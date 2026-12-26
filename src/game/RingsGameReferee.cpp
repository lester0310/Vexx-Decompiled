// Vexx (GJXP51) - MiniGame::CRingsGameReferee: the rules of the game in which the players collect rings, and the ring itself
// Range: 0x8019EF88 - 0x801A0618 (5776 bytes, 27 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x8027D948-0x8027DC10 and .data 0x802A7B68-0x802A7B90, so the constants must stay literals.
#include "game/player.hpp"
#include "game/rings_game_referee.hpp"

struct CProperty {
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

// All actors of a level
extern "C" void __pp__Q210CActorTree14CConstIteratorFv(void*);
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
        void operator++() { __pp__Q210CActorTree14CConstIteratorFv(this); }
        bool HasActor() const { return m_actor != 0; }

        CActor* m_actor;
    };
};

struct CHistories;
struct RingGame {
    char unknown0[176];
    CHistories* m_histories;  // 176
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027D948[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D974[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D990[] = "Filename not saved in release builds.";
extern const char lbl_8027D9B8[] = "";

extern RingGame* _g_JinxedGame;
extern const char* m_EmptyData__Q25x_std6string;
extern const char MinigameHistory__13ResourceNames[];   // the file of the history items of the mini games
extern const float lbl_8027D730;    // 3 seconds, until a player comes back. It belongs to Referee.cpp.

void Delete__Q25x_std6stringFv(void*);
void* FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char* file, unsigned short number);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(RingGame*, void* item, int value, int, int, int, CLevel*);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const CProperty* properties);
int ContainsPoint__7CRegionCFRC7vector3(const void* region, const vector3& point);
void* __ct__Q28MiniGame12CRingsGameAIFv(void*);
int x_strcmp__FPCcT0(const char*, const char*);
float x_frand__Fff(float low, float high);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
void fill_Pf_f___5x_stdFPfPfRCf(float* first, float* last, const float& value);             // x_std::fill
void fill_PP6CActor_P6CActor___5x_stdFPP6CActorPP6CActorRCP6CActor(CActor** first, CActor** last, CActor* const& value);       // x_std::fill
void clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(VectorOf<CBaseVexxAI::CStep>*);                             // clear
void __sinit_RingsGameReferee_cpp(int construct, int priority);
}

// The causes of link events and the names of actors
static const char* RING_EXPLODE_CAUSE_NAME __attribute__((aligned(8))) = "RingExplode";
static const char* RING_PICKUP_ACTOR_NAME = "PickupRing";

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031E77C).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace MiniGame {

inline CRingsGameReferee::Name::Name() : m_text(m_EmptyData__Q25x_std6string) {}
inline CRingsGameReferee::Name::~Name() {
    if (m_text != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this);
}

// Method table: 0x802B7030
class CSubtractRingPickup : public CActor {
public:
    CSubtractRingPickup(const char* name, const char* className, const char* geometry);
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);  // 33
    virtual ~CSubtractRingPickup();  // 91
};

// Items 30 to 33: the rings of each player
static inline void SetHistory(const char* file, unsigned short number, int value) {
    RingGame* game = _g_JinxedGame;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, file, number), value, 0, 0, 1, 0);
}
static inline int IsRing(const CActor* actor) { return actor->HasKind(CActor::kCanBePickedUp); }

// 0x8019EF88 (524 bytes)
CRingsGameReferee::CRingsGameReferee() : CMiniGameReferee(3) {
    m_ringsToLose = 0.0f;
    m_ringsToLose2 = 0.0f;
    m_spreadRadius = 0.0f;
    m_excludeRadius = 0.0f;
    m_isTimerBased = 0;
    m_minimumRings = 0;
    m_ringsInWave = 20;
    m_spawnInterval = 0.25f;
    m_maximumRings = 20;
    m_ringSpeed = 2.5f;
    m_ringSpeedRange = 3.0f;
    m_hole = 0;
    SetHistory(MinigameHistory__13ResourceNames, 30, 0);
    SetHistory(MinigameHistory__13ResourceNames, 31, 0);
    SetHistory(MinigameHistory__13ResourceNames, 32, 0);
    SetHistory(MinigameHistory__13ResourceNames, 33, 0);
    m_spawnTime = 0.0f;
    m_ringCount = 0;
    m_ringsAreGone = 0;
    m_wraithHeart = 0;
    fill_Pf_f___5x_stdFPfPfRCf(m_timeOut, m_timeOut + 4, -1.0f);
    fill_PP6CActor_P6CActor___5x_stdFPP6CActorPP6CActorRCP6CActor(m_points, m_points + 6, 0);
    fill_PP6CActor_P6CActor___5x_stdFPP6CActorPP6CActorRCP6CActor(m_goals, m_goals + 4, 0);
}

static const char* POINT_1_NAME = "VexxPoint1";
static const char* POINT_2_NAME = "VexxPoint2";
static const char* POINT_3_NAME = "VexxPoint3";
static const char* POINT_4_NAME = "VexxPoint4";
static const char* POINT_5_NAME = "VexxPoint5";
static const char* POINT_6_NAME = "VexxPoint6";
static const char* HOLE_NAME = "ArenaHole";
static const char* WRAITH_HEART_NAME = "wraithheart";

// 0x8019F194 (488 bytes): finds the actors of the arena.
void CRingsGameReferee::Setup() {
    CMiniGameReferee::Setup();
    for (int i = 0; i < 4; i++)
        m_closest[i].link(0);
    for (CActorTree::CIterator it(m_level->m_actors); it.IsValid(); __pp__Q210CActorTree14CConstIteratorFv(&it)) {
        if (x_strcmp__FPCcT0((*it)->m_name, POINT_1_NAME) == 0)
            m_points[0] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_2_NAME) == 0)
            m_points[1] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_3_NAME) == 0)
            m_points[2] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_4_NAME) == 0)
            m_points[3] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_5_NAME) == 0)
            m_points[4] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, POINT_6_NAME) == 0)
            m_points[5] = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, HOLE_NAME) == 0)
            m_hole = *it;
        else if (x_strcmp__FPCcT0((*it)->m_name, WRAITH_HEART_NAME) == 0)
            m_wraithHeart = *it;
    }
    if (m_hole == 0)
        m_excludeRadius = 1.0f;
}

extern "C" const CProperty MemberProperties__Q28MiniGame17CRingsGameReferee[] = {
    {"rtl", 13, 904, 0},
    {"rtl2", 13, 908, 0},
    {"pkup", 15, 912, 0},
    {"sprd", 13, 916, 0},
    {"ExcludeRadius", 13, 920, 0},
    {"rvbs", 13, 944, 0},
    {"rvrg", 13, 948, 0},
    {"TimerBasedSpawn", 8, 924, 0},
    {"MinRingCount", 1, 928, 0},
    {"MaxRingCount", 1, 936, 0},
    {"WaveRingCount", 1, 932, 0},
    {"SpawnInterval", 13, 940, 0},
    {0, 0, 0, 0},
};

static inline int IsDead(const CActor* actor) {
    const CActorHealth* health = actor->m_health.Get();
    return health == 0 || health->m_health <= 0.0f;
}

// 0x8019F37C (936 bytes)
void CRingsGameReferee::Update(float time) {
    CMiniGameReferee::Update(time);
    int isOver = RoundOver();
    int count = m_lastPlayer + 1;
    for (int i = 0; i < count; i++) {
        CPlayerObject* player = static_cast<CPlayerObject*>(m_level->Player(i));
        int number = player->m_playerIndex;
        if (!isOver && HasActorFallenOutOfArena(player) && !IsDead(player)) {
            if (m_timeOut[number] < 0.0f) {
                CBaseVexxAI* opponent = static_cast<CBaseVexxAI*>(static_cast<CStateMachine*>(player->m_miniGameAI));
                int hasOpponent = opponent ? 1 : 0;
                if (hasOpponent && opponent->m_steps.HasItems())
                    clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(&opponent->m_steps);
                if (player == m_vexx)
                    m_shadow->SetRendered(0);
                m_timeOut[number] = 0.0f;
            }
            m_timeOut[number] += time;
            if (m_timeOut[number] >= lbl_8027D730) {
                if (player == m_vexx)
                    m_shadow->SetRendered(1);
                m_timeOut[number] = -1.0f;
                RespawnPlayer(player);
                TakeAwayControlWhileFalling(player);
                int rings = GetScore(player);
                SetHistory(MinigameHistory__13ResourceNames, number + 30, rings);
            }
        } else {
            m_timeOut[number] = -1.0f;
        }
    }
    if (!isOver) {
        if (m_isTimerBased) {
            if (m_ringCount < m_maximumRings) {
                m_spawnTime += time;
                if (m_spawnTime >= m_spawnInterval) {
                    do {
                        m_spawnTime -= m_spawnInterval;
                        SpawnRing(0);
                    } while (m_ringCount < m_maximumRings && m_spawnTime >= m_spawnInterval);
                }
            }
        } else if (m_ringCount < m_minimumRings) {
            for (int i = 0; i < m_ringsInWave; i++)
                SpawnRing(0);
        }
        CheckOutOfBoundRings();
        CalculateRingsClosestToPlayers();
    } else if (!m_ringsAreGone) {
        m_ringsAreGone = 1;
        for (CActorTree::CIterator it(m_level->m_actors); it.IsValid(); __pp__Q210CActorTree14CConstIteratorFv(&it)) {
            CActor* actor = *it;
            if (IsRing(actor) && m_wraithHeart)
                actor->HandleCause(6, actor, RING_EXPLODE_CAUSE_NAME);
        }
    }
}

// 0x8019F724 (244 bytes)
void CRingsGameReferee::CheckOutOfBoundRings() {
    for (CActorTree::CIterator it(m_level->m_actors); it.IsValid(); __pp__Q210CActorTree14CConstIteratorFv(&it)) {
        CActor* actor = *it;
        if (IsRing(actor) && !actor->m_hasEnded && HasActorFallenOutOfArena(actor)) {
            --m_ringCount;
            actor->HandleCause(6, actor, RING_EXPLODE_CAUSE_NAME);
        }
    }
}

static inline void Launch(CActor* ring, const vector3& velocity) {
    if (!ring->m_physics) ring->AddPhysics();
    ring->m_physics->m_velocity = velocity;
}

// 0x8019F818 (584 bytes): a ring flies out of a player, or appears somewhere in the arena.
void CRingsGameReferee::SpawnRing(CActor* from) {
    vector3 place;
    vector3 thrown;
    float sine, cosine, sine2, cosine2;
    if (from) {
        ++m_ringCount;
        place.Set(0.0f, 0.0f, 0.0f);
        place.y = from->m_position.y + 0.25f;
        CActor* ring = from->SpawnActor(RING_PICKUP_ACTOR_NAME, m_pickup.m_text, &place, 0);
        ring->m_alsoIgnores |= 8;
        x_sincos__FfRfRf(x_frand__Fff(0.0f, 6.2831855f), sine, cosine);
        float speed = x_frand__Fff(m_ringSpeed, m_ringSpeed + m_ringSpeedRange);
        thrown.x = sine * speed;
        thrown.z = cosine * speed;
        thrown.y = x_frand__Fff(m_ringSpeed, m_ringSpeed + m_ringSpeedRange);
        Launch(ring, thrown);
    } else {
        ++m_ringCount;
        if (m_spreadRadius > 0.0f) {
            if (m_excludeRadius < m_spreadRadius) {
                float angle = x_frand__Fff(0.0f, 6.2831855f);
                float distance = x_frand__Fff(m_excludeRadius, m_spreadRadius);
                x_sincos__FfRfRf(angle, sine2, cosine2);
                place.Set(cosine2 * distance, 0.0f, sine2 * distance);
                CActor* ring = SpawnActor(RING_PICKUP_ACTOR_NAME, m_pickup.m_text, &place, 0);
                vector3 dropped;
                dropped.Set(0.0f, 0.0f, 0.0f);
                dropped.y = x_frand__Fff(0.0f, m_ringSpeed);
                Launch(ring, dropped);
            }
        } else {
            SpawnActor(RING_PICKUP_ACTOR_NAME, m_pickup.m_text, 0, 0);
        }
    }
}

// 0x8019FA60 (352 bytes): a player who is hit loses rings. The result says whether the damage counts.
int CRingsGameReferee::NotifyOfPlayerDamage(CPlayerObject* player, float damage, int kind, CActor* source) {
    int counts = 0;
    if (!RoundOver()) {
        int attack = 0;
        CPlayerObject* attacker = static_cast<CPlayerObject*>(source);
        if (source)
            counts = attacker->unknown1984 == player->unknown652;
        else
            counts = 1;
        CMiniGameReferee::NotifyOfPlayerDamage(player, damage, kind, source);
        if (source) {
            attack = attacker->unknown1980;
            int hasOpponent = player->m_miniGameAI ? 1 : 0;
            if (hasOpponent && source != m_vexx)
                counts = 1;
        }
        if (!counts && source && source->HasKind(CActor::kCanPickUp)) {
            // INFERRED: one call for each attack. The compiled code shows it, but not whether the original had a reason.
            switch (attack) {
            case 8:
                ScatterPlayerRings(player, m_ringsToLose);
                break;
            case 4:
                ScatterPlayerRings(player, m_ringsToLose2);
                break;
            case 7:
                ScatterPlayerRings(player, m_ringsToLose2);
                break;
            case 3:
                ScatterPlayerRings(player, m_ringsToLose2);
                break;
            }
        }
    }
    return counts;
}

// The original read these through functions of the classes: the compiled code differs from plain reads.
static inline bool HasOpponent(const CPlayerObject* player) { return player->m_miniGameAI != 0; }
static inline bool IsOfKind(const CActor* actor, unsigned int kind) { return (actor->m_kinds & kind) != 0; }
static inline CActor* TargetOf(const safe_ptr<CActor>& pointer) { return pointer.target_8; }
static inline const vector3& Position(const CActor* actor) { return actor->m_position; }

static inline float DistanceSquared(const vector3& a, const vector3& b) { return (a - b).LengthSquared(); }

static inline CPlayerObject* PlayerOf(const CRingsGameReferee* self, int i) { return static_cast<CPlayerObject*>(self->m_level->Player(i)); }

// True if no other player has the ring as its closest one. The original asks for player i again instead of player j, so the loop never
// sees another player. A port should ask for player j.
static inline bool IsFree(CRingsGameReferee* self, CPlayerObject* player, CActor* ring, int i, int count) {
    bool isFree = true;
    for (int j = 0; j < count; j++) {
        CPlayerObject* other = PlayerOf(self, i);
        if (player != other && HasOpponent(other) && TargetOf(self->m_closest[other->m_playerIndex]) == ring) {
            isFree = false;
            break;
        }
    }
    return isFree;
}

// 0x8019FBC0 (576 bytes): finds the closest ring of each player. An opponent of the computer leaves a ring that another one goes for.
void CRingsGameReferee::CalculateRingsClosestToPlayers() {
    int count = m_lastPlayer + 1;
    for (int i = 0; i < count; i++) {
        float range = 5000.0f;
        CPlayerObject* player = PlayerOf(this, i);
        CActor* closest = 0;
        float best = range * range;
        for (CActorTree::CIterator it(player->m_level->m_actors); it.HasActor(); __pp__Q210CActorTree14CConstIteratorFv(&it)) {
            CActor* ring = *it;
            if (IsOfKind(ring, CActor::kCanBePickedUp) && !ring->m_hasEnded && Position(ring).y < 3.0f && !HasActorFallenOutOfArena(ring)
                && ring != m_wraithHeart) {
                float distance = DistanceSquared(Position(player), Position(ring));
                if (distance < best) {
                    // Both branches need the update written out: the compiler merges the two copies late, and until then they count for
                    // the register allocation.
                    if (HasOpponent(player)) {
                        if (IsFree(this, player, ring, i, count)) {
                            closest = ring;
                            best = distance;
                        }
                    } else {
                        closest = ring;
                        best = distance;
                    }
                }
            }
        }
        m_closest[player->m_playerIndex].link(closest);
    }
}

static inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    float z = a->m_position.z - b->m_position.z;
    float x = a->m_position.x - b->m_position.x;
    return x * x + z * z;
}
static inline float Absolute(float value) {
    if (value < 0.0f) value = -value;
    return value;
}

// 0x8019FE00 (388 bytes): the goal of the opponent until it is there, and then the point that is near and ahead.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CActor* CRingsGameReferee::ChooseGoal(CStateMachine* opponent) {
    CActor* body = opponent->m_body;
    CActor* goal = GetGoal(opponent);
    if (goal) {
        if (!(DistanceSquared(body->m_position, goal->m_position) < 1.0f))
            return goal;
    }
    float bestAngle = 0.0f;
    float bestDistance = 0.0f;
    int i = 0;
    CActor* best = 0;
    for (; i < 6; i++) {
        if (best == 0) {
            bestDistance = FlatDistanceSquared(body, m_points[i]);
            bestAngle = Absolute(body->YawTo(*m_points[i]));
            best = m_points[i];
        } else {
            float distance = FlatDistanceSquared(body, m_points[i]);
            if (distance < bestDistance) {
                float angle = Absolute(body->YawTo(*m_points[i]));
                if (angle < bestAngle) {
                    best = m_points[i];
                    bestDistance = distance;
                    bestAngle = angle;
                }
            }
        }
    }
    return best;
}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_8027DBCC[] = "Blocking on an async load for CRC=%x.\n";

// 0x8019FF84 (40 bytes)
void __sinit_RingsGameReferee_cpp(int construct, int priority) {
    if (priority == 65535 && construct)
        staticObject.m_value = 0;
}

// 0x8019FFAC (40 bytes)
CActor* Make__Q28MiniGame17CRingsGameRefereeFPCcPCcPCc() { return new CRingsGameReferee; }

// 0x8019FFD4 (72 bytes)
CActor* Make__Q28MiniGame11CRingPickupFPCcPCcPCc(const char* name, const char* className, const char* geometry) {
    return new CSubtractRingPickup(name, className, geometry);
}
}

// 0x801A001C (144 bytes)
CRingsGameReferee::~CRingsGameReferee() {}

// 0x801A00AC (104 bytes)
int CRingsGameReferee::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__Q28MiniGame17CRingsGameReferee))
        found = 1;
    else if (CMiniGameReferee::ParseProperty(parser))
        found = 1;
    return found;
}

// 0x801A0114 (156 bytes): has a ring or a player left the arena?
int CRingsGameReferee::HasActorFallenOutOfArena(CActor* actor) const {
    const vector3& position = actor->m_position;
    if (position.y > -1.0f) {
        if (!IsRing(actor))
            return 0;
        if (ContainsPoint__7CRegionCFRC7vector3(m_arena, position)) {
            if (m_hole) {
                if (!ContainsPoint__7CRegionCFRC7vector3(m_hole, position))
                    return 0;
            } else {
                return 0;
            }
        }
    }
    return 1;
}

// 0x801A01B0 (112 bytes)
void CRingsGameReferee::NotifyOfPlayerCollision(CPlayerObject* player, CActor* other) {
    CMiniGameReferee::NotifyOfPlayerCollision(player, other);
    if (IsRing(other) && !RoundOver())
        HandleRingCollision(player, other);
}

// 0x801A0220 (176 bytes): the player gets the ring.
void CRingsGameReferee::HandleRingCollision(CPlayerObject* player, CActor* ring) {
    int number = player->m_playerIndex;
    AddToScore(player, 1);
    --m_ringCount;
    int rings = GetScore(player);
    SetHistory(MinigameHistory__13ResourceNames, number + 30, rings);
    ring->End();
}

// 0x801A02D0 (192 bytes): loses a part of the rings, but at least one.
void CRingsGameReferee::ScatterPlayerRings(CPlayerObject* player, float percent) {
    if (percent > 0.0f) {
        int rings = GetScore(player);
        if (rings > 0) {
            int lost = (int)((float)rings * percent / 100.0f);
            if (lost > rings)
                lost = rings;
            if (lost == 0)
                lost = 1;
            PlayerLosesRings(player, lost);
        }
    }
}

// 0x801A0390 (172 bytes)
void CRingsGameReferee::PlayerLosesRings(CPlayerObject* player, int count) {
    int number = player->m_playerIndex;
    AddToScore(player, -count);
    int rings = GetScore(player);
    SetHistory(MinigameHistory__13ResourceNames, number + 30, rings);
    for (int i = 0; i < count; i++)
        SpawnRing(player);
}

// 0x801A043C - 0x801A049C
CActor* CRingsGameReferee::GetRingClosestToPlayer(CActor* player) { return m_closest[static_cast<CPlayerObject*>(player)->m_playerIndex]; }
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CActor* CRingsGameReferee::GetGoal(CStateMachine* opponent) { return m_goals[static_cast<CPlayerObject*>(opponent->m_body)->m_playerIndex]; }
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CRingsGameReferee::SetGoal(CStateMachine* opponent, CActor* point) {
    m_goals[static_cast<CPlayerObject*>(opponent->m_body)->m_playerIndex] = point;
}

// 0x801A049C (40 bytes)
void* CRingsGameReferee::SpawnAI() const { return __ct__Q28MiniGame12CRingsGameAIFv(operator new(744)); }

// 0x801A04C4 (100 bytes)
void CRingsGameReferee::ResetHistoryToStartOfGame() const {
    CMiniGameReferee::ResetHistoryToStartOfGame();
    SetHistory(MinigameHistory__13ResourceNames, 12, 3);
}

// 0x801A0528 (60 bytes)
CSubtractRingPickup::CSubtractRingPickup(const char* name, const char* className, const char* geometry) : CActor(name, className, geometry) {}

// 0x801A0564 (48 bytes)
CSubtractRingPickup::~CSubtractRingPickup() {}

// 0x801A0594 (88 bytes): a ring that a player threw away collides with everything again after it met a player.
void CSubtractRingPickup::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    CActor::HandleCollisionToActor(other, collision, response);
    if (other.HasKind(2))
        m_alsoIgnores &= ~8;
}

}

// 0x801A05EC (44 bytes): the static initializer
extern "C" void _GLOBAL__I_RingsGameReferee_cpp() { __sinit_RingsGameReferee_cpp(1, 65535); }
