// Vexx (GJXP51) - CPlayerAttack, CRecentPlayerAttacks and CVexxFireBallMode: what the attacks of the player hit, and the fire balls
// Range: 0x80164168 - 0x80167640 (13528 bytes, 28 functions). The file name is from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80276DC8-0x80277078, so the strings and constants must stay literals.
#pragma implementation "player_attack.hpp"
#pragma implementation "recent_player_attacks.hpp"
#include "game/player.hpp"
#include "game/creature_class.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80276DC8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80276DF4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80276E10[] = "";
extern const char lbl_80276E14[] = "Filename not saved in release builds.";
}

const CProperty CPlayerAttack::MemberProperties[] = {
    {"D", 13, 0, 0},
    {"radi", 13, 4, 0},
    {"ocr", 13, 8, 0},
    {"cnd", 14, 20, 0},
    {"cbb", 13, 12, 0},
    {"cbu", 13, 16, 0},
    {"pbb", 13, 24, 0},
    {"pbbd", 13, 28, 0},
    {"type", 14, 32, 0},
    {"ctype", 14, 36, 0},
    {"T", 13, 56, 0},
    {"dx", 13, 44, 0},
    {"dy", 13, 48, 0},
    {"dz", 13, 52, 0},
    {0, 0, 0, 0},
};

// In a struct, because GCC would keep a second copy of a plain array.
struct PropertyName {
    char m_text[8];
};
extern "C" const PropertyName lbl_80276F74 = {"Type"};

typedef CActor::dynamic_cast_info_type TypeInfo;

// An actor that is hurt, and by what
struct CDamageInfo {
    CDamageInfo(float damage, int type);
    void SetCollision(CCollision* collision) { m_collision = collision; }

    char unknown0[8];
    CActor* m_attacker;       // 8
    int unknown12;
    CCollision* m_collision;  // 16
    int unknown20;
};

// The data of the causes 47 (hit by Vexx) and 48 (hit by a creature)
struct HitEvent {
    HitEvent(int attack, int isDamaged, int isCreature, int isBlocked) {
        m_attack = attack;
        m_isDamaged = isDamaged;
        m_isCreature = isCreature;
        m_isBlocked = isBlocked;
    }

    int m_attack;
    int m_isDamaged;
    int m_isCreature;
    int m_isBlocked;
};

// The colour of a debug drawing that is not in the game any more
struct DebugColor {
    DebugColor(unsigned char newR, unsigned char newG, unsigned char newB, unsigned char newA) {
        a = newA;
        r = newR;
        g = newG;
        b = newB;
    }

    unsigned char r, g, b, a;
};
struct CDebugFlags {
    int m_isOn;
    int unknown4;
    int m_isEnabled;
};

// A list with room for a number of actors
template <int kSize>
struct ActorArray {
    void push_back(CActor* actor) {
        *m_last = actor;
        m_last++;
    }
    CActor** begin() { return m_first; }
    CActor** end() { return m_last; }

    CActor** m_first;
    CActor** m_last;
    CActor** m_end;
    CActor* m_items[kSize];
};
typedef ActorArray<300> CActorQuickVector;

struct SubspaceActors {
    SubspaceActors() {
        m_first = m_items;
        m_last = m_first;
        m_end = m_first + 1000;
    }
    CActor** begin() { return m_first; }
    CActor** end() { return m_last; }

    CActor** m_first;
    CActor** m_last;
    CActor** m_end;
    CActor* m_items[1000];
};
class CCollisionSubspace {
public:
    void SetActors(const CLevel& level, int kinds);
    CAttackBox& Box() { return m_box; }

    CAttackBox m_box;                // 0
    SubspaceActors m_actors;   // 24
};

class CActorInstanceValues {
public:
    void SetValue(unsigned int number, const CLevel& level, unsigned char value);
    void SetValue(CActor* actor, unsigned char value);
};
class CJinxedGame {
public:
    int VexxPowerLevel() const;
    int VexxPowerLimit() const;
    int VexxPowerIsOn() const;
    void SetVexxPowerLevel(int level);
    void SetVexxPowerOn(int isOn);

    char unknown0[160];
    CActorInstanceValues* m_values;  // 160
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
extern CDebugFlags Show__13DebugSettings;
extern const TypeInfo m_dynamic_cast_info__9CCreature;
int lbl_8031D0C8;  // INFERRED: of a static object that many files have
// The direction when there is no other one. The type has no constructor, because the static initializer of this file is written out below.
struct UnitVectorValue {
    operator const vector3&() const { return reinterpret_cast<const vector3&>(*this); }
    float x, y, z;
};
UnitVectorValue ArbitraryHorizontalUnitVector __asm__("ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_");
extern const char VexxFireBallAtr__13ResourceNames[];  // the picture of the fire ball

unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char flags);
unsigned int OriginatingActorId__9CCreatureCFv(const CActor*);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char* className, const char* name);
void ListCollidingActors(const CLevel*, CActorQuickVector&, const CAttackBox&, int kinds) __asm__("ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi");
void x_memcpy__FPvPCvi(void* to, const void* from, int size);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_MinAngleDiff__Fff(float, float);

