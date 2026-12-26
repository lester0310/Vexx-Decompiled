#ifndef GAME_ENEMIES_PREDATORS_HPP
#define GAME_ENEMIES_PREDATORS_HPP
// Shared types of the predators (0x801D6F94 - 0x801DA23C): two enemies that lunge at the player, and the watcher, which follows the
// navigation graph and takes the player with its tentacle or tongue.
//
// INFERRED: the names of the types and fields come from what the code does with them.
#include "game/enemies_stalkers.hpp"

// Runs out after a time picked at random around a base value.
struct RandomTimer {
    float base, spread;
    float limit;                    // 8
    float elapsed;                  // 12
    void Clear() {
        base = -1.0f;
        spread = -1.0f;
        limit = -1.0f;
        elapsed = -1.0f;
    }
    void Restart() {
        limit = base + x_frand__Fff(-spread, spread);
        limit = maxFloat(limit, 0.0f);
        elapsed = 0.0f;
    }
    void Advance(float time) { elapsed += time; }
    bool IsOver() const { return elapsed > limit; }
};

struct NavNode {
    char pad0[104];
    float radius;                   // 104
};
struct NavLink {
    int words[2];
    int from, to;                   // 8: node numbers
};
struct LinkList { int items[12]; };
struct NavData;
struct Reach { float nearest, farthest; };
struct BoneChain { int words[23]; };

// The third enemy: it waits, follows the player from node to node, and reacts to messages of the level.
struct Predator : Creature {
    int word1400, word1404;
    float value1408;                // 1408
    float messageTime;              // 1412: negative when it does not count
    Matrix4 head;                   // 1416
    Vec3 mouth;                     // 1480
    Look look;                      // 1492
    BoneChain chain;                // 1528
    NavData* nav;                   // 1620
    int nextNode;                   // 1624
    int lastNode;                   // 1628
    int playerNode;                 // 1632: -1 when not known
    int ownNode;                    // 1636: -1 when not known
    int path[4];                    // 1640
    RandomTimer callTimer;          // 1656
    RandomTimer idleTimer;          // 1672
    unsigned char chasing;          // 1688
    unsigned char resting;          // 1689
    unsigned char chaseAsked;       // 1690
    unsigned char restAsked;        // 1691
    unsigned char active;           // 1692
    unsigned char waiting;          // 1693
    unsigned char mustTurn;         // 1694
    unsigned char asleep;           // 1695
    unsigned char forced;           // 1696
    unsigned char held;             // 1697
    unsigned char toggled;          // 1698
    unsigned char noticed;          // 1699

    int OwnNode() const;
    int PlayerNode() const;
};
// The table pointer as a plain field, for the functions that set it.
struct PredatorTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[796];
    float value1408, messageTime;
    Matrix4 head;
    Vec3 mouth;
    Look look;
    BoneChain chain;
    NavData* nav;
    int nextNode, lastNode, playerNode, ownNode;
    int path[4];
    RandomTimer callTimer, idleTimer;
    unsigned char chasing, resting, chaseAsked, restAsked, active, waiting, mustTurn, asleep, forced, held, toggled, noticed;
};

// What hit the creature.
struct Hit {
    float damage;
    int words[3];
    struct HitPart* part;           // 16
};
struct HitPart { char pad0[100]; int bone; };
struct Bone { char pad0[40]; const char* name; };
struct BoneList {
    int words[3];
    Bone** first;                   // 12
    Bone** begin() const { return first; }
    Bone* const& operator[](unsigned index) const { return *(begin() + index); }
};
struct BodyParts { char pad0[164]; BoneList* bones; };
struct NavLevel { char pad0[260]; NavData* nav; };
struct ModeSettings { int words[3]; int flags; };

