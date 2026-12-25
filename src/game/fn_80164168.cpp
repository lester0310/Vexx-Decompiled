// CPlayerAttack::ApplyPlayerAttack (0x80164168 - 0x8016527C), name suggested by the PS2 build.
//
// Tests one frame of a player attack against the level and hits every actor that it touches. The attack
// is a sphere at a point fixed to the player, or a sphere that sweeps from its position of the last frame.
// It can also bounce the player back when an obstacle blocks the sphere.
// Built with -mps-float, like its neighbours.
// Owns .rodata 0x80276F7C-0x80276F88 (0, 0.5, -1), so those constants must stay literals.

typedef int xbool;
typedef unsigned int u32;

#include "game/actor.hpp"

typedef CActor::dynamic_cast_info_type TypeInfo;

inline float x_sqr(float x) { return x * x; }

struct xcolor {
    unsigned char R, G, B, A;
    inline xcolor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        A = a;
        R = r;
        G = g;
        B = b;
    }
};

class CPlayerObject;

struct HitEvent {
    int m_Id;
    int m_Damaged;
    int m_Creature;
    int m_Blocked;
    inline HitEvent(int id, int damaged, int creature, int blocked) {
        m_Id = id;
        m_Damaged = damaged;
        m_Creature = creature;
        m_Blocked = blocked;
    }
};

// Tests of an actor. The compiled code of this unit tells them apart from the members of CActor, which end in 1 or 0.
static inline bool Has(const u32& flags, u32 flag) { return (flags & flag) != 0; }
static inline bool HasKind(const CActor* actor, u32 kind) { return Has(actor->m_kinds, kind); }
static inline bool HasSetting(const CActor* actor, u32 setting) { return Has(actor->m_settings, setting); }
static inline bool IsFiltered(const CActor* actor) { return Has(actor->m_privateSettings, 2); }
static inline bool IsPart(const void* part) { return part != 0; }
static inline bool HasCollision(const CActor* actor) { return IsPart(actor->m_collision.Get()); }
static inline bool IsSolid(const CActor* actor) {
    return HasSetting(actor, CActor::kCollides) && actor->m_isActive && HasCollision(actor);
}
static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
static inline float HealthOf(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_health : 0.0f; }

class CCreature : public CActor {};

inline bool CanCollide(CActor* a, CActor* b) {
    bool result = false;
    if (IsSolid(a) && IsSolid(b)) {
        if (!HasKind(b, a->m_alsoIgnores) &&
            HasKind(b, a->m_collidesWith | a->m_ignores) &&
            !HasKind(a, b->m_alsoIgnores) &&
            (!IsFiltered(a) || a->ShouldCollideWith(*b)) &&
            (!IsFiltered(b) || b->ShouldCollideWith(*a)))
            result = true;
    }
    return result;
}

struct CQuickVector {
    CActor** m_pBegin;
    CActor** m_pEnd;
    CActor** m_pCapacity;
    CActor* m_Data[300];
    inline void push_back(CActor* actor) {
        *m_pEnd = actor;
        m_pEnd++;
    }
};

struct CBox {
    vector3 Min, Max;
    inline void SetSphere(const vector3& center, float radius) {
        Min.x = center.x - radius;
        Min.y = center.y - radius;
        Min.z = center.z - radius;
        Max.x = center.x + radius;
        Max.y = center.y + radius;
        Max.z = center.z + radius;
    }
};

class CPlayerAttack {
public:
    void ApplyPlayerAttack(const vector3& position, CPlayerObject& player, int index) const;
    void ApplyPlayerAttack(CActor& actor, const vector3& hit, int part, CPlayerObject& player) const;
    void BouncePlayerBack(CPlayerObject& player, const vector3& movement) const;

    float m_Damage;                   // 0x00
    float m_Radius;                   // 0x04
    float m_ObstacleRadius;           // 0x08
    char pad0C[0x20 - 0x0C];
    int m_Id;                         // 0x20
    int pad24;
    xbool m_UsePoint;                 // 0x28
    vector3 m_Point;                  // 0x2C
    float m_Time;                     // 0x38
};