// Functions of the standard templates
const float& SmallestFloat(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
const float& LargestFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
CActor** FindVictim(CActor** first, CActor** last, CActor* const& actor) __asm__("find_PCP6CActor_PC6CActor___5x_stdFPCP6CActorPCP6CActorRCPC6CActor");
CActor** FindActor(CActor** first, CActor** last, CActor* const& actor) __asm__("findActor");
}

static inline float Square(float x) { return x * x; }
static inline float Smallest(float a, float b) { return SmallestFloat(a, b); }
static inline float Absolute(float x) { return x < 0.0f ? -x : x; }

// Tests of an actor. The compiled code of this unit tells them apart from the members of CActor, which end in 1 or 0.
static inline bool Has(const unsigned int& flags, unsigned int flag) { return (flags & flag) != 0; }
static inline bool HasKind(const CActor* actor, unsigned int kind) { return Has(actor->m_kinds, kind); }
static inline bool HasSetting(const CActor* actor, unsigned int setting) { return Has(actor->m_settings, setting); }
static inline bool IsFiltered(const CActor* actor) { return Has(actor->m_privateSettings, 2); }
static inline bool IsPart(const void* part) { return part != 0; }
static inline bool HasCollision(const CActor* actor) { return IsPart(actor->m_collision.Get()); }
static inline bool IsSolid(const CActor* actor) {
    return HasSetting(actor, CActor::kCollides) && actor->m_isActive && HasCollision(actor);
}
static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
static inline float HealthOf(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_health : 0.0f; }

static inline bool CanCollide(CActor* a, CActor* b) {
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

static inline CRecentPlayerAttacks& RecentAttacksOf(CPlayerObject* player) { return player->m_recentAttacks; }
static inline bool IsDebugOn() { return Show__13DebugSettings.m_isEnabled && Show__13DebugSettings.m_isOn; }

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->dynamic_cast_info();
    const TypeInfo* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent))) {
        result = true;
    }
    return result;
}

template <class T, const TypeInfo* Type>
static inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? (T*)actor : 0;
}

