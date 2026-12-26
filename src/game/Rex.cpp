// Vexx (GJXP51) - Rex: guards a room, walks from node to node of the navigation graph, and hunts the player
// Range: 0x801D80F0 - 0x801DA3E4 (8948 bytes, 42 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x802853F8-0x802856B4, .data 0x802A7DD8-0x802A7E00 and .bss 0x8031EC4C-0x8031EC5C, so the constants must
// stay literals.
#include "game/paired_matrix.hpp"

#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802853F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80285424[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80285440[] = "Filename not saved in release builds.";
extern const char lbl_80285468[] = "";

extern "C" {
extern const void* const __vt__4CRex[];  // the method table of CRex
extern const CActorModeInfo m_ModeTable__4CRex[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern int m_AllCreaturesAreBrainDead__9CCreature;
matrix4 multiply(const matrix4&, const matrix4&) __asm__("fn_802213BC");
matrix4& multiplyBy(matrix4*, const matrix4&) __asm__("fn_80244798");
int x_strcmp__FPCcT0(const char*, const char*);
void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CActor*, int bone, const matrix4* (*function)(const matrix4*, const matrix4*, const vector3&, int, void*), void* context, int);
void DeactivateOverrideBone__6CActorCFi(CActor*, int bone);  // stops the function of the bone. INFERRED
void ActivateOverrideBone__6CActorCFi(CActor*, int bone);  // starts it. INFERRED
void TurnTowardsPlayer__9CCreatureFf(CCreature*, float);
void __dt__13CBossCreatureFv(CBossCreature*, int);  // the destructor of CBossCreature
void __dt__9CCreatureFv(CCreature* self);
}

// The navigation graph. nav_types.hpp has the real classes; it does not go together with the class of the actors yet.
struct NavNode {
    char unknown0[104];
    float m_radius;  // 104
};
struct NavLink {
    int unknown0[2];
    int m_from, m_to;  // 8: node numbers
};
struct NavLinks { int m_items[12]; };
struct InterestRange { float m_nearest, m_farthest; };
extern "C" {
NavNode* CNavData_GetNode(CNavData*, int);
NavLink* CNavData_GetLink(CNavData*, int);
const vector3* CNavNode_Position(NavNode*);
int CNavNode_GetConnection(NavNode*, int);
int DoAStarPathfind__8CNavDataFiP6CActor(CNavData*, int start, CActor*);
void FillPathfindList__8CNavDataFPii(CNavData*, int* path, int count);
void AddGoalNode__8CNavDataFi(CNavData*, int goal);
void ClearPathfindData__8CNavDataFv(CNavData*);
int GetClosest2DNode__8CNavDataCFRC7vector3(CNavData*, const vector3&);
void fillWords(int* begin, int* end, const int& value) __asm__("fn_80255410");
void Initialize__16CInterestManagerFP6CActori7vector2i(CRex::Interest*, CActor*, int, InterestRange, int);
void Update__16CInterestManagerFf(CRex::Interest*, float);
void __ct__16CInterestManagerFv(CRex::Interest*);
void __dt__16CInterestManagerFv(CRex::Interest*, int);
}

static const char* HEAD_COLLISION_SPHERE = "DeathBounds";

