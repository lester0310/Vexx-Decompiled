// Vexx (GJXP51) - CStateMachine, CBaseVexxAI and the opponents that move Vexx in a scene
// Range: 0x8019A564 - 0x8019C024 (6848 bytes, 31 functions). The file name is from the PS2 build (names of static variables).
// Built with -mps-float. Owns .rodata 0x8027D470-0x8027D59C and .bss 0x8031E748-0x8031E768, so the constants must stay literals.
//
// The order of the original file: large functions, the static initializer, small functions. GCC puts inline functions behind the static
// initializer, in the order of their definition, so the small ones stand first here, with the word inline.
#pragma implementation "state_machine.hpp"
#pragma implementation "state.hpp"
#include "game/player.hpp"
#include "game/state.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8027D3D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D404[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D420[] = "Filename not saved in release builds.";
extern const char lbl_8027D448[] = "Blocking on an async load for CRC=%x.\n";
}

class CNavNode;
class CNavData;
struct Allocator {
    Allocator() {}
};
struct DeleteState {};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027D470[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D49C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D4B8[] = "Filename not saved in release builds.";
// The speeds of an opponent. The files of the mini games read them too.
extern const float lbl_8027D4E0 = 0.0f;
extern const float lbl_8027D4E4 = 0.95f;

extern const float lbl_8027D588;  // 0: at the end of the file
extern const float lbl_8027D58C;  // 1e-25: the shortest vector with a direction
extern ActorRef m_pYabu__Q26Bosses12CNormalYabu1;
float x_1oversqrt__Ff(float);
void SetMiniGameAI__13CPlayerObjectFP6CActor(CPlayerObject*, CActor* ai);  // sets m_miniGameAI
int IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(CPlayerObject*);               // is its mode one of 38 to 40?
int GetClosestNode__8CNavDataCFRC7vector3(CNavData*, const vector3&);
CNavNode* CNavData_GetNode(CNavData*, int);
const vector3& CNavNode_Position(const CNavNode*);
void ClearPathfindData__8CNavDataFv(CNavData*);
void AddGoalNode__8CNavDataFi(CNavData*, int);
int DoAStarPathfind__8CNavDataFiP6CActor(CNavData*, int, CActor*);
void FillPathfindList__8CNavDataFPii(CNavData*, int*, int);
void fill_Pi_Q28CNavData19_enum_570VexxAI_cpp___5x_stdFPiPiRCQ28CNavData19_enum_570VexxAI_cpp(int* first, int* last, const int& value);  // x_std::fill

// The functions of the vectors and of safe_ptr
void* __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(CStateList*, unsigned int count, CState* const& value, const Allocator&);
DeleteState for_each_PPQ213CStateMachine6CState_Q220_unnamed_VexxAI_cpp_8CDeleter___5x_stdFPPQ213CStateMachine6CStatePPQ213CStateMachine6CStateQ220_unnamed_VexxAI_cpp_8CDeleter(CState** first, CState** last, const DeleteState&);  // x_std::for_each
void __dt__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__Fv(CStateList*, int flags);
void* __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_(CBaseVexxAI::CSteps*, const Allocator&);
void push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction(CBaseVexxAI::CSteps*, const CBaseVexxAI::CStep&);           // push_back
void erase__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FPQ211CBaseVexxAI14AIPlayerAction(CBaseVexxAI::CSteps*, CBaseVexxAI::CStep*);                 // erase
void* __ct__17safe_ptr_6CActor_FP6CActor(CBaseVexxAI::CTarget*, CActor*);

// For the destructors that are written out
extern const char __vt__11CBaseVexxAI[];
extern const char __vt__13CStateMachine[];
DeleteState ForEachState(CState** first, CState** last, DeleteState action) __asm__("for_each_PPQ213CStateMachine6CState_Q220_unnamed_VexxAI_cpp_8CDeleter___5x_stdFPPQ213CStateMachine6CStatePPQ213CStateMachine6CStateQ220_unnamed_VexxAI_cpp_8CDeleter");
void DestroySteps(CBaseVexxAI::CSteps*, int mode) __asm__("__dt__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv");
void DestroyTarget(CBaseVexxAI::CTarget*, int mode) __asm__("_._t8safe_ptr1Z6CActor");
void DestroyActor(CActor*, int mode) __asm__("__dt__6CActorFv");

// SetState, for the function that stands before it in the original: GCC would expand it there.
void SetStateOf(CStateMachine*, CState*) __asm__("SetState__13CStateMachineFPQ213CStateMachine6CState");
}