// 0x80164168 (4372 bytes): tests one frame of an attack against the level and hits every actor that it touches. The attack is a sphere at a point fixed to the
// player, or a sphere that sweeps from its position of the last frame. It can also bounce the player back when an obstacle blocks the sphere.
void CPlayerAttack::ApplyPlayerAttack(const vector3& position, CPlayerObject& playerRef, int index) const {
    CPlayerObject* player = &playerRef;
    CLevel* level = player->m_level;
    float radius = m_radius != 0.0f ? m_radius : 0.5f;
    CAttackBox box;
    CActorQuickVector actors;
    actors.m_first = actors.m_items;
    actors.m_last = actors.m_items;
    actors.m_end = actors.m_items + 300;
    CPlayerAttackDamageInfo* recent = index >= 0 ? RecentAttacksOf(player).Find(index) : 0;

    if (m_usesPoint) {
        vector3 point = player->WorldPosition(m_point);
        box.Set(point, radius);
        if (IsDebugOn()) {
            DebugColor color(255, 255, 255, 255);
        }
        ListCollidingActors(level, actors, box, 0x401);
        for (CActor** p = actors.m_first; p != actors.m_last; p++) {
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
            if (!(hit.LengthSquared() < Square(actor->m_radius + radius)))
                continue;
            int part = actor->ClosestPartWhichIntersectsSphere(hit, point, radius, 0x40);
            if (part < 0)
                continue;
            if (RecentAttacksOf(player).HasRecentVictim(actor))
                continue;
            if (IsDebugOn()) {
                DebugColor color(255, 255, 255, 255);
            }
            ApplyPlayerAttack(*actor, hit, part, *player);
        }

        if (m_obstacleRadius > 0.0f) {
            CPlayerAttackDamageInfo* last = RecentAttacksOf(player).FindLastObstacleCheck();
            if (level->m_worldActor)
                actors.push_back(level->m_worldActor);
            vector3 start = !last ? player->m_position : last->m_position;
            vector3 delta = point - start;
            if (IsDebugOn()) {
                DebugColor startColor(255, 255, 255, 255);
                DebugColor endColor(255, 255, 255, 255);
            }
            int blocked = 0;
            for (CActor** p = actors.m_first; p != actors.m_last && !blocked; p++) {
                CActor* actor = *p;
                if (ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(actor))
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
                blocked = actor->FindClosestBlockingCollisionFromSphere(collision, start, delta, m_obstacleRadius);
                SetNonCollidingFaceFlags__15CollisionOctreeUc(flags);
                if (blocked) {
                    if (IsDebugOn()) {
                        DebugColor color(255, 255, 255, 255);
                    }
                    BouncePlayerBack(*player, player->WorldPosition(vector3(0.0f, 0.0f, -1.0f)));
                    HitEvent event(m_type, 0, 0, 1);
                    const CCollision* previous = level->m_collision;
                    level->m_collision = &collision;
                    player->HandleCause(47, actor, &event);
                    level->m_collision = previous;
                }
            }
        }
        if (m_time > 0.0f)
            RecentAttacksOf(player).Add(player, this, -1, m_point, point);
    } else if (!recent) {
        if (IsDebugOn()) {
            DebugColor color(255, 255, 255, 255);
        }
        box.Set(position, radius);
        ListCollidingActors(level, actors, box, 0x401);
        for (CActor** p = actors.m_first; p != actors.m_last; p++) {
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
            if (!(hit.LengthSquared() < Square(actor->m_radius + radius)))
                continue;
            int part = actor->ClosestPartWhichIntersectsSphere(hit, position, radius, 0x40);
            if (part < 0)
                continue;
            if (IsDebugOn()) {
                DebugColor color(255, 255, 255, 255);
            }
            ApplyPlayerAttack(*actor, hit, part, *player);
        }
        if (index >= 0)
            RecentAttacksOf(player).Add(player, this, index, player->LocalPosition(position), position);
    } else {
        vector3 start = recent->m_position;
        vector3 delta = position - start;
        if (IsDebugOn()) {
            DebugColor color(255, 255, 255, 255);
        }
        box.Enclose(start, radius, delta);
        ListCollidingActors(level, actors, box, 0x401);
        if (IsDebugOn()) {
            DebugColor color(255, 255, 255, 255);
        }
        CCollision collision;
        for (CActor** p = actors.m_first; p != actors.m_last; p++) {
            CActor* actor = *p;
            if (HasKind(actor, 2))
                continue;
            if (actor == player)
                continue;
            if (!CanCollide(actor, player))
                continue;
            if (actor->FindClosestBlockingCollisionFromSphere(collision, start, delta, radius, 0x40)) {
                if (IsDebugOn()) {
                    DebugColor color(255, 255, 255, 255);
                }
                ApplyPlayerAttack(*actor, collision.m_contact.m_touchPoint, collision.m_targetPart, *player);
            }
        }
        if (m_obstacleRadius > 0.0f) {
            if (IsDebugOn()) {
                DebugColor color(255, 255, 255, 255);
            }
            if (level->m_worldActor)
                actors.push_back(level->m_worldActor);
            int blocked = 0;
            for (CActor** p = actors.m_first; p != actors.m_last && !blocked; p++) {
                CActor* actor = *p;
                if (ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(actor))
                    continue;
                if (actor == player)
                    continue;
                if (actor->FindClosestBlockingCollisionFromSphere(collision, start, delta, m_obstacleRadius)) {
                    blocked = 1;
                    BouncePlayerBack(*player, player->WorldPosition(vector3(0.0f, 0.0f, -1.0f)));
                }
            }
        }
        recent->m_position = position;
        recent->m_localPosition = player->LocalPosition(position);
    }
}

static inline void* Link(const ActorRef* part) { return part->m_target; }

static inline void SetHit(CCollision* collision, CActor* actor, const vector3& position, int part) {
    collision->m_target = actor;
    collision->m_targetPart = part;
    collision->m_contact.m_touchPoint = position;
}

static inline bool IsDead(const CActor* actor) { return !actor->m_health.Get() || actor->m_health->m_health <= 0.0f; }

// 0x8016527C (924 bytes)
void CPlayerAttack::ApplyPlayerAttack(CActor& victim, const vector3& position, int bone, CPlayerObject& player) const {
    CCreature* creature = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(&victim);
    CRecentPlayerAttacks* recent = &RecentAttacksOf(&player);
    bool isNew = !recent->HasRecentVictim(&victim)
        && (!creature || creature->m_lastAttack != player.unknown1984);
    float before = HealthOf(&victim);
    if (!isNew) {
        return;
    }
    recent->AddRecentVictim(&victim);
    CLevel* level = player.m_level;
    bool isCreature = creature != 0;
    const CCollision* previous = level->m_collision;
    CCollision collision;
    collision.Reset(0, 0);
    SetHit(&collision, &victim, position, bone);
    level->m_collision = &collision;

    CDamageInfo info(m_damage, 0);
    info.SetCollision(&collision);
    info.m_attacker = &player;
    victim.HandleDamage(info, 1);

    float after = HealthOf(&victim);
    bool damaged = false;
    if (after < before || (isCreature && IsDead(&victim))) {
        damaged = true;
    }
    if (!isCreature && HealthOf(&victim) > 0.0f) {
        damaged = true;
    }
    HitEvent event(m_type, damaged, isCreature, 0);
    player.HandleCause(47, &victim, &event);
    victim.HandleCause(47, &player, &event);
    if (isCreature) {
        if (IsDead(creature)) {
            if (creature->m_id == 0) {
                _g_JinxedGame->m_values->SetValue(OriginatingActorId__9CCreatureCFv(creature), *level, 1);
            } else {
                _g_JinxedGame->m_values->SetValue(creature, 1);
            }
        }
        if (isCreature && isNew) {
            if (!Link(&player.m_target) || creature == player.m_target.Get()) {
                BounceVictimBack(*creature, &player, position);
            }
            if (!damaged) {
                BouncePlayerBack(player, position);
            }
        }
    }
    level->m_collision = previous;
}