extern "C" const CProperty MemberProperties__4CRex[] = {
    {"kr", 13, 1408, 0},
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__4CRex = {m_ModeTable__4CRex, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__4CRex[] = {
    {19, "Run", CRex::EnterRun, CRex::AdvanceRun, CRex::ExitRun, 0, 0, 0},
    {20, "Jump", CRex::EnterJump, CRex::AdvanceJump, CRex::ExitJump, 0, 0, 0},
    {21, "Bark", CRex::EnterBark, CRex::AdvanceBark, CRex::ExitBark, 0, 0, 0},
    {22, "Growl", CRex::EnterGrowl, CRex::AdvanceGrowl, CRex::ExitGrowl, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// INFERRED: the limits are set in a function of their own; only this gives the order of retail.
static inline void SetLookLimits(CLook& look) {
    look.m_lowest.Set(-0.87266463f, -1.0471976f, 0.0f);
    look.m_highest.Set(0.87266463f, 1.0471976f, 0.0f);
    look.m_current.Set(0.0f, 0.0f, 0.0f);
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EC58).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801D80F0 (496 bytes)
CRex::CRex(const char* name, const char* className, const char* geometryFileName) : CBossCreature(name, className, geometryFileName) {
    m_messageTime = -1.0f;
    m_mouth.Set(0.0f, 0.0f, 0.0f);
    SetLookLimits(m_look);
    __ct__16CInterestManagerFv(&m_interest);
    m_nav = 0;
    m_nextNode = -1;
    m_lastNode = -1;
    m_playerNode = -1;
    m_ownNode = -1;
    m_barkTimer.Clear();
    m_jumpTimer.Clear();
    m_waitsForPlayer = 1;
    m_isChasing = 0;
    m_canJump = 0;
    m_mustChase = 0;
    m_mustJump = 0;
    m_playerIsInRoom = 0;
    m_mustGrowl = 0;
    m_isForced = 0;
    m_isHeld = 0;
    m_isOnFloor = 0;
    unknown1408 = 0.0f;
    m_isAsleep = 1;
    m_hasGrowled = 0;
    fillWords(m_path, m_path + 4, -1);
    m_barkTimer.m_base = 3.0f;
    m_barkTimer.m_variation = 2.0f;
    m_jumpTimer.m_base = 2.0f;
    m_jumpTimer.m_variation = 1.0f;
    m_barkTimer.Restart();
    m_jumpTimer.Restart();
}

struct ModeDetails {
    int unknown0[3];
    int m_flags;
};
static inline const ModeDetails* DetailsOf(const CActor* actor) { return LacksMode(actor) ? 0 : static_cast<const ModeDetails*>(static_cast<const void*>(actor->m_mode->m_details)); }
static inline bool LooksAround(const ModeDetails* details) {
    bool looks = true;
    if (!(details->m_flags & 8))
        looks = false;
    return looks;
}

// 0x801D82E0 (872 bytes)
void CRex::Update(float time) {
    if (!Player(this))
        return;
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        SetMode(1);
        CActor::Update(time);
        return;
    }
    m_playerNode = -1;
    m_ownNode = -1;
    int mode = ModeId();
    bool isNear = false;
    if (mode == 19 && FlatDistanceSquared(this, Player(this)) < 7.0f)
        isNear = true;
    if (!isNear && ((DetailsOf(this) && LooksAround(DetailsOf(this))) || mode == 5)) {
        Update__16CInterestManagerFf(&m_interest, time);
        ActivateOverrideBone__6CActorCFi(this, 3);
    } else {
        DeactivateOverrideBone__6CActorCFi(this, 3);
    }
    if (ModeNumber(this) == 19) {
        m_increaseScale = 1.0f;
        m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
        MoveTowardsTarget(time);
    } else if (ModeNumber(this) == 15) {
        m_increaseScale = 1.0f;
    } else {
        m_increaseScale = 0.0f;
        ResetTargets();
    }
    if (m_messageTime >= 0.0f) {
        m_messageTime += time;
        if (m_messageTime >= 2.0f) {
            m_playerIsInRoom = 0;
            m_mustGrowl = 0;
            m_nextNode = -1;
            m_hasGrowled = 0;
            m_messageTime = -1.0f;
        }
    }
    CCreature::Update(time);
    if (mode == 8 || mode == 5 || mode == 22)
        return;
    if (!m_isForced) {
        if (m_isAsleep || !IsAttackable(Player(this))) {
            if (ModeId() != 1)
                SetMode(1);
            return;
        }
        if (m_mustGrowl) {
            TurnToGrowl(time);
            return;
        }
    }
    if (!m_mustChase && !m_mustJump)
        GuardRoom(time);
    else if (m_isChasing || m_mustChase)
        ApproachPlayer(time);
    else if (m_canJump)
        JumpAtPlayer(time);
}

// The messages of the level. INFERRED: the names of the variables
static const char* MESSAGE_FLOOR = "Floor";
static const char* MESSAGE_APPROACH_ENTERED = "Approach: Entered";
static const char* MESSAGE_APPROACH_EXITED = "Approach: Exited";
static const char* MESSAGE_JUMP_ENTERED = "Jump: Entered";
static const char* MESSAGE_JUMP_EXITED = "Jump: Exited";
static const char* MESSAGE_INTRO_CINEMA = "intro_cinema";
static const char* MESSAGE_IGNORE = "ignore";
static const char* MESSAGE_GET_PLAYER = "getplayer";
static const char* MESSAGE_START_PATROL = "start_patrol";

// 0x801D8648 (500 bytes)
void CRex::HandleHey(CActor&, CActor*, const char* message, float) {
    if (!message)
        return;
    if (!x_strcmp__FPCcT0(message, MESSAGE_APPROACH_ENTERED)) {
        m_isChasing = 1;
        m_mustChase = 1;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_APPROACH_EXITED)) {
        m_mustChase = 0;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_JUMP_ENTERED)) {
        m_canJump = 1;
        m_mustJump = 1;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_JUMP_EXITED)) {
        m_canJump = 0;
        m_mustJump = 0;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_FLOOR)) {
        m_mustChase = 0;
        m_isOnFloor = !m_isOnFloor;
        if (!m_isOnFloor) {
            m_messageTime = 0.0f;
        } else {
            m_playerIsInRoom = 1;
            m_nextNode = -1;
            if (!m_hasGrowled) {
                m_mustGrowl = 1;
                m_hasGrowled = 1;
            }
            m_messageTime = -1.0f;
        }
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_INTRO_CINEMA)) {
        m_isAsleep = 0;
        m_isChasing = 1;
        m_mustChase = 1;
        m_isForced = 1;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_IGNORE)) {
        m_isHeld = 1;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_GET_PLAYER)) {
        m_isHeld = 0;
        const float low = 8.0f;
        if (Player(this)->m_position.y < low)
            m_mustGrowl = m_playerIsInRoom;
    } else if (!x_strcmp__FPCcT0(message, MESSAGE_START_PATROL)) {
        m_isAsleep = 0;
    }
}