struct CRecentAttack {
    CPlayerObject* m_pOwner;          // 0x00
    const CPlayerAttack* m_pAttack;   // 0x04
    int m_Index;                      // 0x08
    vector3 m_LocalPosition;          // 0x0C
    vector3 m_Position;               // 0x18
    float m_Time;                     // 0x24
};

struct CRecentPlayerAttacks {
    int pad00;
    CRecentAttack* m_pFirst;          // 0x04
    CRecentAttack* m_pLast;           // 0x08
};

class CPlayerObject : public CActor {
public:
    char unknown616[0x7C8 - 616];
    CRecentPlayerAttacks m_RecentAttacks; // 0x7C8
};

struct CDebugFlags {
    int On;
    int pad;
    int Enabled;
};

extern "C" {
extern const TypeInfo lbl_802A7D00; // CCreature
extern CDebugFlags lbl_8030A908;

unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char);
int HasRecentVictim__20CRecentPlayerAttacksP6CActor(const CRecentPlayerAttacks*, const CActor*);
void Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(CBox*, const vector3& start, float radius, const vector3& delta);

// CLevel::ListCollidingActors
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const CLevel*, CQuickVector&, const CBox&, int groups);
// CRecentPlayerAttacks::Add, Find and FindLastObstacleCheck
void Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(CRecentPlayerAttacks*, CPlayerObject*, const CPlayerAttack*, int index, const vector3& local, const vector3& world);
CRecentAttack* Find__20CRecentPlayerAttacksCFi(CRecentPlayerAttacks*, int index);
CRecentAttack* FindLastObstacleCheck__20CRecentPlayerAttacksCFv(const CRecentPlayerAttacks*);
}

inline bool IsDebugOn() { return lbl_8030A908.Enabled && lbl_8030A908.On; }

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* info = actor->fn_800D221C();
    const TypeInfo* type = Type;
    if (type == info ||
        (info != 0 &&
         CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0)) {
        result = true;
    }
    return result;
}

static inline CCreature* CreatureCast(CActor* actor) {
    return actor && IsKindOf<&lbl_802A7D00>(actor) ? (CCreature*)actor : 0;
}