static inline float StunOf(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_hitStunLeft : 0.0f; }

// 0x80165618 (620 bytes): a creature hits the player
void CPlayerAttack::ApplyCreatureAttack(const vector3& position, CActor* creature, CPlayerObject& player) const {
    CLevel* level = player.m_level;
    float radius = m_radius == 0.0f ? 0.5f : m_radius;
    if (IsDebugOn()) {
        DebugColor color(255, 255, 255, 255);
    }
    if (StunOf(&player) > 0.0f) return;
    if (creature && !HasSetting(creature, 2)) return;
    vector3 hit;
    int part = player.ClosestPartWhichIntersectsSphere(hit, position, radius, 64);
    if (part < 0) return;
    float before = HealthOf(&player);
    const CCollision* previous = level->m_collision;
    CCollision collision;
    collision.Reset(0, 0);
    collision.m_targetPart = part;
    collision.m_target = &player;
    collision.m_contact.m_touchPoint = hit;
    level->m_collision = &collision;

    CDamageInfo info(m_damage, 0);
    info.SetCollision(&collision);
    info.m_attacker = creature;
    player.HandleDamage(info, 1);

    bool damaged = HealthOf(&player) < before;
    HitEvent event(m_type, damaged, 0, 0);
    player.HandleCause(48, creature, &event);
    if (creature) creature->HandleCause(48, &player, &event);
    if (damaged) BounceVictimBack(player, creature, position);
    level->m_collision = previous;
}

// Turns a vector into a direction on the ground. Returns false when there is none.
static inline bool NormalizeFlat(vector3& v) {
    v.y = 0.0f;
    float squared = v.x * v.x + v.z * v.z;
    bool isLong = squared >= 1e-25f;
    if (isLong) {
        float scale = x_1oversqrt__Ff(squared);
        v.x *= scale;
        v.z *= scale;
    }
    return isLong;
}
// Falls back to a scaled copy when the vector is too short to normalise directly.
static inline bool Normalize(vector3& v) {
    float lengthSquared = v.LengthSquared();
    if (lengthSquared >= 1e-7f) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
        v *= lengthSquared;
        return true;
    }
    float bigX = v.x * 1e6f;
    float bigY = v.y * 1e6f;
    float bigZ = v.z * 1e6f;
    lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (lengthSquared >= 1e-7f) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared);
        v.Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
        return true;
    }
    return false;
}
static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline CBasicPhysics& PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) actor->AddPhysics();
    return *actor->m_physics;
}
static inline void SetNudged(CActor* actor, bool isNudged) { actor->m_isNudged = isNudged; }
static inline bool IsPlayer(const CActor* actor) {
    bool result = true;
    if (!(actor->m_kinds & 8)) {
        result = false;
    }
    return result;
}
static inline void SetVelocity(CActor* actor, const vector3& v) { PhysicsOf(actor).m_velocity = v; }
static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