static inline matrix4 operator*(const matrix4& a, const matrix4& b) { return multiply(a, b); }
static inline void RotateZ(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[1][0] = -S;
    T.M[0][1] = S;
    T.M[1][1] = C;
    matrix = multiply(T, matrix);
}
static inline void PreRotateY(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    multiplyBy(&matrix, T);
}

// 0x801D883C (2536 bytes): the function of the head bone remembers where the mouth is, and turns the head to the player
const matrix4* CRex::HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor) {
    CRex* self = static_cast<CRex*>(static_cast<CActor*>(actor));
    if (IsDead(Player(self)))
        return m2;

    matrix4 world = self->m_objectToWorld;
    world = world * *m1;
    world.AddTranslate(self->m_objectToWorld.TransformNoTranslate(vector3(0.0f, self->m_height, 0.0f)));
    self->m_mouth = world.GetTranslation();
    if (self->ModeId() == 5)
        return m2;
    CLook& look = self->m_look;

    matrix4 parent;
    self->m_geometry->GetBindMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    vector3 target = Player(self)->m_position;
    target -= self->m_mouth;

    vector3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float yaw = Heading(forward) + 3.1415927f;
    float targetPitch = -Pitch(target);
    float targetYaw = Heading(target) + 3.1415927f;

    yaw = Clamp(x_ModAngle2__Ff(targetYaw - yaw), look.m_lowest.m_yaw, look.m_highest.m_yaw);
    pitch = Clamp(x_ModAngle2__Ff(targetPitch - pitch), look.m_lowest.m_pitch, look.m_highest.m_pitch);

    const float turnRate = 0.1f;
    look.m_current.m_pitch += turnRate * x_MinAngleDiff__Fff(pitch, look.m_current.m_pitch);
    look.m_current.m_yaw += turnRate * x_MinAngleDiff__Fff(yaw, look.m_current.m_yaw);

    matrix4 local;
    self->m_geometry->GetBindMatrix(bone, local);
    local.ClearTranslation();
    self->m_headMatrix = parent;
    self->m_headMatrix = self->m_headMatrix * local;
    RotateZ(self->m_headMatrix, -look.m_current.m_yaw);
    PreRotateY(self->m_headMatrix, -look.m_current.m_pitch);
    return &self->m_headMatrix;
}

// 0x801D9224 (320 bytes)
void CRex::TurnToGrowl(float time) {
    const float enough = 0.5235988f;
    CCreature* player = Player(this);
    vector3 way(player->m_position.x - m_position.x, 0.0f, player->m_position.z - m_position.z);
    float angle = Heading(way) + 3.1415927f;
    float turn = x_MinAngleDiff__Fff(angle, m_rotation.Angles().y);
    if (turn < 0.0f ? -turn < enough : turn < enough) {
        m_mustGrowl = 0;
        SetMode(22);
    } else {
        TurnTowardsPlayer__9CCreatureFf(this, time);
    }
}

