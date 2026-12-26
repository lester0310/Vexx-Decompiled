// Vexx (GJXP51) - MiniGame::CFallAwayGameAI: the opponent in the game with the platforms that fall away
// Range: 0x801EF838 - 0x801F0538 (3328 bytes, 15 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80287928-0x80287A04, so the constants must stay literals.
#include "game/fall_away_game.hpp"
#include "game/minigame_state.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287928[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287954[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80287970[] = "Filename not saved in release builds.";

extern const float lbl_8027D4E0, lbl_8027D4E4;  // 0 and 0.95: how fast it goes
float x_acos__Ff(float);
float x_1oversqrt__Ff(float);
void AddStep(VectorOf<CBaseVexxAI::CStep>*, const CBaseVexxAI::CStep&) __asm__("push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction");
void __sinit_FallAwayGameAI_cpp(int construct, int priority);
}

static inline float Square(float x) { return x * x; }
static inline float Absolute(float value) { return value < 0.0f ? -value : value; }
static inline bool IsLow(float y, float limit) { return y < limit; }
// Squares of the distances on the ground
static inline float FlatDistance(const CActor* a, const CActor* b) {
    return Square(a->m_position.x - b->m_position.x) + Square(a->m_position.z - b->m_position.z);
}
static inline float FlatDistance(const CActor* a, const vector3& b) { return Square(a->m_position.x - b.x) + Square(a->m_position.z - b.z); }
static inline float FlatDistance(const vector3& a, const vector3& b) { return Square(a.x - b.x) + Square(a.z - b.z); }
static inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline void NormalizeOrGrow(vector3& v) {
    float square = v.x * v.x + v.y * v.y + v.z * v.z;
    if (square >= 1.0e-7f) {
        v *= x_1oversqrt__Ff(square);
        return;
    }
    float x = v.x * 1000000.0f, y = v.y * 1000000.0f, z = v.z * 1000000.0f;
    square = x * x + y * y + z * z;
    if (square >= 1.0e-7f) {
        square = x_1oversqrt__Ff(square);
        v.x = x * square;
        v.y = y * square;
        v.z = z * square;
    }
}
struct CNumberIterator {
    CNumberIterator(int* q) : p(q) {}

    int* p;
};

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ED14).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;
extern "C" float lbl_8031ED18;  // square of the distance at which it is there
float lbl_8031ED18;

namespace MiniGame {

class CFallAwayGameAI : public CJinxedMiniGameAI {
public:
    class CStateChaseTarget;

    CFallAwayGameAI();
    virtual void Setup();              // 49
    virtual ~CFallAwayGameAI();        // 91
    virtual int ShouldUpdate() const;  // 98
    virtual void StartAI();           // 99
    int FindPath(int& jumps);          // the next platform, or -1
    void ForgetPlatforms();            // INFERRED: the name

    PlatformNumbers m_free;         // 744: platforms without a player
    PlatformNumbers m_used;         // 760
    int m_platform;           // 776: the one it goes to, or -1
    int m_previousPlatform;   // 780
};

// Waits, then goes to the next platform
class CFallAwayGameAI::CStateChaseTarget : public CMiniGameState {
public:
    virtual ~CStateChaseTarget();
    virtual void Setup(CStateMachine* machine);
    virtual CState* Update(float time, CStateMachine* machine);
    virtual void Exit(CStateMachine* machine);
    void Reset();  // INFERRED: the name
    void JumpOffOfFallingPlatform(CFallAwayGameAI* opponent) const;