// 0x80165884 (1836 bytes)
// Throws the victim of an attack back and up. Directions: 0 where the attacker faces, 1 the same but always
// away from the attacker, 2 from the attacker to the victim, 3 from the given point to the victim.
void CPlayerAttack::BounceVictimBack(CActor& victimRef, CActor* attacker, const vector3& from) const {
    CActor* victim = &victimRef;
    CCreature* creature = ActorCast<CCreature, &m_dynamic_cast_info__9CCreature>(victim);
    bool isCreature = creature != 0;
    float push;
    if (m_push == 0.0f) {
        push = 0.0f;
    } else {
        push = m_push;
    }
    float lift;
    if (m_lift == 0.0f) {
        lift = 0.0f;
    } else {
        lift = m_lift;
    }
    if (isCreature) {
        push *= creature->NudgeBackMultiplier(m_type);
        lift *= creature->NudgeUpMultiplier(m_type);
        if (ModeOf(creature) == 10) {
            int hits = creature->m_stunCount + 1;
            const float perHit = 0.5f;
            const float limit = 3.0f;
            vector3 direction = attacker->ForwardInWorld();
            NormalizeFlat(direction);
            direction *= Smallest(hits * perHit, limit);
            SetVelocity(victim, direction);
            PhysicsOf(victim).m_velocity += CLevel::YAxis() * lift;
            SetNudged(victim, true);
            return;
        }
    }
    if (push != 0.0f || lift != 0.0f) {
        Clear(PhysicsOf(victim).m_velocity);
        if (push != 0.0f) {
            int mode = m_direction;
            if (attacker == 0 && mode <= 3 && mode >= 0) {
                mode = 3;
            }
            vector3 direction;
            switch (mode) {
            case 0:
                direction = attacker->ForwardInWorld();
                break;
            case 1:
                direction = attacker->ForwardInWorld();
                if (!attacker->IsFacing(victim->m_position)) {
                    Negate(direction);
                }
                break;
            case 2:
                direction = victim->m_position - attacker->m_position;
                if (!Normalize(direction)) {
                    direction = static_cast<const vector3&>(ArbitraryHorizontalUnitVector);
                }
                break;
            case 3:
                direction = victim->m_position - from;
                if (!Normalize(direction)) {
                    direction = static_cast<const vector3&>(ArbitraryHorizontalUnitVector);
                }
                break;
            default:
                direction.Set(1.0f, 0.0f, 0.0f);
                break;
            }
            PhysicsOf(victim).m_velocity += direction * push;
        }
        if (lift != 0.0f) {
            PhysicsOf(victim).m_velocity += CLevel::YAxis() * lift;
        }
        SetNudged(victim, true);
        if (IsPlayer(victim)) {
            static_cast<CPlayerObject*>(victim)->HandleKnocked();
        }
    }
}

// 0x80165FB0 (340 bytes)
void CPlayerAttack::BouncePlayerBack(CPlayerObject& player, const vector3& from) const {
    if (m_playerPush == 0.0f) return;
    vector3 direction = PositionOf(&player) - from;
    if (!NormalizeFlat(direction)) direction = static_cast<const vector3&>(ArbitraryHorizontalUnitVector);
    vector3 velocity = direction;
    velocity *= m_playerPush;
    player.SetVelocityOverride(velocity, m_playerDeceleration, 1);
}

// 0x80166104 (332 bytes)
void CRecentPlayerAttacks::BuildBoundingBox(CAttackBox& box) const {
    box.m_low.Set(1e30f, 1e30f, 1e30f);
    box.m_high.Set(-1e30f, -1e30f, -1e30f);
    for (CPlayerAttackDamageInfo* it = m_attacks.begin(); it != m_attacks.end(); ++it) {
        const vector3& center = it->m_position;
        float radius = it->m_attack->m_radius;
        vector3 low(center.x - radius, center.y - radius, center.z - radius);
        vector3 high(center.x + radius, center.y + radius, center.z + radius);
        box.m_low.x = SmallestFloat(box.m_low.x, low.x);
        box.m_low.y = SmallestFloat(box.m_low.y, low.y);
        box.m_low.z = SmallestFloat(box.m_low.z, low.z);
        box.m_high.x = LargestFloat(box.m_high.x, high.x);
        box.m_high.y = LargestFloat(box.m_high.y, high.y);
        box.m_high.z = LargestFloat(box.m_high.z, high.z);
    }
}

static inline bool Contains(const CVictimList& victims, CActor* const& actor) { return FindVictim(victims.begin(), victims.end(), actor) != victims.end(); }

// 0x80166250 (1260 bytes): the attacks at a point hit until their time is over
void CRecentPlayerAttacks::Update(float time, CLevel& level) {
    CAttackBox box;
    CActorQuickVector actors;
    actors.m_first = actors.m_items;
    actors.m_last = actors.m_items;
    actors.m_end = actors.m_items + 300;
    int built = 0;

    CPlayerAttackDamageInfo* it = m_attacks.m_first;
    if (it == m_attacks.m_last || m_attacks.m_last <= it)
        return;

    do {
        int expired = 0;
        if (it->m_time > 0.0f) {
            it->m_time -= time;
            if (it->m_time <= 0.0f)
                expired = 1;
        }

        if (!expired && it->m_attack->m_usesPoint) {
            if (!built) {
                BuildBoundingBox(box);
                built = 1;
                ListCollidingActors(&level, actors, box, 0x401);
            }

            const vector3& pos = it->m_position;
            float radius = it->m_attack->m_radius;

            for (CActor** p = actors.m_first; p != actors.m_last; p++) {
                CActor* actor = *p;
                if (!IsSolid(actor))
                    continue;
                if (actor == (CActor*)it->m_player)
                    continue;
                if (HasKind(actor, 2))
                    continue;

                vector3 delta = PositionOf(actor) - pos;
                if (!(delta.LengthSquared() < Square(actor->m_radius + radius)))
                    continue;
                if (!IsSolid(actor))
                    continue;

                CActor* player = level.Player(0);
                if (!CanCollide(actor, player))
                    continue;

                int bone = actor->ClosestPartWhichIntersectsSphere(delta, pos, radius, 0x40);
                if (bone < 0)
                    continue;

                CActor* victim = actor;
                if (Contains(RecentAttacksOf(it->m_player).m_victims, victim))
                    continue;

                if (IsDebugOn()) {
                    DebugColor color(255, 255, 255, 255);
                }

                it->m_attack->ApplyPlayerAttack(*actor, delta, bone, *it->m_player);
            }
        }

        if (expired)
            it = m_attacks.erase(it);
        else
            it++;
    } while (it != m_attacks.m_last && m_attacks.m_last > m_attacks.m_first);
}