inline int CRex::OwnNode() const { return m_ownNode != -1 ? m_ownNode : GetClosest2DNode__8CNavDataCFRC7vector3(m_nav, m_position); }
inline int CRex::PlayerNode() const {
    return m_playerNode != -1 ? m_playerNode : GetClosest2DNode__8CNavDataCFRC7vector3(m_nav, Player__6CLevelCFi(m_level, 0)->m_position);
}
static inline float FlatDistanceSquaredTo(const CActor* actor, const vector3& point) {
    float x = actor->m_position.x - point.x, z = actor->m_position.z - point.z;
    return x * x + z * z;
}

// 0x801D9364 (536 bytes): goes to the node of the player
void CRex::ApproachPlayer(float time) {
    m_nextNode = PlayerNode();
    NavNode* node = CNavData_GetNode(m_nav, m_nextNode);
    float reach = Square(node->m_radius);
    if (FlatDistanceSquaredTo(this, *CNavNode_Position(node)) <= reach) {
        if (m_isChasing) {
            m_isForced = 0;
            m_isChasing = 0;
            m_nextNode = -1;
            m_lastNode = -1;
            fillWords(m_path, m_path + 4, -1);
        }
        if (!m_canJump) {
            m_barkTimer.Advance(time);
            if (ModeNumber(this) != 21) {
                if (m_barkTimer.IsOver()) {
                    m_barkTimer.Restart();
                    SetMode(21);
                } else if (ModeNumber(this) != 1) {
                    SetMode(1);
                }
            }
        }
    } else if (m_isChasing) {
        Navigate();
        if (ModeId() != 2)
            SetMode(2);
    }
    TurnTowardsPlayer__9CCreatureFf(this, time);
}

// 0x801D957C (328 bytes)
void CRex::JumpAtPlayer(float time) {
    m_jumpTimer.Advance(time);
    if (OwnNode() != PlayerNode()) {
        m_isChasing = 1;
        return;
    }
    if (ModeId() != 20 && m_jumpTimer.IsOver()) {
        m_jumpTimer.Restart();
        SetMode(20);
    }
    TurnTowardsPlayer__9CCreatureFf(this, time);
}

static inline void TurnToNode(CRex* self, NavNode* node) { self->TurnTowardsPos(CNavNode_Position(node)->x, CNavNode_Position(node)->z); }

// 0x801D96C4 (308 bytes): follows the path to the next node, or looks for a new path
void CRex::Navigate() {
    if (m_path[0] != -1 && m_lastNode == m_nextNode) {
        NavNode* node = CNavData_GetNode(m_nav, m_path[0]);
        TurnToNode(this, node);
        float reach = Square(node->m_radius);
        if (FlatDistanceSquaredTo(this, *CNavNode_Position(node)) <= reach) {
            for (int i = 1; i < 4; ++i)
                m_path[i - 1] = m_path[i];
            m_path[3] = -1;
        }
    } else {
        ClearPathfindData__8CNavDataFv(m_nav);
        AddGoalNode__8CNavDataFi(m_nav, m_nextNode);
        DoAStarPathfind__8CNavDataFiP6CActor(m_nav, OwnNode(), this);
        FillPathfindList__8CNavDataFPii(m_nav, m_path, 4);
        m_lastNode = m_nextNode;
    }
}

static inline int EndOf(const NavLink* link) { return link->m_to; }
// The other end of a link picked by chance; not the way back, unless there is no other.
static inline int NodeByChance(const CRex* self, const NavLinks& links, int count) {
    while (true) {
        NavLink* link = CNavData_GetLink(self->m_nav, links.m_items[x_rand2__Fii(0, count - 1)]);
        if (((self->m_lastNode == link->m_from && self->m_nextNode == EndOf(link))
             || (self->m_nextNode == link->m_from && self->m_lastNode == link->m_to)) && count != 1)
            continue;
        if (self->m_nextNode == link->m_from)
            return link->m_to;
        return link->m_from;
    }
}

// 0x801D97F8 (504 bytes): walks from node to node by chance
void CRex::Patrol() {
    Player(this);
    if (m_nextNode == -1) {
        m_lastNode = m_nextNode;
        m_nextNode = OwnNode();
    }
    NavNode* node = CNavData_GetNode(m_nav, m_nextNode);
    TurnToNode(this, node);
    float reach = Square(node->m_radius);
    if (FlatDistanceSquaredTo(this, *CNavNode_Position(node)) <= reach) {
        NavLinks links;
        int count = 0;
        NavNode* from = CNavData_GetNode(m_nav, m_nextNode);
        for (int i = 0; i < 12; ++i) {
            int link = CNavNode_GetConnection(from, i);
            if (link != -1)
                links.m_items[count++] = link;
        }
        int next = NodeByChance(this, links, count);
        m_lastNode = m_nextNode;
        m_nextNode = next;
    }
    if (ModeId() != 2)
        SetMode(2);
}