class CNavNode {
public:
    char unknown0[104];
    float m_radius;  // 104
};

inline CStateList::CStateList(unsigned int count) { __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(this, count, 0, Allocator()); }
static inline void DeleteAll(CState** first, CState** last, const DeleteState& action) { for_each_PPQ213CStateMachine6CState_Q220_unnamed_VexxAI_cpp_8CDeleter___5x_stdFPPQ213CStateMachine6CStatePPQ213CStateMachine6CStateQ220_unnamed_VexxAI_cpp_8CDeleter(first, last, action); }
inline CStateList::~CStateList() {
    DeleteAll(m_first, m_last, DeleteState());
    __dt__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__Fv(this, 2);
}
inline CBaseVexxAI::CSteps::CSteps() { __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_(this, Allocator()); }
inline CBaseVexxAI::CTarget::CTarget(CActor* actor) { __ct__17safe_ptr_6CActor_FP6CActor(this, actor); }

static inline float Square(float value) { return value * value; }
static inline bool Normalize(vector3& v) {
    float squared = v.LengthSquared();
    bool isLong = squared >= 1e-25f;
    if (isLong)
        v *= x_1oversqrt__Ff(squared);
    return isLong;
}
static inline const vector3& Position(const CActor* actor) { return actor->m_position; }
static inline CNavData* NavDataOf(const CActor* actor) { return actor->m_level->m_navData; }
// The direction on the ground from one place to another
static inline void SetFlat(vector3& v, const vector3& to, const vector3& from) {
    v.Set(to.x - from.x, 0.0f, to.z - from.z);
    Normalize(v);
}

// Leads the player to an actor or a place, until it is there or the time is over. Method table: 0x802B4EA0
class CVexxCinemaAI : public CBaseVexxAI {
public:
    CVexxCinemaAI();
    virtual void Update(float time);  // 2
    virtual ~CVexxCinemaAI();         // 91
#ifdef TARGET_GC
    void Destroy(int mode);
#endif
    static CVexxCinemaAI* MakeAI(CPlayerObject* player, CActor* target);
    static CVexxCinemaAI* MakeAI(CPlayerObject* player, const vector3& place);

    float m_timeLimit;  // 744: below 0 for none
    float m_time;       // 748
};

// The same, but it jumps when it does not come closer. INFERRED: the name. Method table: 0x802B4B80
class CVexxJumpingCinemaAI : public CBaseVexxAI {
public:
    CVexxJumpingCinemaAI();
    virtual void Update(float time);  // 2
    virtual ~CVexxJumpingCinemaAI();  // 91
#ifdef TARGET_GC
    void Destroy(int mode);
#endif
    static CVexxJumpingCinemaAI* MakeAI(CPlayerObject* player, CActor* target);

    float m_time;          // 744: since the last look at the distance
    float m_lastDistance;  // 748: its square
};

// Leads the player to the middle of the arena of Yabu, and turns the player to Yabu. INFERRED: the name. Method table: 0x802B4860
class CVexxYabuCinemaAI : public CBaseVexxAI {
public:
    CVexxYabuCinemaAI();
    virtual void Update(float time);  // 2
    virtual ~CVexxYabuCinemaAI();     // 91
#ifdef TARGET_GC
    void Destroy(int mode);
#endif
    static CVexxYabuCinemaAI* MakeAI(CPlayerObject* player, CActor* target);