static inline void Clear(CVexxFireBallMode::CTargetData& target) {
    target.m_actor = 0;
    target.m_angle = 0.0f;
    target.m_distanceSquared = 9999999.0f;
    target.m_offset.Set(0.0f, 0.0f, 0.0f);
}

static inline void Initialize(CVexxFireBallMode::CTargetSearch& search) {
    Clear(search.m_recent);
    search.m_mode = 0;
    search.m_maximumAngle = 0.0f;
    search.m_maximumDistanceSquared = 0.0f;
    search.m_player = 0;
    Clear(search.m_best);
}
static inline void SetLimits(CVexxFireBallMode::CTargetSearch& search, float angle, float distance) {
    search.m_maximumDistanceSquared = Square(distance);
    search.m_maximumAngle = angle;
}
static inline void SetMode(CVexxFireBallMode::CTargetSearch& search, CVexxFireBallMode* mode) { search.m_mode = mode; }

// 0x8016673C (164 bytes)
CVexxFireBallMode::CVexxFireBallMode() {
    Initialize(m_search);
    m_usedPower = 0.0f;
    m_waitTime = 0.0f;
    m_aimTime = 0.0f;
    m_lastTargetCount = 0;
    m_player = 0;
    m_isLeftHand = 0;
    SetLimits(m_search, 0.69813168f, 40.0f);
    SetMode(m_search, this);
}

// 0x801667E0 (352 bytes): the mode uses 25 points of power per second
void CVexxFireBallMode::Update(float time) {
    CJinxedGame* game = _g_JinxedGame;
    m_waitTime -= time;
    if (m_aimTime > 0.0f) {
        m_aimTime -= time;
        if (m_aimTime <= 0.0f || m_player->YawTo(m_player->m_autoTarget) > 1.0471976f) m_player->m_hasAutoTarget = 0;
    }
    if (game->VexxPowerLevel() > game->VexxPowerLimit()) game->SetVexxPowerLevel(game->VexxPowerLimit());
    if (game->VexxPowerIsOn()) {
        const float powerPerSecond = 25.0f;
        int power = game->VexxPowerLevel();
        m_usedPower += time * powerPerSecond;
        while (m_usedPower >= 1.0f) {
            m_usedPower -= 1.0f;
            power--;
        }
        if (power <= 0) {
            game->SetVexxPowerLevel(0);
            game->SetVexxPowerOn(0);
            m_player->m_hasAutoTarget = 0;
        } else {
            game->SetVexxPowerLevel(power);
        }
    }
}

static inline vector3& VelocityOf(CActor* actor) { return PhysicsOf(actor).m_velocity; }

static inline void AddLastTarget(CVexxFireBallMode& mode, CActor* actor) {
    if (mode.m_lastTargetCount > 9) {
        mode.m_lastTargetCount--;
        x_memcpy__FPvPCvi(mode.m_lastTargets, mode.m_lastTargets + 1, mode.m_lastTargetCount * 4);
    }
    mode.m_lastTargets[mode.m_lastTargetCount] = actor;
    mode.m_lastTargetCount++;
}

static inline void Reset(CVexxFireBallMode::CTargetData& target) {
    target.m_actor = 0;
    target.m_distanceSquared = 9999999.0f;
}
static inline void Reset(CVexxFireBallMode::CTargetSearch& search) {
    Reset(search.m_best);
    Reset(search.m_recent);
}

static inline void SetAutoTarget(CPlayerObject* player, const vector3& place) { player->m_autoTarget = place; }