// 0x801D99F0 (356 bytes)
void CRex::ChasePlayer(float time) {
    CCreature* player = Player(this);
    if (!m_isHeld) {
        if (ModeId() != 19)
            SetMode(19);
        if (FlatDistanceSquared(player, this) < Square(10.0f)) {
            SetMode(5);
            return;
        }
    }
    m_nextNode = PlayerNode();
    if (OwnNode() == m_nextNode) {
        if (m_isHeld)
            SetMode(1);
        else
            TurnTowardsPlayer__9CCreatureFf(this, time);
    } else {
        Navigate();
    }
}

// 0x801D9B54 (280 bytes): kills the player when it is near the mouth
void CRex::AdvanceAttackMode(float time) {
    TurnTowardsPlayer__9CCreatureFf(this, time);
    if (m_animationHasEnded) {
        SetMode(2);
        return;
    }
    static float nearest = Square(7.56f);
    if (DistanceSquared(Player(this)->Position(), m_mouth) < nearest) {
        SetHealth__6CActorFfii(Player(this), 1, 1, 0.0f);
        Player(this)->SetRendered(0);
    }
}

// 0x801D9C6C (280 bytes): turns a part of the way to a point
void CRex::TurnTowardsPos(float x, float z) {
    const float part = 0.4f;
    vector3 way(x - m_position.x, 0.0f, z - m_position.z);
    float angle = Heading(way) + 3.1415927f;
    float turn = x_MinAngleDiff__Fff(angle, m_rotation.Angles().y) * part;
    ChangeAngles(this).y += turn;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_8028566C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80285694 = 1.0f;  // of a function that the original linker removed

// 0x801D9D84 (40 bytes): the compiler made it in the original, for a static variable of a header
extern "C" void fn_801D9D84(int initialize, int priority) {
    if (priority != 0xFFFF)
        return;
    if (initialize == 0)
        return;
    staticObject.m_value = 0;
}

// 0x801D9DAC (72 bytes)
CActor* CRex::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CRex(name, className, geometryFileName);
}

// The functions of the mode table

// 0x801D9DF4 (4 bytes)
void CRex::EnterRun(CActor&) {}

// 0x801D9DF8 (16 bytes)
void CRex::AdvanceRun(CActor& actor, float) {
    static_cast<CRex&>(actor).m_increaseScale = 1.0f;
}

// 0x801D9E08 (4 bytes)
void CRex::ExitRun(CActor&) {}

// 0x801D9E0C (4 bytes)
void CRex::EnterJump(CActor&) {}

// 0x801D9E10 (72 bytes)
void CRex::AdvanceJump(CActor& actor, float) {
    CRex& rex = static_cast<CRex&>(actor);
    if (rex.m_animationHasEnded)
        rex.SetMode(1);
}

// 0x801D9E58 (4 bytes)
void CRex::ExitJump(CActor&) {}

// 0x801D9E5C (4 bytes)
void CRex::EnterBark(CActor&) {}

// 0x801D9E60 (72 bytes)
void CRex::AdvanceBark(CActor& actor, float) {
    CRex& rex = static_cast<CRex&>(actor);
    if (rex.m_animationHasEnded)
        rex.SetMode(1);
}

// 0x801D9EA8 (4 bytes)
void CRex::ExitBark(CActor&) {}

// 0x801D9EAC (4 bytes)
void CRex::EnterGrowl(CActor&) {}

// 0x801D9EB0 (72 bytes)
void CRex::AdvanceGrowl(CActor& actor, float) {
    CRex& rex = static_cast<CRex&>(actor);
    if (rex.m_animationHasEnded)
        rex.SetMode(19);
}

// 0x801D9EF8 (4 bytes)
void CRex::ExitGrowl(CActor&) {}

// 0x801D9EFC (12 bytes)
const CActorModeInfo* CRex::ModeTable() const {
    return m_ModeTable__4CRex;
}