    float m_arrivedTime;  // 744: since the player is there; below 0 before
    float m_timeLimit;    // 748: below 0 for none
    float m_time;         // 752
    vector3 m_lookAt;     // 756
};

static inline unsigned int CountOf(const CBaseVexxAI::CSteps& steps) { return steps.m_last - steps.m_first; }
static inline int HasSteps(const CBaseVexxAI::CSteps& steps) {
    int has = 1;
    if (CountOf(steps) == 0) has = 0;
    return has;
}
static inline bool HasAnySteps(const CBaseVexxAI::CSteps& steps) { return CountOf(steps) != 0; }
static inline int IsOver(const CBaseVexxAI::CStep& step) { return step.m_elapsed > step.m_duration; }

// An object with a constructor that every file of the mini games has. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x8019B670 - 0x8019BFF8: the small functions
inline CStateMachine::~CStateMachine() {}

inline void CStateMachine::Update(float time) {
    CActor::Update(time);
    if (m_state && ShouldUpdate()) {
        CState* next = m_state->Update(time, this);
        if (next)
            SetState(next);
    }
}

inline void CStateMachine::End() {
    if (m_state)
        m_state->Exit(this);
    CActor::End();
}

inline CStateMachine::CStateMachine(unsigned int states) : m_body(0), m_state(0), m_previousState(0), m_states(states) {}

inline void CStateMachine::AddState(unsigned int number, CState* state) {
    delete m_states[number];
    m_states[number] = state;
}

inline void CStateMachine::SetState(CState* state) {
    if (m_state)
        m_state->Exit(this);
    m_previousState = m_state;
    m_state = state;
    m_state->Setup(this);
}

inline CState::~CState() {}

inline int CStateMachine::ShouldUpdate() const { return 1; }

#ifndef TARGET_GC
#define DESTRUCTOR(name) inline name::~name() {}
#else
// The destructors of the opponents, written out. As C++ destructors they differ from retail in one stack slot: retail has the result of
// for_each 8 bytes behind its functor here, but 1 byte behind it in ~CStateMachine, and one inline body cannot give both.
static inline void DestroyAI(CBaseVexxAI* ai, int mode) {
    SetMethodTable(ai, __vt__11CBaseVexxAI);
    DestroySteps(&ai->m_steps, 2);
    DestroyTarget(&ai->m_target, 2);
    SetMethodTable(ai, __vt__13CStateMachine);
    CStateList& states = ai->m_states;
    ForEachState(states.m_first, states.m_last, DeleteState());
    __dt__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__Fv(&states, 2);
    DestroyActor(ai, mode);
}
#define DESTRUCTOR(name) inline void name::Destroy(int mode) { DestroyAI(this, mode); }
#endif

DESTRUCTOR(CBaseVexxAI)

inline void CBaseVexxAI::Begin() {
    CActor::Begin();
    CNavData* nav = NavDataOf(this);
    if (nav) {
        m_targetNode = GetClosestNode__8CNavDataCFRC7vector3(nav, m_body->m_position);
        fill_Pi_Q28CNavData19_enum_570VexxAI_cpp___5x_stdFPiPiRCQ28CNavData19_enum_570VexxAI_cpp(m_path, m_path + 4, -1);
    }
}

inline void CBaseVexxAI::MoveTo(const vector3& point) {
    float x = point.x - m_body->m_position.x;
    float z = point.z - m_body->m_position.z;
    vector3* direction = &m_direction;
    direction->x = x;
    direction->y = lbl_8027D588;
    const float* shortest = &lbl_8027D58C;
    direction->z = z;
    float squared = direction->z * direction->z + (direction->x * direction->x + direction->y);
    bool isLong = squared >= *shortest;
    if (isLong)
        *direction *= x_1oversqrt__Ff(squared);
}