// Looks for the best target in front of the player
static inline void Search(CVexxFireBallMode::CTargetSearch& search, SubspaceActors& actors) {
    CActor** begin = actors.begin();
    CActor** end = actors.end();
    Reset(search);
    Reset(search.m_best);
    for (CActor** it = begin; it != end; ++it) {
        CActor* actor = *it;
        if (actor && !IsDead(actor)) {
            vector3 offset = PositionOf(actor);
            offset -= PositionOf(search.m_player);
            float distanceSquared = offset.LengthSquared();
            if (distanceSquared < search.m_maximumDistanceSquared) {
                float heading = x_atan2__Fff(offset.x, offset.z) + 3.1415927f;
                float angle = x_MinAngleDiff__Fff(heading, search.m_player->m_rotation.Angles().y);
                if (Absolute(angle) < search.m_maximumAngle) {
                    CVexxFireBallMode::CTargetData target;
                    target.m_actor = actor;
                    target.m_angle = angle;
                    target.m_distanceSquared = distanceSquared;
                    target.m_offset = offset;
                    if (search.EvaluateTarget(search.m_player, search.m_best, target)) search.m_best = target;
                }
            }
        }
    }
}

extern "C" const float lbl_80276FF0 = 0.0f;  // INFERRED: of a function that the original linker removed

// 0x80166940 (1496 bytes): a fire ball costs 25 points of power
void CVexxFireBallMode::LaunchFireBall() {
    CJinxedGame* game = _g_JinxedGame;
    CLevel* level = m_player->m_level;
    int power = game->VexxPowerLevel();
    if (m_waitTime <= 0.0f && power > 24) {
        game->SetVexxPowerLevel(power - 25);
        CCollisionSubspace space;
        space.Box().Set(PositionOf(m_player), 40.0f);
        space.SetActors(*level, 32);
        SubspaceActors& actors = space.m_actors;
        Search(m_search, actors);
        CActor* fireball = CreateActor__6CLevelCFPCcPCc(level, "Fireball", VexxFireBallAtr__13ResourceNames);
        if (fireball) {
            const vector3& forward = m_player->ForwardInWorld();
            const vector3& right = m_player->RightwardInWorld();
            VelocityOf(fireball) = forward;
            VelocityOf(fireball) *= 20.0f;
            CActor* target;
            if (m_search.m_best.m_actor) {
                target = m_search.m_best.m_actor;
            } else if (m_search.m_recent.m_actor) {
                target = m_search.m_recent.m_actor;
            } else {
                target = 0;
            }
            vector3 aim;
            if (target) {
                aim = PositionOf(target);
                if (target == m_search.m_best.m_actor) {
                    AddLastTarget(*this, target);
                }
            } else {
                aim = forward;
                aim *= 10.0f;
                aim += PositionOf(m_player);
            }
            m_isLeftHand = 1;
            m_player->m_hasAutoTarget = 1;
            m_aimTime = 0.5f;
            SetAutoTarget(m_player, aim);
            vector3 position = PositionOf(m_player);
            position.y += 0.3f;
            position += right * (m_isLeftHand ? -0.3f : 0.3f);
            fireball->SetPosition(position);
            level->SpawnActor(fireball, 0);
            fireball->AddAssociatesIntermediate()->m_fingered.Link(target);
        }
        m_waitTime = 0.25f;
    }
}

// String of the inline functions that wait for a resource, not used in this build
extern "C" const char lbl_80277028[] = "Blocking on an async load for CRC=%x.\n";

// 0x80166F18 (76 bytes): the compiler made it in the original, for the static variables
extern "C" void __sinit_PlayerAttack_cpp(int construct, int priority) {
    if (priority != 0xFFFF) return;
    if (construct == 0) return;
    lbl_8031D0C8 = 0;
    UnitVectorValue& direction = ArbitraryHorizontalUnitVector;
    direction.x = 1.0f;
    direction.z = direction.y = 0.0f;
}

// 0x80166F64 - 0x80167614: small functions. In the original they were inline functions, which GCC writes behind the static initializer.
CPlayerAttack::CPlayerAttack() {
    m_damage = 0.0f;
    m_radius = 0.0f;
    m_obstacleRadius = 0.0f;
    m_push = 0.0f;
    m_lift = 0.0f;
    m_playerPush = 0.0f;
    m_playerDeceleration = 0.0f;
    m_type = kDefaultAttack;
    m_creatureType = 0;
    m_direction = 0;
    m_usesPoint = 0;
    vector3& point = m_point;
    point.x = point.y = point.z = 0.0f;
    m_time = 0.0f;
}

int CPlayerAttack::ParseProperty(CTextFileParser& parser) {
    int isParsed = 0;
    if (parser.GetProperty(this, MemberProperties)) {
        isParsed = 1;
        if (parser == lbl_80276F74.m_text) m_type = static_cast<PlayerAttackType>(m_type + 1);
        if (!(m_point.x == 0.0f && m_point.y == 0.0f && m_point.z == 0.0f)) m_usesPoint = 1;
    }
    return isParsed;
}

extern "C" const float lbl_80277060 = 0.0f;  // of the constructor of CPlayerAttackDamageInfo, whose separate copy the original linker removed

CRecentPlayerAttacks::CRecentPlayerAttacks() { m_victims.reserve(20); }