// 0x801D9F08 (12 bytes)
const CActorModeInfoList* CRex::ModeHierarchy() const {
    return &m_ModeHierarchy__4CRex;
}

// 0x801D9F14 (80 bytes): the destructor
extern "C" void __dt__4CRexFv(CRex* self, int flags) {
    SetMethodTable(self, __vt__4CRex);
    __dt__16CInterestManagerFv(&self->m_interest, 2);
    __dt__13CBossCreatureFv(self, flags);
}

// 0x801D9F64 (152 bytes)
void CRex::Setup() {
    CCreature::Setup();
    InterestRange range;
    range.m_nearest = 90.0f;
    range.m_farthest = 140.0f;
    m_collidesWithPlayer = 0;
    Initialize__16CInterestManagerFP6CActori7vector2i(&m_interest, this, 1, range, 1);
    m_nav = m_level->m_navData;
    unknown1192 = -1.0f;
    unknown944 = 1;
    m_hasFixedNudges = 1;
}

// 0x801D9FFC (104 bytes)
int CRex::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__4CRex) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801DA064 (72 bytes)
void CRex::HandleAllResourcesLoaded(CGeometry* geometry) {
    CCreature::HandleAllResourcesLoaded(geometry);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 3, HeadTrackCallBack, this, 0);
}

static inline int PreviousMode(const CActor* actor) { return LacksMode(actor) ? 0 : actor->m_mode->m_previous; }

// 0x801DA0AC (168 bytes)
void CRex::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    if ((ModeNumber(&player) == 30 || PreviousMode(&player) == 30) && m_waitsForPlayer) {
        SetMode(8);
        m_waitsForPlayer = 0;
    }
    CCreature::HandleCollisionWithPlayer(player, collision);
}

// What hit it, and the spheres of its body. INFERRED: the names
struct HitPart {
    char unknown0[100];
    int m_sphere;
};
struct Hit {
    float m_damage;
    int unknown4[3];
    HitPart* m_part;  // 16
};
struct Sphere {
    char unknown0[40];
    const char* m_name;
};
struct SphereList {
    int unknown0[3];
    Sphere** m_first;  // 12
    Sphere** begin() const { return m_first; }
    Sphere* const& operator[](unsigned int index) const { return *(begin() + index); }
};
struct Body {
    char unknown0[164];
    SphereList* m_spheres;
};

// 0x801DA154 (168 bytes): a hit does no damage; one on a certain part of the body makes it flinch
void CRex::HandleDamage(CDamageInfo& damage, int option) {
    Hit& hit = reinterpret_cast<Hit&>(damage);
    if (hit.m_part && hit.m_part->m_sphere >= 0) {
        if (!x_strcmp__FPCcT0(HEAD_COLLISION_SPHERE, (*reinterpret_cast<Body*>(this)->m_spheres)[hit.m_part->m_sphere]->m_name))
            SetMode(8);
    }
    hit.m_damage = 0.0f;
    CCreature::HandleDamage(damage, option);
}

// 0x801DA1FC (4 bytes)
void CRex::HandleBeingHurt() {}

// 0x801DA200 (48 bytes)
void CRex::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801DA230 (4 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CRex::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801DA234 (8 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CRex::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801DA23C (52 bytes)
void CRex::EnterReturnMode() {
    if (m_hasLookPoint)
        m_hasLookPoint = 0;
    CCreature::EnterReturnMode();
}

struct PlayerState {
    char unknown0[2124];
    int unknown2124;
};

// 0x801DA270 (244 bytes)
void CRex::GuardRoom(float time) {
    CCreature* player = Player(this);
    if (m_isChasing) {
        m_isChasing = 0;
        m_nextNode = -1;
        m_lastNode = -1;
        fillWords(m_path, m_path + 4, -1);
    }
    if (m_playerIsInRoom && !IsDead(player)) {
        if (m_waitsForPlayer)
            m_waitsForPlayer = reinterpret_cast<PlayerState*>(player)->unknown2124 == 0;
        ChasePlayer(time);
    } else {
        m_waitsForPlayer = 1;
        Patrol();
    }
}

// 0x801DA364 (84 bytes)
void CRex::AdvanceStunnedMode(float time) {
    CCreature::AdvanceStunnedMode(time);
    if (m_animationHasEnded)
        SetMode(19);
}

// 0x801DA3B8 (44 bytes)
extern "C" void fn_801DA3B8() {
    fn_801D9D84(1, 0xFFFF);
}