extern "C" {
extern const int __vt__8CPodling[], __vt__7CPuggle[], __vt__4CRex[];
extern char m_ModeHierarchy__8CPodling[], m_ModeTable__8CPodling[], m_ModeHierarchy__7CPuggle[], m_ModeTable__7CPuggle[], m_ModeHierarchy__4CRex[], m_ModeTable__4CRex[];
extern const Property MemberProperties__7CModdax, MemberProperties__8CPodling, MemberProperties__7CPuggle, MemberProperties__4CRex;
extern const int lbl_802852A0[1], lbl_8028529C[1];
extern const char *HEAD_COLLISION_SPHERE__17_unnamed_Rex_cpp_, *lbl_802A7DDC, *lbl_802A7DE0, *lbl_802A7DE4, *lbl_802A7DE8, *lbl_802A7DEC, *lbl_802A7DF0, *lbl_802A7DF4,
    *lbl_802A7DF8, *lbl_802A7DFC;
extern int m_AllCreaturesAreBrainDead__9CCreature, lbl_8031EC30, lbl_8031EC58;

void fillWords(int* begin, int* end, const int& value) __asm__("fn_80255410");
NavNode* CNavData_GetNode(NavData*, int);
NavLink* CNavData_GetLink(NavData*, int);
const Vec3* CNavNode_Position(NavNode*);
int CNavNode_GetConnection(NavNode*, int);
int DoAStarPathfind__8CNavDataFiP6CActor(NavData*, int start, Creature*);
void FillPathfindList__8CNavDataFPii(NavData*, int* path, int count);
void AddGoalNode__8CNavDataFi(NavData*, int goal);
void ClearPathfindData__8CNavDataFv(NavData*);
int GetClosest2DNode__8CNavDataCFRC7vector3(NavData*, const Vec3&);
int EnterRecoverOrNextBestMode__9CCreatureFv(Creature*);
void TurnTowardsPlayer__9CCreatureFf(Creature*, float);
int EnterModeAfterCollisionWithPlayer__9CCreatureFR6CActor(Creature*, Creature*);
void takeHit(Creature*, Creature*, int) __asm__("HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision");
void takeDamage(Creature*, Hit*, int) __asm__("HandleDamage__9CCreatureFR11CDamageInfoi");
PredatorTable* __ct__9CCreatureFPCcPCcPCc(PredatorTable*, int, int, int);
void fn_801CF850(PredatorTable*, int);
void Initialize__16CInterestManagerFP6CActori7vector2i(BoneChain*, Creature*, int, Reach, int);
void Update__16CInterestManagerFf(BoneChain*, float);
void __ct__16CInterestManagerFv(BoneChain*);
void __dt__16CInterestManagerFv(BoneChain*, int);
void GuardRoom__4CRexFf(Predator*, float);

void fn_801D7314(int, int);
CreatureTable* __ct__8CPodlingFPCcPCcPCc(CreatureTable*, int, int, int);
void EnterStunRecoverMode__8CPodlingFv();
void AdvanceStunRecoverMode__8CPodlingFf(Creature*);
void ExitStunRecoverMode__8CPodlingFv();
void EnterChargeMode__7CPuggleFv(Creature*);
void AdvanceChargeMode__7CPuggleFf(Creature*);
void AdvanceMissedMode__7CPuggleFf(Creature*);
void EnterMissedMode__7CPuggleFv(Creature*);
PredatorTable* __ct__4CRexFPCcPCcPCc(PredatorTable*, int, int, int);
const Matrix4* HeadTrackCallBack__4CRexFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
void TurnToGrowl__4CRexFf(Predator*, float);
void ApproachPlayer__4CRexFf(Predator*, float);
void JumpAtPlayer__4CRexFf(Predator*, float);
void fn_801D96C4(Predator*);
void TurnTowardsPos__4CRexFff(Creature*, float x, float z);
}

inline void RotateZ(Matrix4& matrix, float angle) {
    Matrix4 T;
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
inline void PreRotateY(Matrix4& matrix, float angle) {
    Matrix4 T;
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

inline int Predator::OwnNode() const { return ownNode != -1 ? ownNode : GetClosest2DNode__8CNavDataCFRC7vector3(nav, position); }
inline int Predator::PlayerNode() const {
    return playerNode != -1 ? playerNode : GetClosest2DNode__8CNavDataCFRC7vector3(nav, Player__6CLevelCFi(level, 0)->position);
}

inline float FlatDistanceSquared(const ActorBase* a, const Vec3& point) {
    float x = a->position.x - point.x, z = a->position.z - point.z;
    return x * x + z * z;
}
inline void TurnTo(Creature* self, NavNode* node) { TurnTowardsPos__4CRexFff(self, CNavNode_Position(node)->x, CNavNode_Position(node)->z); }

// INFERRED: what the flag in settings620 means.
inline bool HasTurnSetting(const Creature* self) {
    bool set = true;
    if (!(self->settings620 & 0x40))
        set = false;
    return set;
}
inline bool HasTarget(const ActorTarget& target) {
    int found = sym_CGeneralAi_CTarget_operator(&target);
    bool has = true;
    if (!found)
        has = false;
    return has;
}
inline bool HasActorKind8(const ActorBase* actor) {
    bool has = true;
    if (!(actor->kinds & 8))
        has = false;
    return has;
}

inline int EndOf(const NavLink* link) { return link->to; }
// The other end of a link picked by chance; not the way back, unless there is no other.
inline int NodeByChance(const Predator* self, const LinkList& links, int count) {
    while (true) {
        NavLink* link = CNavData_GetLink(self->nav, links.items[x_rand2(0, count - 1)]);
        if (((self->lastNode == link->from && self->nextNode == EndOf(link))
             || (self->nextNode == link->from && self->lastNode == link->to)) && count != 1)
            continue;
        if (self->nextNode == link->from)
            return link->to;
        return link->from;
    }
}

extern "C" {
inline const ModeSettings* SettingsOf(const Creature* self) {
    return LacksMode(self) ? 0 : reinterpret_cast<const ModeSettings*>(self->mode->words[2]);
}
inline bool UsesChain(const ModeSettings* settings) {
    bool uses = true;
    if (!(settings->flags & 8))
        uses = false;
    return uses;
}
}

#endif