    float m_time;  // 4: negative when it does not wait
    float unknown8;
};

static inline CFallAwayGameReferee* RefereeOf(const CFallAwayGameAI* opponent) { return static_cast<CFallAwayGameReferee*>(opponent->GetMiniGameRef()); }
static inline bool HasSteps(const CBaseVexxAI* opponent) {
    bool has = true;
    if (opponent->m_steps.Count() == 0) has = false;
    return has;
}
// Does the computer move this player?
static inline bool IsOpponent(const CPlayerObject* player) {
    bool is = true;
    if (!player->m_miniGameAI) is = false;
    return is;
}

// 0x801EF838 (720 bytes)
int CFallAwayGameAI::FindPath(int& jumps) {
    CFallAwayGameReferee* game = RefereeOf(this);
    CPlayerObject* player = static_cast<CPlayerObject*>(m_body);
    CFallAwayArena* arena = game->m_platformArena;
    int from = game->m_platformOf[player->m_playerIndex];
    if (from < 0)
        return -1;
    if (m_platform >= 0 && arena->m_platforms[m_platform].m_platform->m_isActive && from != m_platform)
        return m_platform;
    int freeCount = 0, usedCount = 0;
    int* near;
    // The end of the list goes through `near` first: retail loads it into a scratch register and copies it.
    CNumberIterator last(arena->m_platforms[from].m_neighbors.end());
    near = last.p;
    int* end = near;
    for (near = arena->m_platforms[from].m_neighbors.begin(); near != end; ++near) {
        CPlayerObject* user = arena->m_platforms[*near].m_player;
        if (arena->m_platforms[*near].m_platform->m_isActive && (!user || !IsOpponent(user)))
            m_free[freeCount++] = *near;
        else
            m_used[usedCount++] = *near;
    }
    if (freeCount > 0) {
        int best = -1;
        float bestAngle = 0.0f;
        for (int i = 0; i < freeCount; i++) {
            int number = m_free[i];
            if (best < 0) {
                best = number;
                bestAngle = Absolute(player->YawTo(*arena->m_platforms[best].m_platform));
            } else {
                float angle = Absolute(player->YawTo(*arena->m_platforms[number].m_platform));
                if (angle < bestAngle) {
                    best = number;
                    bestAngle = angle;
                }
            }
        }
        return best;
    }
    for (int i = 0; i < usedCount; i++) {
        int number = m_used[i];
        int* end = arena->m_platforms[number].m_neighbors.end();
        for (near = arena->m_platforms[number].m_neighbors.begin(); near != end; ++near) {
            if (from != *near && arena->m_platforms[*near].m_platform->m_isActive && !arena->m_platforms[*near].m_player &&
                FlatDistance(arena->m_platforms[from].m_platform->m_position, arena->m_platforms[*near].m_platform->m_position) < 9.1f) {
                jumps = 1;
                return *near;
            }
        }
    }
    return -1;
}

// 0x801EFB08 (1460 bytes)
CState* CFallAwayGameAI::CStateChaseTarget::Update(float elapsed, CStateMachine* machine) {
    CFallAwayGameAI* opponent = static_cast<CFallAwayGameAI*>(machine);
    CPlayerObject* player = static_cast<CPlayerObject*>(opponent->m_body);
    CFallAwayGameReferee* game = RefereeOf(opponent);
    CFallAwayArena* arena = game->m_platformArena;
    int from = game->m_platformOf[player->m_playerIndex];
    const float low = -0.001f;
    if ((!HasSteps(opponent) && IsLow(player->m_position.y, low)) || (from >= 0 && arena->m_platforms[from].m_platform->m_position.y < low)) {
        JumpOffOfFallingPlatform(opponent);
        return 0;
    }
    if (player->unknown2124 == 0 && HasSteps(opponent)) {
        int pad = opponent->m_platform;
        if (!arena->m_platforms[pad].m_platform->m_isActive) {
            const ArenaPlatforms& platforms = arena->m_platforms;
            pad = 0;
            float best = FlatDistance(player, platforms[0].m_platform);
            int count = platforms.size();
            for (int i = 1; i < count; i++) {
                if (platforms[i].m_platform->m_isActive) {
                    float distance = FlatDistance(player, platforms[i].m_platform);
                    if (distance < best) {
                        best = distance;
                        pad = i;
                    }
                }
            }
        }
        const vector3& place = arena->m_platforms[pad].m_platform->m_position;
        opponent->MoveTo(place);
        opponent->m_speed = FlatDistance(player, place) > lbl_8031ED18 ? lbl_8027D4E4 : lbl_8027D4E0;
        return 0;
    }
    if (HasSteps(opponent))
        return 0;
    bool waited = false;
    if (m_time >= 0.0f) {
        m_time += elapsed;
        if (m_time < 0.2f)
            return 0;
        waited = true;
        m_time = -1.0f;
    }
    int jumps = 0;
    int next = opponent->FindPath(jumps);
    if (from >= 0 && !arena->m_platforms[from].m_platform->m_isActive) {
        JumpOffOfFallingPlatform(opponent);
        return 0;
    }
    if (next < 0) {
        opponent->m_speed = lbl_8027D4E0;
        return 0;
    }
    if (next == opponent->m_platform && !waited) {
        opponent->m_speed = lbl_8027D4E4;
        if (jumps)
            AddStep(&opponent->m_steps, CBaseVexxAI::CStep(0, FlatDistance(player, arena->m_platforms[opponent->m_platform].m_platform) * 0.0625f));
        return 0;
    }
    int previous = opponent->m_platform;
    opponent->m_previousPlatform = previous;
    opponent->m_platform = next;
    const vector3& place = arena->m_platforms[next].m_platform->m_position;
    if (jumps) {
        opponent->MoveTo(place);
        opponent->m_speed = lbl_8027D4E4;
        AddStep(&opponent->m_steps, CBaseVexxAI::CStep(0, FlatDistance(player, place) * 0.0625f));
        return 0;
    }
    if (previous >= 0) {
        const float slow = 0.1f;
        vector3 way = place;
        const vector3& direction = opponent->m_direction;
        way -= arena->m_platforms[previous].m_platform->m_position;
        way.y = 0.0f;
        NormalizeOrGrow(way);
        if (x_acos__Ff(Dot(way, direction)) > 0.5235988f) {
            if (opponent->m_speed > slow) {
                m_time = 0.0f;
                opponent->MoveTo(place);
                opponent->m_speed = slow;
                return 0;
            } else {
                opponent->MoveTo(place);
                opponent->m_speed = slow;
                return 0;
            }
            return 0;
        }
    }
    opponent->MoveTo(place);
    opponent->m_speed = lbl_8027D4E4;
    return 0;
}

// 0x801F00BC (320 bytes)
void CFallAwayGameAI::CStateChaseTarget::JumpOffOfFallingPlatform(CFallAwayGameAI* opponent) const {
    CPlayerObject* player = static_cast<CPlayerObject*>(opponent->m_body);
    CFallAwayArena* arena = RefereeOf(opponent)->m_platformArena;
    const ArenaPlatforms& platforms = arena->m_platforms;
    int nearest = 0;
    float best = FlatDistance(player, platforms[0].m_platform);
    int count = platforms.size();
    for (int i = 1; i < count; i++) {
        if (platforms[i].m_platform->m_isActive) {
            float distance = FlatDistance(player, platforms[i].m_platform);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
    }
    opponent->m_previousPlatform = opponent->m_platform;
    opponent->m_platform = nearest;
    opponent->MoveTo(arena->m_platforms[nearest].m_platform->m_position);
    opponent->m_speed = lbl_8027D4E4;
    AddStep(&opponent->m_steps, CBaseVexxAI::CStep(0, best * 0.0625f));
}

}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_802879C8[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F01FC (60 bytes)
void __sinit_FallAwayGameAI_cpp(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    staticObject.m_value = 0;
    lbl_8031ED18 = Square(0.25f);
}
}

namespace MiniGame {

// 0x801F0238 (40 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CFallAwayGameAI::StartAI() { SetState(*m_states.m_first); }

// 0x801F0260 (128 bytes)
CFallAwayGameAI::CFallAwayGameAI() : CJinxedMiniGameAI(1), m_free(64), m_used(64) {
    m_platform = -1;
    m_previousPlatform = -1;
}

// 0x801F02E0 (92 bytes)
CFallAwayGameAI::~CFallAwayGameAI() {}

// Constants that only functions removed by the linker used. INFERRED: their type.
extern "C" {
extern const float lbl_802879F4 = 0.0f;
extern const float lbl_802879F8 = -1.0f;
}

// 0x801F033C (96 bytes)
// Port: give CStateChaseTarget a constructor that sets both members. Here it would leave a copy of itself, which the original linker removed.
void CFallAwayGameAI::Setup() {
    CStateChaseTarget* state = new CStateChaseTarget;
    state->m_time = -1.0f;
    state->unknown8 = -1.0f;
    AddState(0, state);
}

// 0x801F039C (112 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CFallAwayGameAI::ForgetPlatforms() {
    CFallAwayGameReferee* game = RefereeOf(this);
    game->m_platformOf[static_cast<CPlayerObject*>(m_body)->m_playerIndex] = -1;
    m_target.Link(0);
    m_speed = lbl_8027D4E0;
    m_platform = -1;
    m_previousPlatform = -1;
    static_cast<CStateChaseTarget*>(*m_states.m_first)->Reset();
}

// 0x801F040C (128 bytes)
int CFallAwayGameAI::ShouldUpdate() const {
    int should = 0;
    if (RefereeOf(this)->m_isPlaying != 0) {
        CFallAwayGameReferee* game = RefereeOf(this);
        should = 0;
        if (game->RoundOver() == 0)
            should = RefereeOf(this)->HasActorFallenOutOfArena(m_body) == 0;
    }
    return should;
}

// 0x801F048C (48 bytes)
CFallAwayGameAI::CStateChaseTarget::~CStateChaseTarget() {}

// 0x801F04BC (56 bytes)
void CFallAwayGameAI::CStateChaseTarget::Setup(CStateMachine* machine) {
    Reset();
    static_cast<CFallAwayGameAI*>(machine)->m_target.Link(0);
}

// 0x801F04F4 (4 bytes)
void CFallAwayGameAI::CStateChaseTarget::Exit(CStateMachine*) {}

// 0x801F04F8 (20 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CFallAwayGameAI::CStateChaseTarget::Reset() {
    m_time = -1.0f;
    unknown8 = -1.0f;
}

}

// 0x801F050C (44 bytes)
extern "C" void _GLOBAL__I_FallAwayGameAI_cpp() { __sinit_FallAwayGameAI_cpp(1, 65535); }