inline CBaseVexxAI::CBaseVexxAI(unsigned int states)
    : CStateMachine(states), m_direction(0.0f, 0.0f, 1.0f), m_speed(0.0f), m_target(0), m_targetNode(-1), m_pathNode(-1) {}

inline int CBaseVexxAI::CanCrossNavigationLink(const CNavLink&, int) const { return 1; }

DESTRUCTOR(CVexxCinemaAI)

inline CVexxCinemaAI* CVexxCinemaAI::MakeAI(CPlayerObject* player, CActor* target) {
    CVexxCinemaAI* ai = new CVexxCinemaAI;
    ai->m_body = player;
    ai->m_target.Link(target);
    SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
    player->m_level->SpawnActor(ai, 0);
    player->RemovePublicSetting(static_cast<PublicSettingType>(0x40000));
    ai->SetPosition(player->m_position);
    return ai;
}

inline CVexxCinemaAI* CVexxCinemaAI::MakeAI(CPlayerObject* player, const vector3& place) {
    CVexxCinemaAI* ai = new CVexxCinemaAI;
    ai->m_body = player;
    ai->m_target.Link(0);
    ai->m_place = place;
    SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
    player->m_level->SpawnActor(ai, 0);
    ai->SetPosition(player->m_position);
    return ai;
}

// Name INFERRED (not recovered): describes what the code does.
DESTRUCTOR(CVexxJumpingCinemaAI)

// Name INFERRED (not recovered): describes what the code does.
inline CVexxJumpingCinemaAI* CVexxJumpingCinemaAI::MakeAI(CPlayerObject* player, CActor* target) {
    CVexxJumpingCinemaAI* ai = new CVexxJumpingCinemaAI;
    ai->m_body = player;
    ai->m_target.Link(target);
    SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
    player->m_level->SpawnActor(ai, 0);
    player->RemovePublicSetting(static_cast<PublicSettingType>(0x40000));
    ai->SetPosition(player->m_position);
    float z = player->m_position.z - target->m_position.z;
    float x = player->m_position.x - target->m_position.x;
    ai->m_lastDistance = x * x + z * z;
    return ai;
}

// Name INFERRED (not recovered): describes what the code does.
DESTRUCTOR(CVexxYabuCinemaAI)

// Name INFERRED (not recovered): describes what the code does.
inline CVexxYabuCinemaAI* CVexxYabuCinemaAI::MakeAI(CPlayerObject* player, CActor* target) {
    CVexxYabuCinemaAI* ai = new CVexxYabuCinemaAI;
    ai->m_body = player;
    ai->m_target.Link(target);
    SetMiniGameAI__13CPlayerObjectFP6CActor(player, ai);
    player->m_level->SpawnActor(ai, 0);
    ai->SetPosition(player->m_position);
    ai->m_lookAt = *reinterpret_cast<const vector3*>(reinterpret_cast<const char*>(m_pYabu__Q26Bosses12CNormalYabu1()) + 1444);
    return ai;
}

static inline CBaseVexxAI::CStep& Front(const CBaseVexxAI::CSteps& steps) { return *steps.m_first; }
// 0x8019A564 (316 bytes)
void CBaseVexxAI::Update(float time) {
    CActor::Update(time);
    if (m_state && ShouldUpdate()) {
        CState* next = m_state->Update(time, this);
        if (next)
            SetStateOf(this, next);
    }
    if (CountOf(m_steps) != 0)
        Front(m_steps).m_elapsed += time;
    if (HasSteps(m_steps)) {
        CPlayerObject* player = static_cast<CPlayerObject*>(m_body);
        if (!Front(m_steps).m_isDone) {
            if (player->AttemptToHandleButtonPress(Front(m_steps).m_kind))
                Front(m_steps).m_isDone = 1;
        }
        if (IsOver(Front(m_steps)))
            erase__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FPQ211CBaseVexxAI14AIPlayerAction(&m_steps, &Front(m_steps));
    }
}