CRecentPlayerAttacks::~CRecentPlayerAttacks() {}

void CRecentPlayerAttacks::Clear() {
    m_attacks.clear();
    m_victims.clear();
}

int CRecentPlayerAttacks::HasRecentVictim(CActor* victim) const { return FindVictim(m_victims.begin(), m_victims.end(), victim) != m_victims.end(); }

void CRecentPlayerAttacks::AddRecentVictim(CActor* victim) { m_victims.push_back(victim); }

struct NewAttackInfo : CPlayerAttackDamageInfo {
    NewAttackInfo() {
        m_player = 0;
        m_attack = 0;
        m_index = -1;
        m_time = 0.0f;
    }
};

void CRecentPlayerAttacks::Add(CPlayerObject* player, const CPlayerAttack* attack, int index, const vector3& localPosition, const vector3& position) {
    m_attacks.push_back(NewAttackInfo());
    CPlayerAttackDamageInfo& info = m_attacks.m_last[-1];
    info.m_player = player;
    info.m_attack = attack;
    info.m_index = index;
    info.m_localPosition = localPosition;
    info.m_position = position;
    info.m_time = attack->m_time;
}

const CPlayerAttackDamageInfo* CRecentPlayerAttacks::FindAttack(CCollision& collision, const CActor& player, const vector3& position, const CActor& victim) const {
    const CPlayerAttackDamageInfo* found = 0;
    for (const CPlayerAttackDamageInfo* it = m_attacks.begin(); found == 0 && it != m_attacks.end(); it++) {
        vector3 place = player.WorldDirection(it->m_localPosition) + position;
        vector3 movement = place - it->m_position;
        if (victim.FindClosestBlockingCollisionFromSphere(collision, it->m_position, movement, it->m_attack->m_radius, 64)) found = it;
    }
    return found;
}

CPlayerAttackDamageInfo* CRecentPlayerAttacks::Find(int index) const {
    CPlayerAttackDamageInfo* found = 0;
    for (CPlayerAttackDamageInfo* it = m_attacks.begin(); found == 0 && it != m_attacks.end(); it++) {
        if (it->m_index == index) found = it;
    }
    return found;
}

// An x_std::reverse_iterator
struct ReverseIterator {
    ReverseIterator(CPlayerAttackDamageInfo* place) : m_place(place) {}
    CPlayerAttackDamageInfo* Current() const { return m_place - 1; }
    bool IsNot(CPlayerAttackDamageInfo* place) const { return m_place != place; }

    CPlayerAttackDamageInfo* m_place;
};

CPlayerAttackDamageInfo* CRecentPlayerAttacks::FindLastObstacleCheck() const {
    CPlayerAttackDamageInfo* found = 0;
    ReverseIterator it(m_attacks.end());
    while (found == 0 && it.IsNot(m_attacks.begin())) {
        CPlayerAttackDamageInfo* info = it.Current();
        if (info->m_attack->m_obstacleRadius != 0.0f) found = info;
        it.m_place = info;
    }
    return found;
}

CVexxFireBallMode::~CVexxFireBallMode() {}

void CVexxFireBallMode::Activate(int isActive) {
    CJinxedGame* game = _g_JinxedGame;
    float usedPower;
    if (isActive) {
        game->SetVexxPowerOn(1);
        m_lastTargetCount = 0;
        usedPower = 0.0f;
        m_waitTime = usedPower;
    } else {
        m_player->m_hasAutoTarget = 0;
        game->SetVexxPowerOn(0);
        usedPower = 0.0f;
    }
    m_usedPower = usedPower;
}

int CVexxFireBallMode::IsActive() const { return _g_JinxedGame->VexxPowerIsOn(); }

void CVexxFireBallMode::SetPlayer(CPlayerObject* player) {
    m_player = player;
    m_search.m_player = player;
}

int CVexxFireBallMode::CFireballTargetSearchPolicy::EvaluateTarget(const CActor* player, const CTargetData& best, const CTargetData& target) {
    CActor* actor = target.m_actor;
    float angle = player->PitchTo(*actor);
    if (angle < 0.0f) angle = -angle;
    if (angle <= 0.69813168f) {
        CVexxFireBallMode* mode = m_mode;
        CActor** end = mode->m_lastTargets + mode->m_lastTargetCount;
        CActor* wanted = actor;
        int isLast = FindActor(mode->m_lastTargets, end, wanted) != end;
        if (isLast) {
            if (target.m_distanceSquared < m_recent.m_distanceSquared) m_recent = target;
        } else if (target.m_distanceSquared < best.m_distanceSquared) {
            return 1;
        }
    }
    return 0;
}

// 0x80167614 (44 bytes): the compiler made it in the original, for the static variables
extern "C" void _GLOBAL__I_PlayerAttack_cpp() { __sinit_PlayerAttack_cpp(1, 0xFFFF); }