void CPlayerAttack::ApplyPlayerAttack(const vector3& position, CPlayerObject& playerRef, int index) const {
    CPlayerObject* player = &playerRef;
    CLevel* level = player->m_level;
    float radius = m_Radius != 0.0f ? m_Radius : 0.5f;
    CBox box;
    CQuickVector actors;
    actors.m_pBegin = actors.m_Data;
    actors.m_pEnd = actors.m_Data;
    actors.m_pCapacity = actors.m_Data + 300;
    CRecentAttack* recent = index >= 0 ? Find__20CRecentPlayerAttacksCFi(&player->m_RecentAttacks, index) : 0;

    if (m_UsePoint) {
        vector3 point = player->WorldPosition(m_Point);
        box.SetSphere(point, radius);
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, 0x401);
        for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
            CActor* actor = *p;
            if (!IsSolid(actor))
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (HasKind(actor, 2))
                continue;
            vector3 hit = PositionOf(actor) - point;
            if (!(hit.LengthSquared() < x_sqr(actor->m_radius + radius)))
                continue;
            int part = actor->ClosestPartWhichIntersectsSphere(hit, point, radius, 0x40);
            if (part < 0)
                continue;
            if (HasRecentVictim__20CRecentPlayerAttacksP6CActor(&player->m_RecentAttacks, actor))
                continue;
            if (IsDebugOn()) {
                xcolor color(255, 255, 255, 255);
            }
            ApplyPlayerAttack(*actor, hit, part, *player);
        }

        if (m_ObstacleRadius > 0.0f) {
            CRecentAttack* last = FindLastObstacleCheck__20CRecentPlayerAttacksCFv(&player->m_RecentAttacks);
            if (level->m_worldActor)
                actors.push_back(level->m_worldActor);
            vector3 start = !last ? player->m_position : last->m_Position;
            vector3 delta = point - start;
            if (IsDebugOn()) {
                xcolor startColor(255, 255, 255, 255);
                xcolor endColor(255, 255, 255, 255);
            }
            xbool blocked = 0;
            for (CActor** p = actors.m_pBegin; p != actors.m_pEnd && !blocked; p++) {
                CActor* actor = *p;
                if (CreatureCast(actor))
                    continue;
                if (actor == player)
                    continue;
                if (!HasKind(actor, 1) && !HasKind(actor, 2) && !HasKind(actor, 0x100))
                    continue;
                if (HealthOf(actor) != 0.0f)
                    continue;
                CCollision collision;
                unsigned char flags = NonCollidingFaceFlags__15CollisionOctreev();
                SetNonCollidingFaceFlags__15CollisionOctreeUc(flags | 0x20);
                blocked = actor->FindClosestBlockingCollisionFromSphere(collision, start, delta, m_ObstacleRadius);
                SetNonCollidingFaceFlags__15CollisionOctreeUc(flags);
                if (blocked) {
                    if (IsDebugOn()) {
                        xcolor color(255, 255, 255, 255);
                    }
                    BouncePlayerBack(*player, player->WorldPosition(vector3(0.0f, 0.0f, -1.0f)));
                    HitEvent event(m_Id, 0, 0, 1);
                    const CCollision* previous = level->m_collision;
                    level->m_collision = &collision;
                    player->HandleCause(47, actor, &event);
                    level->m_collision = previous;
                }
            }
        }
        if (m_Time > 0.0f)
            Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(&player->m_RecentAttacks, player, this, -1, m_Point, point);
    } else if (!recent) {
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        box.SetSphere(position, radius);
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, 0x401);
        for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
            CActor* actor = *p;
            if (!IsSolid(actor))
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (HasKind(actor, 2))
                continue;
            vector3 hit = PositionOf(actor) - position;
            if (!(hit.LengthSquared() < x_sqr(actor->m_radius + radius)))
                continue;
            int part = actor->ClosestPartWhichIntersectsSphere(hit, position, radius, 0x40);
            if (part < 0)
                continue;
            if (IsDebugOn()) {
                xcolor color(255, 255, 255, 255);
            }
            ApplyPlayerAttack(*actor, hit, part, *player);
        }
        if (index >= 0)
            Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(&player->m_RecentAttacks, player, this, index, player->LocalPosition(position), position);
    } else {
        vector3 start = recent->m_Position;
        vector3 delta = position - start;
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&box, start, radius, delta);
        ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(level, actors, box, 0x401);
        if (IsDebugOn()) {
            xcolor color(255, 255, 255, 255);
        }
        CCollision collision;
        for (CActor** p = actors.m_pBegin; p != actors.m_pEnd; p++) {
            CActor* actor = *p;
            if (HasKind(actor, 2))
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (actor->FindClosestBlockingCollisionFromSphere(collision, start, delta, radius, 0x40)) {
                if (IsDebugOn()) {
                    xcolor color(255, 255, 255, 255);
                }
                ApplyPlayerAttack(*actor, collision.m_touchPoint, collision.m_targetPart, *player);
            }
        }
        if (m_ObstacleRadius > 0.0f) {
            if (IsDebugOn()) {
                xcolor color(255, 255, 255, 255);
            }
            if (level->m_worldActor)
                actors.push_back(level->m_worldActor);
            xbool blocked = 0;
            for (CActor** p = actors.m_pBegin; p != actors.m_pEnd && !blocked; p++) {
                CActor* actor = *p;
                if (CreatureCast(actor))
                    continue;
                if (actor == player)
                    continue;
                if (actor->FindClosestBlockingCollisionFromSphere(collision, start, delta, m_ObstacleRadius)) {
                    blocked = 1;
                    BouncePlayerBack(*player, player->WorldPosition(vector3(0.0f, 0.0f, -1.0f)));
                }
            }
        }
        recent->m_Position = position;
        recent->m_LocalPosition = player->LocalPosition(position);
    }
}