// 0x8019A6A0 (240 bytes)
int CBaseVexxAI::NavigateToTarget(const vector3& point) {
    CNavData* nav = NavDataOf(this);
    if (nav) {
        m_pathNode = m_targetNode;
        m_targetNode = GetClosestNode__8CNavDataCFRC7vector3(nav, point);
        if (m_targetNode != -1)
            Pathfind(point);
    } else {
        SetFlat(m_direction, point, Position(m_body));
    }
    return 1;
}

static inline float FlatDistanceSquared(const CActor* actor, const vector3& point) {
    float x = actor->m_position.x - point.x;
    float z = actor->m_position.z - point.z;
    return x * x + z * z;
}

// 0x8019A790 (724 bytes)
void CBaseVexxAI::Pathfind(const vector3& point) {
    CNavData* nav = NavDataOf(this);
    int node = GetClosestNode__8CNavDataCFRC7vector3(nav, Position(m_body));
    if (node == m_targetNode) {
        SetFlat(m_direction, point, Position(m_body));
    } else if (m_path[0] != -1 && m_pathNode == m_targetNode) {
        CNavNode* next = CNavData_GetNode(nav, m_path[0]);
        SetFlat(m_direction, CNavNode_Position(next), Position(m_body));
        float reach = Square(next->m_radius);
        CActor* body = m_body;
        if (FlatDistanceSquared(body, CNavNode_Position(next)) <= reach) {
            for (int i = 1; i < 4; i++)
                m_path[i - 1] = m_path[i];
            m_path[3] = -1;
        }
    } else {
        ClearPathfindData__8CNavDataFv(nav);
        AddGoalNode__8CNavDataFi(nav, m_targetNode);
        DoAStarPathfind__8CNavDataFiP6CActor(nav, node, this);
        FillPathfindList__8CNavDataFPii(nav, m_path, 4);
        m_pathNode = m_targetNode;
        SetFlat(m_direction, CNavNode_Position(CNavData_GetNode(nav, m_path[0])), Position(m_body));
    }
}

static inline int IsSet(const ActorRef& reference) { return reference.m_target != 0 ? 1 : 0; }
static inline const vector3& GoalOf(const CBaseVexxAI* ai) {
    if (IsSet(ai->m_target))
        return ai->m_target->m_position;
    return ai->m_place;
}
static inline float DistanceToGoal(const CActor* body, const vector3& goal) {
    float z = body->m_position.z - goal.z;
    float x = body->m_position.x - goal.x;
    return x * x + z * z;
}

// 0x8019AA64 (516 bytes)
void CVexxCinemaAI::Update(float time) {
    SetPosition(m_body->m_position);
    CBaseVexxAI::Update(time);
    CPlayerObject* player = static_cast<CPlayerObject*>(m_body);
    const vector3& goal = GoalOf(this);
    static float reach = Square(0.5f);
    float distance = DistanceToGoal(m_body, goal);
    if ((m_timeLimit >= 0.0f && (m_time += time) > m_timeLimit) || distance < reach) {
        SetMiniGameAI__13CPlayerObjectFP6CActor(player, 0);
        player->AddPublicSetting(static_cast<PublicSettingType>(0x40000));
        End();
        return;
    }
    SetFlat(m_direction, GoalOf(this), Position(m_body));
    m_speed = 0.95f;
}

// 0x8019AC68 (220 bytes)
CVexxCinemaAI::CVexxCinemaAI() : CBaseVexxAI(0), m_timeLimit(-1.0f), m_time(0.0f) {}

static inline float Absolute(float value) {
    if (value < 0.0f) value = -value;
    return value;
}

// 0x8019AD44 (600 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CVexxJumpingCinemaAI::Update(float time) {
    SetPosition(m_body->m_position);
    CBaseVexxAI::Update(time);
    CPlayerObject* player = static_cast<CPlayerObject*>(m_body);
    const vector3& goal = GoalOf(this);
    static float reach = Square(0.5f);
    float distance = DistanceToGoal(m_body, goal);
    if (m_time > 0.25f) {
        if (Absolute(m_lastDistance - distance) < 0.1f)
            push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction(&m_steps, CStep(0, 0.2f));
        m_time = 0.0f;
        m_lastDistance = distance;
    } else {
        m_time += time;
    }
    if (distance < reach) {
        SetMiniGameAI__13CPlayerObjectFP6CActor(player, 0);
        player->AddPublicSetting(static_cast<PublicSettingType>(0x40000));
        End();
        return;
    }
    SetFlat(m_direction, GoalOf(this), Position(m_body));
    m_speed = 0.95f;
}

// 0x8019AF9C (212 bytes)
// Name INFERRED (not recovered): describes what the code does.
CVexxJumpingCinemaAI::CVexxJumpingCinemaAI() : CBaseVexxAI(0), m_time(0.0f), m_lastDistance(0.0f) {}

static inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    return Square(a->m_position.x - b->m_position.x) + Square(a->m_position.z - b->m_position.z);
}
static inline CPlayerObject* PlayerOf(const CBaseVexxAI* ai) { return static_cast<CPlayerObject*>(ai->m_body); }
static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }
static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }
static inline radian3& Angles(CActor* actor) {
    actor->m_oldParts |= CActor::kRotated;
    return actor->m_rotation.EditAngles();
}

// 0x8019B070 (1280 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CVexxYabuCinemaAI::Update(float time) {
    CPlayerObject* player = static_cast<CPlayerObject*>(m_body);
    SetPosition(Position(player));
    CBaseVexxAI::Update(time);
    if (m_timeLimit >= 0.0f && (m_time += time) > m_timeLimit) {
        Angles(player).y += player->YawTo(m_lookAt);
        player->SetPosition(vector3(0.0f, Position(player).y, 0.0f));
        SetMode(0);
        SetMode(1);
        SetMiniGameAI__13CPlayerObjectFP6CActor(player, 0);
        End();
    } else if (m_arrivedTime >= 0.0f) {
        m_arrivedTime += time;
        if (m_arrivedTime > 18.5f) {
            SetMiniGameAI__13CPlayerObjectFP6CActor(player, 0);
            player->SetPosition(vector3(0.0f, Position(player).y, 0.0f));
            Angles(player).y += player->YawTo(m_lookAt);
            End();
        }
    } else if (!HasAnySteps(m_steps) && !IsDead(player) && ModeOf(player) != 30) {
        if (IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(player)) {
            push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction(&m_steps, CStep(0, 0.25f));
        } else {
            static const float reach = Square(0.2f);
            if (FlatDistanceSquared(PlayerOf(this), m_target()) < reach) {
                m_arrivedTime = 0.0f;
                m_speed = 0.0f;
                SetFlat(m_direction, m_lookAt, Position(m_body));
                Angles(player).y += player->YawTo(m_lookAt);
                SetMode(0);
                SetMode(1);
            } else {
                SetFlat(m_direction, vector3(0.0f, 0.0f, 0.0f), Position(m_body));
                m_speed = 0.95f;
            }
        }
    }
}

// 0x8019B570 (216 bytes)
// Name INFERRED (not recovered): describes what the code does.
CVexxYabuCinemaAI::CVexxYabuCinemaAI() : CBaseVexxAI(0), m_arrivedTime(-1.0f), m_timeLimit(-1.0f), m_time(-1.0f) {}

extern "C" {
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_8027D55C[] = "Blocking on an async load for CRC=%x.\n";
// The first value of CStep::m_elapsed: minigame_container_copies has the function
extern const float lbl_8027D584 = 0.0f;
// The next two are of MoveTo. The third is of a function removed by the linker, which stood behind it (INFERRED: its type). As literals, the
// two would come after the third one.
extern const float lbl_8027D588 = 0.0f;
extern const float lbl_8027D58C = 1e-25f;
extern const float lbl_8027D590 = 1e-25f;
}
